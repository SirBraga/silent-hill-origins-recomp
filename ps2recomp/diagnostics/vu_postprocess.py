"""vu_postprocess.py <file.cpp...>: trims the direct blocks ps2x_vu1_recompile wrote, in place (rebuild_vu.sh runs it).

commit  The cycle test after each pair only delivers a due Q (and P). It moves to the first point that can see one: a Q
        read, D_mac, a new division, a runtime wait (inside its cold branch), a block exit. Blocks with an EFU operation
        or a P read are left alone; D_onlyQ() guards the entry of the others.
flags   A FMAC record (D_push) is only written where a reader outside the block could see it; until then it stays in
        locals. D_mac inside the block takes the newest record out of the pipeline from there (D_macOf). On an exit to
        a block that hides the record before anything can look, nothing is written; when that exit falls back to the
        dispatch loop D_insert() writes it. So do the cold exits, in cycle order and
        only if no newer record is already visible.
ready   The cycle a register leaves the pipeline (m_vfReady, m_viReady) stays in a local of the block. The state gets it
        where someone outside the block can look (an exit, cold or not, and the full hazard check) while it is still
        ahead of the clock. Blocks with an EFU operation, which goes through the interpreter, are left alone.

Text it does not recognise stops it with an error, before any file is written.
"""
import re
import sys

COMMIT = {'tests': 0, 'kept': 0, 'cold': 0, 'blocks': 0, 'untouched': 0}
FLAGS = {'records': 0, 'kept': 0, 'readers': 0, 'local': 0, 'carried': 0, 'cold': 0}
WAITS = {'blocks': 0, 'untouched': 0, 'writes': 0, 'reads': 0, 'local': 0}
TEST = re.compile(r'^ {16}if \(__builtin_expect\(c \+ (\d+)u >= nc, 0\)\) nc = D_commit\(vu, c \+ \1u\);$')
ENTRY = re.compile(r'^( +)if \(direct && vu\.directBlockAllowed\((0x\w+)\)\)$')
HOT = ('vu.m_state.q', 'D_mac(', 'D_div(', 'D_sqrt(', 'D_rsqrt(')
KEEP = ('D_efu(', 'vu.m_state.p)', 'vu.m_state.p;')
COLD = re.compile(r'^ +const bool ok = D_(hazards|wait|stall)\(')

def commit_block(lines):
    tests = [i for i, l in enumerate(lines) if TEST.match(l)]
    COMMIT['tests'] += len(tests); COMMIT['blocks'] += 1
    if any(k in l for l in lines for k in KEEP):
        COMMIT['untouched'] += 1; COMMIT['kept'] += len(tests)
        return lines, False
    out = lines[:tests[0]] if tests else lines[:]
    for n, i in enumerate(tests):
        end = tests[n + 1] if n + 1 < len(tests) else len(lines)
        test, seg = lines[i], lines[i + 1:end]
        if n + 1 == len(tests):
            COMMIT['kept'] += 1; out += [test] + seg
            continue
        pair = next(j for j, l in enumerate(seg) if re.match(r'^ {16}\{   // ', l))
        head, body = seg[:pair], seg[pair:]
        if head:  # the taken branch leaves the block (or runs it again) right here
            assert head[0].strip() == 'if (taken)' and head[1].strip() == '{', head[:2]
            head = head[:2] + ['    ' + test] + head[2:]
        if any(k in l for l in body for k in HOT):
            COMMIT['kept'] += 1; out += [test] + seg
            continue
        out += head
        for l in body:
            m = COLD.match(l)
            if m:
                COMMIT['cold'] += 1
                out.append(' ' * (len(l) - len(l.lstrip())) + test.strip())
            # the cheap wait compares against nc, so it needs the test too
            if l.strip().startswith('if (ready < nc && '):
                out.append(' ' * (len(l) - len(l.lstrip())) + test.strip())
            out.append(l)
    return out, True

FMAC = re.compile(r'const V u = v(?:add|sub|mul)q_f32\(x, y\);\n(?! +D_push\()')
PROGRAM = re.compile(r'(?m)^(?=    // (?:prog|image)\d)')
PUSH = re.compile(r'^( +)D_push\(vu, x, y, (\d+)u, (\d+)u, c \+ (\d+)u\);$')
DIRECT = re.compile(r'^ +if \(direct && (D_onlyQ\(vu\) && )?vu\.directBlockAllowed\(0x([0-9a-f]+)u\)\)$')
GO = re.compile(r'if \(vu\.m_cycle \+ (\d+)u <= budgetEnd && !vu\.m_stopRequested\) goto B([0-9a-f]{4}); continue;')
AGAIN = re.compile(r'^ +if \(c \+ (\d+)u <= budgetEnd && !vu\.m_stopRequested && vu\.directBlockAllowed\(0x([0-9a-f]+)u\)\)$')
WAIT = 13                 # longest wait of a pair that is not an XGKICK or EFU one (a division in flight)

class Block: pass

def parse(lines, clean):
    b = Block(); b.lines, b.clean, b.push, b.mac, b.cold, b.exits, b.long = lines, clean, {}, {}, {}, [], set(); now = -1
    for i, l in enumerate(lines):
        if re.match(r'^ {16}\{   // ', l): now += 1
        if now < 0: continue
        m = PUSH.match(l)
        if m: assert int(m[4]) == now; b.push[now] = (i, m)
        elif 'D_push(' in l: raise SystemExit('unknown flag record: ' + l)
        if 'D_mac(' in l: b.mac[now] = i
        if 'if (!ok ||' in l: b.cold.setdefault(now, []).append(i)
        if 'const bool ok = D_stall(' in l and ('vu.m_xgkick.active' in lines[i - 2] or 'expect(true' in lines[i - 2] or 'xgkick' in ''.join(lines[i - 3:i])): b.long.add(now)
        if l == ' ' * 16 + 'if (taken)': b.exits.append((now + 1, i, next(j for j in range(i, len(lines)) if lines[j] == ' ' * 16 + '}')))
    b.count = now + 1
    last = max(i for i, l in enumerate(lines) if re.match(r'^ {16}vu\.m_cycle = c \+ \d+u;$', l)); b.exits.append((b.count, last, len(lines)))
    return b

def hides(s, budget):
    """entering s, every older record is out of sight before anything can look"""
    if s is None or not s.clean or not s.push: return False
    end = min(s.push) + 4
    return not (any(k < end for k in s.mac) or any(n < end for n, _, _ in s.exits) or any(k < end for k in s.long)) and s.count + WAIT * end <= budget

def rewrite(b, blocks):
    P = sorted(b.push); FLAGS['records'] += len(P); out = b.lines[:]; after = {p: q for p, q in zip(P, P[1:])}
    seen = lambda n: [p for p in P if p < n and not (p in after and after[p] + 4 <= n)]   # may still be visible at point n
    skip = {}
    for n, i, j in b.exits:
        goes = [m for l in b.lines[i:j] for m in GO.finditer(l)]; loops = [m for l in b.lines[i:j] for m in [AGAIN.match(l)] if m]
        skip[n, i] = b.clean and len(goes) == 1 and all(hides(blocks.get(int(m[2], 16)), int(m[1]) - b.count) for m in goes + loops)
    kept = {p for n, i, j in b.exits if not skip[n, i] for p in seen(n)}; FLAGS['kept'] += len(kept)
    if not b.clean: kept = set(P)
    values, cycles = set(), set()
    def insert(n, now):
        text = ''
        for p in seen(n):
            if p in kept: continue
            values.add(p); cycles.add(p); m = b.push[p][1]; call = 'D_insert(vu, x%d, y%d, %su, %su, r%d); ' % (p, p, m[2], m[3], p)
            q = after.get(p)
            if q is not None and q < n: cycles.add(q); call = 'if (r%d + 4u > %s) ' % (q, now) + call
            text += call
        return text
    for k, places in b.cold.items():
        text = insert(k, 'vu.m_cycle')
        for i in places:
            if text: a, c = out[i].split(' { ', 1); out[i] = a + ' { ' + text + c; FLAGS['cold'] += 1
    for n, i, j in b.exits:
        if not skip[n, i]: continue
        text = insert(n, 'c + %du' % n)
        if not text: continue
        FLAGS['carried'] += 1
        for at in range(i, j):
            out[at] = GO.sub(lambda m: 'if (vu.m_cycle + %su <= budgetEnd && !vu.m_stopRequested && !vu.m_directDebug) goto B%s; %scontinue;' % (m[1], m[2], text), out[at])
    for k, i in (b.mac.items() if b.clean else ()):
        chain, final = [], None
        for p in reversed([p for p in P if p < k]):
            if p + 4 <= k: final = p; break
            if any(p < w <= k for w in b.cold): chain.append(p)
        FLAGS['readers'] += 1; FLAGS['local'] += final is not None
        def of(p):
            values.add(p); cycles.add(p); m = b.push[p][1]
            return 'D_macOf(vu, x%d, y%d, %su, %su, r%d, c + %du, %du)' % (p, p, m[2], m[3], p, k, sum(p < q < k for q in kept))
        text = of(final) if final is not None else 'D_mac(vu, c + %du)' % k
        for p in reversed(chain): text = '(__builtin_expect(r%d + 4u <= c + %du, 0) ? %s : %s)' % (p, k, of(p).replace('D_macOf', 'D_macRare'), text); cycles.add(p)
        assert out[i].count('D_mac(vu, c + %du)' % k) == 1; out[i] = out[i].replace('D_mac(vu, c + %du)' % k, text)
    for p, (i, m) in b.push.items():
        text = ('x%d = x; y%d = y; ' % (p, p) if p in values else '') + ('r%d = c + %du; ' % (p, p) if p in cycles else '') + (m[0].strip() if p in kept else '')
        out[i] = m[1] + text if text else None
    if cycles:
        at = next(i for i, l in enumerate(out) if l and l.strip().startswith('uint32_t hu = '))
        out[at] += '\n' + ' ' * 16 + ('V ' + ', '.join('x%d, y%d' % (p, p) for p in sorted(values)) + '; ' if values else '') + 'uint64_t ' + ', '.join('r%d' % p for p in sorted(cycles)) + ';'
    return [l for l in out if l is not None]

def flags(text):
    # Where the program reads the status register every FMAC records its flags (the sticky bits add up over all of
    # them): only programs in which the generator already dropped some record are touched.
    if not FMAC.search(text): return text
    lines, spans, i = text.split('\n'), [], 0
    while i < len(lines):
        m = DIRECT.match(lines[i])
        if m:
            end = next(j for j in range(i + 1, len(lines)) if lines[j] == '#endif'); spans.append((i + 1, end, int(m[2], 16), parse(lines[i + 1:end], bool(m[1])))); i = end
        i += 1
    blocks = {pc: b for _, _, pc, b in spans}; out, at = [], 0
    for a, end, pc, b in spans: out += lines[at:a] + rewrite(b, blocks); at = end
    return '\n'.join(out + lines[at:])


def commit(text):
    lines, out, i = text.split('\n'), [], 0
    while i < len(lines):
        entry = ENTRY.match(lines[i])
        if not entry:
            out.append(lines[i]); i += 1; continue
        end = next(j for j in range(i + 1, len(lines)) if lines[j] == '#endif')
        body, changed = commit_block(lines[i + 1:end])
        out.append(lines[i].replace('direct && ', 'direct && D_onlyQ(vu) && ') if changed else lines[i])
        out += body; i = end
    return '\n'.join(out)


READY = r'vu\.m_(?:vf|vi)Ready(?:\[\d+\])+'
READY_WRITE = re.compile(r'^ {20}(%s) = c \+ (\d+)u;$' % READY)
READY_READ = re.compile(r'^ {24}ready = std::max\(ready, (%s)\);$' % READY)
LEAVE = re.compile(r'^ +(?:vu\.m_cycle = c \+ (\d+)u;|c \+= (\d+)u; vu\.m_executedPairs)')
LATENCY = 4


def ready_block(lines):
    WAITS['blocks'] += 1
    if any('D_efu(' in l for l in lines):
        WAITS['untouched'] += 1
        return lines
    now, last, out, used = -1, {}, [], set()   # last: register -> newest pair of the block that wrote it

    def restore(n, text=''):
        """what is still ahead of the clock before pair n and `text` does not write itself"""
        pending = [(reg, k) for reg, k in last.items() if k < n < k + LATENCY and reg + ' =' not in text]
        used.update(k for _, k in pending)
        return ''.join('%s = w%d; ' % p for p in pending)

    for i, l in enumerate(lines):
        if re.match(r'^ {16}\{   // ', l): now += 1
        write, read = READY_WRITE.match(l), READY_READ.match(l)
        if write:
            if int(write[2]) - now != LATENCY: raise SystemExit('unknown latency: ' + l)
            last[write[1]] = now; out.append(now); WAITS['writes'] += 1
            continue
        if read:
            WAITS['reads'] += 1
            k = last.get(read[1])
            if now >= (0 if k is None else k) + LATENCY: continue   # out of the pipeline by now
            if k is not None:
                used.add(k); WAITS['local'] += 1; l = ' ' * 24 + 'ready = std::max(ready, w%d);' % k
                if out[-1] == l: continue
            out.append(l)
            continue
        if 'std::max(ready, vu.' in l: raise SystemExit('unknown ready time: ' + l)
        leave = LEAVE.match(l)
        if 'const bool ok = D_hazards(' in l:
            text = restore(now)
            if text: out.append(' ' * 24 + text.rstrip())
        elif 'if (!ok ||' in l:
            a, b = l.split(' { ', 1); l = a + ' { ' + restore(now) + b
        elif leave:
            start = next(j for j in range(i, -1, -1) if lines[j] in (' ' * 16 + 'if (taken)', ' ' * 20 + '{', ' ' * 16 + '}'))
            text = restore(int(leave[1] or leave[2]), '\n'.join(lines[start:i + 1]))
            if text: out.append(' ' * 20 + text.rstrip())
        out.append(l)
    out = [' ' * 20 + 'w%d = c + %du;' % (l, l + LATENCY) if isinstance(l, int) else l for l in out if not isinstance(l, int) or l in used]
    out = [l for i, l in enumerate(out) if i == 0 or l != out[i - 1] or not re.match(r'^ {20}w\d+ = ', l)]
    if used:
        at = next(i for i, l in enumerate(out) if l.strip().startswith('uint32_t hu = '))
        out.insert(at + 1, ' ' * 16 + 'uint64_t ' + ', '.join('w%d' % k for k in sorted(used)) + ';')
    return out


def ready(text):
    lines, out, i = text.split('\n'), [], 0
    while i < len(lines):
        out.append(lines[i])
        if DIRECT.match(lines[i]):
            end = next(j for j in range(i + 1, len(lines)) if lines[j] == '#endif'); out += ready_block(lines[i + 1:end]); i = end
        else: i += 1
    return '\n'.join(out)


def check(path, text):
    """Every construct the passes move must have the exact shape they look for."""
    lines = text.split('\n')
    if 'D_onlyQ(' in text: raise SystemExit(path + ': already processed')
    for name, token, shape in (('block entry', 'direct && vu.directBlockAllowed(', ENTRY), ('cycle test', 'D_commit(', TEST), ('flag record', 'D_push(', PUSH),
                               ('wait', 'const bool ok = ', COLD)):
        found = [l for l in lines if token in l]
        bad = [l for l in found if not shape.match(l)]
        if not found or bad: raise SystemExit('%s: unknown %s: %s' % (path, name, bad[0].strip()[:160] if bad else 'none found'))
    # a wait is always followed by its exit, which the flags pass rewrites
    waits = [i for i, l in enumerate(lines) if COLD.match(l)]
    if any('if (!ok || ' not in lines[i + 1] or ' { ' not in lines[i + 1] for i in waits): raise SystemExit(path + ': a wait without its exit')


def main(paths):
    if not paths: raise SystemExit(__doc__)
    results = []
    for path in paths:
        with open(path, encoding='utf8') as file: text = file.read()
        check(path, text)
        results.append((path, ''.join(ready(flags(commit(part))) for part in PROGRAM.split(text))))
    for path, text in results:
        with open(path, 'w', encoding='utf8', newline='\n') as file: file.write(text)
    print('VU post-process:', len(results), 'files,', COMMIT, FLAGS, WAITS)


if __name__ == '__main__':
    main(sys.argv[1:])
