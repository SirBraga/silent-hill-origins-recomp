#!/usr/bin/env python3
"""Generates tools/PS2Recomp/ps2xRuntime/src/lib/vu/black_vu1_hle_draw.inc from VU1 traces of the game.

  python vu1_hle_draw_gen.py OUT.inc TRACE.bin [TRACE.bin ...]
  python vu1_hle_draw_gen.py black_vu1_hle_veil.inc prog1-0000-796a5357cb31dbfc.bin

The second form takes a program of extract_vu_programs.py, and makes a file with that one alone.

Translates the whole of each microprogram reachable from its resume addresses, lots that draw included. There is one
node per (pc, state of the pipelines), so the stalls, the cycles, the Q and the flags each pair sees are constants of
the generated code; only XGKICK asks the engine for the time. Nodes that behave alike are merged. The result is checked
against the recompiled program with PS2X_VU_HLE_VERIFY=1.
"""
import re,struct,sys
def f(w,a,n): return (w>>a)&((1<<n)-1)
def up(w):
    o=w&63; ft,fs,fd,d=f(w,16,5),f(w,11,5),f(w,6,5),f(w,21,4)
    b='xyzw'[o&3]
    if o<60:
        if o<4: n='ADD',b
        elif o<8: n='SUB',b
        elif o<12: n='MADD',b
        elif o<16: n='MSUB',b
        elif o<20: n='MAX',b
        elif o<24: n='MINI',b
        elif o<28: n='MUL',b
        else: n={28:('MUL','q'),29:('MAX','i'),30:('MUL','i'),31:('MINI','i'),32:('ADD','q'),33:('MADD','q'),34:('ADD','i'),35:('MADD','i'),36:('SUB','q'),37:('MSUB','q'),38:('SUB','i'),39:('MSUB','i'),40:('ADD','v'),41:('MADD','v'),42:('MUL','v'),43:('MAX','v'),44:('SUB','v'),45:('MSUB','v'),46:('OPMSUB','v'),47:('MINI','v')}[o]
        return n[0],n[1],d,ft,fs,fd
    s=(o&3)|((w>>4)&0x7c)
    if s in(47,48): return 'NOP','',0,0,0,0
    if s<4: n='ADDA',b
    elif s<8: n='SUBA',b
    elif s<12: n='MADDA',b
    elif s<16: n='MSUBA',b
    elif s<20: n=('ITOF','%d'%[0,4,12,15][s&3])
    elif s<24: n=('FTOI','%d'%[0,4,12,15][s&3])
    elif s<28: n='MULA',b
    else: n={28:('MULA','q'),29:('ABS',''),30:('MULA','i'),31:('CLIP',''),32:('ADDA','q'),33:('MADDA','q'),34:('ADDA','i'),35:('MADDA','i'),36:('SUBA','q'),37:('MSUBA','q'),38:('SUBA','i'),39:('MSUBA','i'),40:('ADDA','v'),41:('MADDA','v'),42:('MULA','v'),44:('SUBA','v'),45:('MSUBA','v'),46:('OPMULA','v')}[s]
    return n[0],n[1],d,ft,fs,-1
def sx(v,n): return v-(1<<n) if v>>(n-1)&1 else v
def lo(w):
    o=w>>25; t,s,dd,d=f(w,16,5),f(w,11,5),f(w,6,5),f(w,21,4); i11=sx(w&2047,11); i15=(w&2047)|(f(w,21,4)<<11); i24=w&0xffffff
    if o==0x40:
        x=w&63
        if x in(48,49,50,52,53): return ({48:'IADD',49:'ISUB',50:'IADDI',52:'IAND',53:'IOR'}[x],d,t&15,s&15,dd&15,sx(dd,5))
        k=(w&3)|((w>>4)&0x7c)
        n={48:'MOVE',49:'MR32',52:'LQI',53:'SQI',54:'LQD',55:'SQD',56:'DIV',57:'SQRT',58:'RSQRT',59:'WAITQ',60:'MTIR',61:'MFIR',62:'ILWR',63:'ISWR',104:'XTOP',105:'XITOP',108:'XGKICK',100:'MFP',122:'ERCPR'}.get(k,'?%d'%k)
        return (n,d,t,s,dd,0)
    n={0:'LQ',1:'SQ',4:'ILW',5:'ISW',8:'IADDIU',9:'ISUBIU',16:'FCEQ',17:'FCSET',18:'FCAND',19:'FCOR',20:'FSEQ',22:'FSAND',26:'FMAND',24:'FMEQ',27:'FMOR',28:'FCGET',32:'B',33:'BAL',36:'JR',37:'JALR',40:'IBEQ',41:'IBNE',44:'IBLTZ',45:'IBGTZ',46:'IBLEZ',47:'IBGEZ'}.get(o,'?%x'%o)
    im=i15 if o in(8,9) else i24 if o in(17,18,19) else i11
    return (n,d,t,s,dd,im)
COMP='xyzw'
def bits(d): return {c for c in range(4) if d>>(3-c)&1}
def urw(u):
    n,b,d,ft,fs,fd=u; r=set(); w=set()
    if n=='NOP': return r,w
    if n=='CLIP': return {(fs,0),(fs,1),(fs,2),(ft,3)},w
    D=bits(d)
    if n in('OPMULA','OPMSUB'): r={(fs,c) for c in(0,1,2)}|{(ft,c) for c in(0,1,2)}
    else:
        r={(fs,c) for c in D}
        if b in COMP and b: r.add((ft,COMP.index(b)))
        if b=='v': r|={(ft,c) for c in D}
    if n in('ITOF','FTOI','ABS'): w={(ft,c) for c in D}
    elif fd>=0: w={(fd,c) for c in D}
    return {x for x in r if x[0]},{x for x in w if x[0]}
def lrw(l):
    n,d,t,s,dd,im=l; D=bits(d); r=set();w=set();vr=set();vw=set()
    if n in('LQ',): w={(t,c) for c in D}; vr={s}
    elif n=='LQI': w={(t,c) for c in D}; vr={s}; vw={s}
    elif n=='LQD': w={(t,c) for c in D}; vr={s}; vw={s}
    elif n=='MFP': w={(t,c) for c in D}
    elif n=='ERCPR': r={(s,d&3)}
    elif n=='SQ': r={(s,c) for c in D}; vr={t}
    elif n=='SQI': r={(s,c) for c in D}; vr={t}; vw={t}
    elif n=='ILW' or n=='ILWR': vr={s}; vw={t}
    elif n in('ISW','ISWR'): vr={s,t}
    elif n in('IADDIU','ISUBIU','IADDI'): vr={s}; vw={t}
    elif n in('IADD','ISUB','IAND','IOR'): vr={s,t}; vw={dd}
    elif n=='MOVE': r={(s,c) for c in D}; w={(t,c) for c in D}
    elif n=='MR32': r={(s,c) for c in range(4)}; w={(t,c) for c in D}
    elif n=='MFIR': vr={s}; w={(t,c) for c in D}
    elif n in('XTOP','XITOP','FCGET'): vw={t}
    elif n=='FMAND': vr={s}; vw={t}
    elif n in('IBEQ','IBNE'): vr={s,t}
    elif n in('IBLTZ','IBGTZ','IBLEZ','IBGEZ','XGKICK'): vr={s}
    elif n=='MTIR': r={(s,d&3)}; vw={t}
    elif n in('FCAND','FCOR','FCEQ'): vw={1}
    elif n in('JR',): vr={s}
    elif n=='DIV': r={(s,d&3),(t,d>>2)}
    elif n=='RSQRT': r={(s,d&3),(t,d>>2)}
    return {x for x in r if x[0]},{x for x in w if x[0]},{x for x in vr if x},{x for x in vw if x}
ARI=('ADD','SUB','MADD','MSUB','MUL','OPMSUB','ADDA','SUBA','MADDA','MSUBA','MULA','OPMULA')
IB=('IBEQ','IBNE','IBLTZ','IBGTZ','IBLEZ','IBGEZ'); INC=('B','JR'); ATR=('IADDIU','ISUBIU','IADDI','IADD','ISUB','IAND','IOR','LQI','SQI','MTIR','LQD','SQD')
def gera(nome,chave,code,starts,volta={},fixo={},salto={},guarda=False,zero=False):
    W=struct.unpack('<%dI'%(len(code)//4),code); D={}
    def dec(p):
        if p not in D:
            lw,uw=W[p//4],W[p//4+1]; D[p]=(up(uw),('LOI',0,0,0,0,lw) if uw>>31 else (('NOP',0,0,0,0,0) if lw in(0x8000033c,0) else lo(lw)),uw>>30&1)
        return D[p]
    M=0x3fff
    # estado: vf restantes, vi restantes, q, macs em voo, mac visivel, clips em voo, vi escondido do desvio
    V0=((),(),0,(),'e',(),0,tuple(sorted(volta.items())),0)
    def passo(p,st):
        """devolve (ciclos gastos incluindo o proprio, estado depois, info)"""
        (vf,vi,q,ma,mv,cl,at,lk,pe)=st; vf=dict(vf); vi=dict(vi); u,l,e=dec(p); ur,uw=urw(u); lr,lw_,vr,vw=lrw(l); w=0
        for x in ur|lr: w=max(w,vf.get(x,0))
        for x in vr: w=max(w,vi.get(x,0))
        if l[0] in('DIV','SQRT','RSQRT','WAITQ'): w=max(w,q)
        if l[0]=='ERCPR': w=max(w,pe-1)
        def anda(n):
            nonlocal vf,vi,q,ma,mv,cl,pe
            pe=max(0,pe-n)
            vf={k:v-n for k,v in vf.items() if v>n}; vi={k:v-n for k,v in vi.items() if v>n}; q=max(0,q-n)
            for r,x in ma:
                if r<=n: mv=x
            ma=tuple((r-n,x) for r,x in ma if r>n); cl=tuple((r-n,b) for r,b in cl if r>n)
        anda(w); info=dict(qv=1 if q>0 else 0,pv=1 if pe>0 else 0,mv=mv,cs=sum(b for _,b in cl),at=at)
        lat=lambda n:{'ILW':4,'ILWR':4}.get(n,1)
        for x in lw_:
            if x not in uw: vf[x]=4
        for x in uw: vf[x]=4
        for x in vw: vi[x]=lat(l[0])
        if l[0]=='DIV' or l[0]=='SQRT': q=7
        if l[0]=='RSQRT': q=13
        if l[0]=='ERCPR': assert pe==0; pe=12
        if u[0] in ARI and u[2]: ma=ma+((4,p),)
        if u[0]=='CLIP': cl=cl+((4,6),)
        if l[0]=='FCSET': cl=cl+((4,24),)
        at=(list(vw)+[0])[0] if l[0] in ATR else 0
        if vw: lk=tuple((r,v) for r,v in lk if r not in vw)
        if p in fixo: lk=lk+((l[2],fixo[p]),)
        anda(1)
        return w+1,(tuple(sorted(vf.items())),tuple(sorted(vi.items())),q,ma,mv,cl,at,tuple(sorted(lk)),pe),info
    ligs={r:{v} for r,v in volta.items()}
    for p_,v in fixo.items(): ligs.setdefault(dec(p_)[1][2],set()).update(v if type(v) is tuple else (v,))
    def alvos_(p):
        l=dec(p)[1]; return {(v*8)&M for v in ligs.get(l[3],())} if l[0]=='JR' else {(p+8+l[5]*8)&M}
    def alvo(p,st):
        l=dec(p)[1]
        if l[0]=='JR': return dict(st[7])[l[3]]*8&M
        return (p+8+l[5]*8)&M
    saidas={}
    # lideres
    lid=set(starts); vis=set(); andou=set(); wl=list(starts)
    while wl:
        p=wl.pop()
        while p not in andou:
            andou.add(p); vis.add(p); l=dec(p)[1]
            if dec(p)[2]: vis.add(p+8); break
            if l[0] in IB or l[0] in INC:
                vis.add(p+8)
                for a in alvos_(p) if salto.get(p,True) else ():
                    if a not in lid: lid.add(a); wl.append(a)
                if l[0] in INC or salto.get(p): break
                if p+16 not in lid: lid.add(p+16); wl.append(p+16)
                break
            assert l[0] not in('BAL','JALR'),hex(p)
            p+=8
    # suc por pc para a analise de valores crus
    suc={}
    for p in vis:
        l=dec(p)[1]
        if dec(p)[2]: suc.setdefault(p,set()).add(p+8); continue
        ant=dec(p-8)[1] if p-8 in vis else None
        if l[0] in IB+INC:
            suc.setdefault(p,set()).add(p+8); suc.setdefault(p+8,set()).update(alvos_(p) if salto.get(p,True) else ())
            if l[0] not in INC and not salto.get(p): suc[p+8].add(p+16)
        elif not(ant and ant[0] in INC) and p+8 in vis and not(p-8 in vis and dec(p-8)[2] and p not in lid): suc.setdefault(p,set()).add(p+8)
    ent={p:None for p in vis}; TOD=frozenset((a,b) for a in range(1,32) for b in range(4)); wl=list(starts)
    for s in starts: ent[s]=TOD
    def trans(p,raw):
        u,l,_=dec(p); uw=urw(u)[1]; out=set(raw); n,d,t,s,dd,im=l; DD=bits(d)
        if n in('LQ','LQI','LQD','MFIR','MFP') and t: out|={(t,c) for c in DD}
        if n in('MOVE','MR32') and t:
            for c in DD:
                if (s,(c+1)&3 if n=='MR32' else c) in raw: out.add((t,c))
                else: out.discard((t,c))
        if u[0] in('FTOI',): return frozenset(out|uw)
        return frozenset(out-uw)
    while wl:
        p=wl.pop(); o=trans(p,ent[p])
        for q in suc.get(p,()):
            if q not in ent: continue
            n=o if ent[q] is None else ent[q]|o
            if n!=ent[q]: ent[q]=n; wl.append(q)
    # nos
    nos={}; ordem=[]; fila=[]
    def no(p,st):
        k=(p,st)
        if k not in nos: nos[k]=len(nos); fila.append(k)
        return nos[k]
    for s in starts: no(s,V0)
    blocos={}; precisa=set(); finais=set()
    while fila:
        k=fila.pop(); p,st=k; ops=[]; cy=0; prim=True; fim=None
        while True:
            if p in lid and not prim: fim=('go',no(p,st)); break
            prim=False; u,l,e=dec(p); c,st2,info=passo(p,st)
            if l[0]=='FMAND': precisa.add(info['mv'])
            if l[0] in IB+INC:
                c2,st3,i2=passo(p+8,st2); assert not dec(p+8)[2]
                ops.append((p,c,info)); ops.append((p+8,c2,i2))
                if l[0]=='JR' and type(dict(st2[7])[l[3]]) is tuple:
                    fim=('jr',p)+tuple(no(v*8&M,st3) for v in dict(st2[7])[l[3]]); saidas[p]=dict(st2[7])[l[3]]; break
                fim=('go',no(alvo(p,st2) if salto[p] else p+16,st3)) if p in salto else ('br',p,no(alvo(p,st2),st3),None if l[0] in INC else no(p+16,st3)); break
            ops.append((p,c,info)); st=st2
            if e:
                c2,st3,i2=passo(p+8,st); ops.append((p+8,c2,i2)); (_,_,q,ma,mv,cl,_,_,pe)=st3
                resta=max([0,q,pe]+[r for r,_ in ma]+[r for r,_ in cl]); ult=ma[-1][1] if ma else mv; finais.add(ult); fim=('fim',resta,ult,p+16); break
            p+=8; assert len(ops)<4000
        blocos[k]=(ops,fim)
    # texto
    ONE='_mm_setr_ps(0,0,0,1)'; wvf=set(); wvi=set()
    def I(v): return '0u' if v==0 else 'i%d'%v
    usap=[]
    def sh(e,a,b,c,d): return '_mm_shuffle_ps(%s,%s,_MM_SHUFFLE(%d,%d,%d,%d))'%(e,e,d,c,b,a)
    def blend(dst,e,d):
        m=sum(1<<c for c in range(4) if d>>(3-c)&1); return e if m==15 else '_mm_blend_ps(%s,%s,%d)'%(dst,e,m)
    def par(p,info,cond=None):
        u,l,_=dec(p); raw=ent[p] or TOD; n,b,d,ft,fs,fd=u; pre=[]; post=[]; DC=tuple(sorted(bits(d)))
        def f(r,cl='A',cs=(0,1,2,3)):
            e='v%d'%r if r else ONE
            return ('hFin(%s)' if cl=='A' else 'hNorm(%s)')%e if any((r,c) in raw for c in cs) else e
        ln,ld,t,s,dd,im=l; ad=lambda r,i: '%s%+d'%(I(r),i) if i else I(r); src='v%d'%s if s else ONE
        lvf=viw=None; LC=sorted(bits(ld))
        if ln=='LOI': post.append('ri=_mm_castsi128_ps(_mm_set1_epi32(int(0x%08xu)));'%im)
        elif ln in('LQ','LQI'):
            if t: lvf=(t,'hLd(D,%s)'%ad(s,im if ln=='LQ' else 0),ld)
            if ln=='LQI': viw=(s,I(s)+'+1')
        elif ln in('SQ','SQI'):
            pre.append('hSt<%d>(D,%s,%s);'%(sum(1<<c for c in LC),ad(t,im if ln=='SQ' else 0),src))
            if ln=='SQI': viw=(t,I(t)+'+1')
        elif ln in('MOVE','MR32'):
            if t: lvf=(t,src if ln=='MOVE' else sh(src,1,2,3,0),ld)
        elif ln=='MFIR': lvf=(t,'_mm_castsi128_ps(_mm_set1_epi32(int16_t(%s)))'%I(s),ld)
        elif ln=='LQD':
            if t: lvf=(t,'hLd(D,%s-1)'%I(s),ld)
            viw=(s,I(s)+'-1')
        elif ln=='MFP': lvf=(t,'p%d'%info['pv'],ld)
        elif ln=='ERCPR': pre.append('const __m128 np=hErcpr(hS(%s,%d));'%(f(s,'N',(ld&3,)),ld&3)); post.append('p1=p0; p0=np;'); usap.append(1)
        elif ln=='MTIR': viw=(t,'uint32_t(_mm_extract_epi16(_mm_castps_si128(%s),%d))'%(src,2*(ld&3)))
        elif ln in('ILW','ILWR'): viw=(t,'hIl(D,%s,%d)'%(ad(s,im if ln=='ILW' else 0),LC[0]))
        elif ln=='ISW': pre+=['hIs(D,%s,%d,%s);'%(ad(s,im),c,I(t)) for c in LC]
        elif ln in('IADDIU','IADDI'): viw=(t,ad(s,im))
        elif ln=='ISUBIU': viw=(t,ad(s,-im))
        elif ln in('IADD','ISUB','IAND','IOR'): viw=(dd,'%s%s%s'%(I(s),{'IADD':'+','ISUB':'-','IAND':'&','IOR':'|'}[ln],I(t)))
        elif ln=='XTOP': viw=(t,'top')
        elif ln=='XITOP': viw=(t,'itop')
        elif ln=='FMAND': viw=(t,'m%s&%s'%('e' if info['mv']=='e' else '%x'%info['mv'],I(s)))
        elif ln=='FCGET': viw=(t,'uint32_t(cl>>%d)&0xFFFu'%info['cs'])
        elif ln=='FCAND': viw=(1,'(uint32_t(cl>>%d)&0x%xu)!=0u'%(info['cs'],im))
        elif ln=='FCOR': viw=(1,'((uint32_t(cl>>%d)|0x%xu)&0xFFFFFFu)==0xFFFFFFu'%(info['cs'],im))
        elif ln=='FCSET': post.append('cl=(cl<<24)|%du;'%im)
        elif ln in('DIV','RSQRT'):
            e=lambda r,c: 'hS(%s,%d)'%(f(r,'N',(c,)),c); pre.append('const __m128 nq=h%s(%s,%s,st);'%(ln.title(),e(s,ld&3),e(t,ld>>2))); post.append('q1=q0; q0=nq;')
        elif ln=='XGKICK': pre.append('cy=kick(ctx,cy,%s);'%I(s)+(' ax=%s; an=hTamanho(D,ax);'%I(s) if guarda else ''))
        elif ln in('NOP','WAITQ','B','JR')+IB: pass
        else: raise Exception(ln)
        uw=None
        if n!='NOP':
            cl='A' if n in ARI else 'N'
            if n=='CLIP': post.append('cl=(cl<<6)|hClip(%s,%s);'%(f(fs,'A',(0,1,2)),f(ft,'A',(3,))))
            elif n=='ITOF': uw=(ft,('_mm_cvtepi32_ps(_mm_castps_si128(v%d))' if b=='0' else '_mm_mul_ps(_mm_cvtepi32_ps(_mm_castps_si128(v%d)),_mm_set1_ps(1.0f/'+str(1<<int(b))+'.0f))')%fs)
            elif n=='FTOI': uw=(ft,'hFtoi(%s,%s)'%(f(fs,'A',DC),{'0':'1.0f','4':'16.0f','12':'4096.0f','15':'32768.0f'}[b]))
            else:
                a=f(fs,cl,(0,1,2) if n[:2]=='OP' else DC)
                if n[:2]=='OP':
                    x=sh(a,1,2,0,3); y=sh(f(ft,cl,(0,1,2)),2,0,1,3); e='_mm_mul_ps(%s,%s)'%(x,y); d=14
                    if n=='OPMSUB': xx,yy,kd='acc',e,1; e='_mm_sub_ps(acc,%s)'%e
                    else: xx,yy,kd=x,y,2
                else:
                    if b=='v': y=f(ft,cl,DC)
                    elif b=='q': y='q%d'%info['qv']
                    elif b=='i': y='ri'
                    else: j='xyzw'.index(b); y=sh(f(ft,cl,(j,)),j,j,j,j) if ft else '_mm_set1_ps(%s)'%('1.0f' if b=='w' else '0.0f')
                    g=n[:-1] if n.endswith('A') else n; xx,yy=a,y; kd={'ADD':0,'SUB':1,'MUL':2,'MADD':0,'MSUB':1}.get(g)
                    if g in('MADD','MSUB'): yy='_mm_mul_ps(%s,%s)'%(a,y); xx='acc'
                    e={'ADD':'_mm_add_ps(%s,%s)','SUB':'_mm_sub_ps(%s,%s)','MUL':'_mm_mul_ps(%s,%s)','MADD':'_mm_add_ps(%s,%s)','MSUB':'_mm_sub_ps(%s,%s)','MAX':'_mm_max_ps(%s,%s)','MINI':'_mm_min_ps(%s,%s)'}[g]%(xx,yy)
                if n in ARI:
                    if p in precisa: pre.append('m%x=%s(%s,%d);'%(p,'hSinalZero' if zero else 'hSinal',e,d))
                    if p in finais: pre.append('fx%x=%s; fy%x=%s;'%(p,xx,p,yy)); fk[p]=(kd,d)
                if fd<0: uw=('acc',e)
                elif fd: uw=(fd,e)
        s1=''; tx=[]; nm=lambda r: 'acc' if r=='acc' else 'v%d'%r
        if lvf and uw and uw[0]==lvf[0]: s1='const __m128 L=%s; '%lvf[1]; tx=['v%d=%s;'%(lvf[0],blend('v%d'%lvf[0],'L',lvf[2])),'v%d=%s;'%(uw[0],blend('v%d'%uw[0],uw[1],d))]; assert 0,hex(p)
        elif lvf and uw: s1='const __m128 L=%s; '%lvf[1]; tx=['%s=%s;'%(nm(uw[0]),blend(nm(uw[0]),uw[1],d)),'v%d=%s;'%(lvf[0],blend('v%d'%lvf[0],'L',lvf[2]))]
        elif uw: tx=['%s=%s;'%(nm(uw[0]),blend(nm(uw[0]),uw[1],d))]
        elif lvf: tx=['v%d=%s;'%(lvf[0],blend('v%d'%lvf[0],lvf[1],lvf[2]))]
        if uw and uw[0]!='acc': wvf.add(uw[0])
        if lvf: wvf.add(lvf[0])
        x=s1+' '.join(pre+tx+post)
        if viw and viw[0]&15:
            wvi.add(viw[0]&15)
            if ln=='MTIR' and uw and uw[0]==s: x='const uint32_t t='+viw[1]+'; '+x; viw=(viw[0],'t')
            if ln in ATR: x+=' ob=i%d;'%(viw[0]&15)
            x+=' i%d=(%s)&0xFFFFu;'%(viw[0]&15,viw[1])
        return '{ '+x+' }' if x.strip() else ''
    # junta nos equivalentes: mesmo comportamento e mesmos sucessores
    inv={v:k for k,v in nos.items()}
    def assin(k):
        ops,fim=blocos[k]; r=[]
        for p,c,i in ops:
            l=dec(p)[1]; u=dec(p)[0]; r.append((p,c,i['qv'] if u[1]=='q' else 0,i['mv'] if l[0]=='FMAND' else 0,i['pv'] if l[0]=='MFP' else 0,i['cs'] if l[0][:2]=='FC' else 0,i['at'] if l[0] in IB and i['at'] in(l[2],l[3]) else 0))
        return tuple(r),fim if fim[0]=='fim' else fim[0]
    cls={k:assin(k) for k in blocos}; n0=0
    while True:
        ids={}; c2={}
        for k in blocos:
            fim=blocos[k][1]; sg=(cls[k],)+(tuple(cls[inv[x]] for x in fim[1:] if x is not None and x in inv and fim[0]!='fim') if fim[0]=='go' else tuple(cls[inv[x]] for x in fim[2:] if x is not None) if fim[0] in('br','jr') else ())
            c2[k]=ids.setdefault(sg,len(ids))
        cls=c2
        if len(ids)==n0: break
        n0=len(ids)
    rep={}
    for k in sorted(blocos,key=lambda k:nos[k]): rep.setdefault(cls[k],k)
    R={nos[k]:nos[rep[cls[k]]] for k in blocos}; precisa=set(); finais=set(); nb={}
    for k in rep.values():
        ops,fim=blocos[k]
        fim=('go',R[fim[1]]) if fim[0]=='go' else fim[:2]+tuple(R[x] for x in fim[2:]) if fim[0]=='jr' else ('br',fim[1],R[fim[2]],None if fim[3] is None else R[fim[3]]) if fim[0]=='br' else fim
        nb[k]=(ops,fim)
        for p,c,i in ops:
            if dec(p)[1][0]=='FMAND': precisa.add(i['mv'])
        if fim[0]=='fim': finais.add(fim[2])
    blocos=nb
    for s_ in starts: nos[(s_,V0)]=R[nos[(s_,V0)]]
    vivo={p:set() for p in vis}; muda=True
    while muda:
        muda=False
        for p in vis:
            _,_,vr,vw=lrw(dec(p)[1]); n=vr|(set().union(*[vivo[q] for q in suc.get(p,()) if q in vivo] or [set()])-vw)
            if n!=vivo[p]: vivo[p]=n; muda=True
    fk={}; out=[]
    todas=sorted(blocos,key=lambda k:(k[0],nos[k]));
    for ix,k in enumerate(todas):
        ops,fim=blocos[k]; out.append('N%d: ; // %x'%(nos[k],k[0])); cy=0
        for i,(p,c,info) in enumerate(ops):
            l=dec(p)[1]
            if l[0]=='XGKICK': out.append('    cy+=%d;'%(cy+c-1)); cy=1-0; out.append('    '+par(p,info)); continue
            cy+=c
            if l[0] in IB and p not in salto:
                g=lambda r: 'ob' if r and info['at']==r else I(r)
                a,b=g(l[3]),g(l[2]); x={'IBEQ':'%s==%s'%(a,b),'IBNE':'%s!=%s'%(a,b),'IBLTZ':'(%s&0x8000u)!=0u'%a,'IBGEZ':'(%s&0x8000u)==0u'%a,'IBGTZ':'int16_t(%s)>0'%a,'IBLEZ':'int16_t(%s)<=0'%a}[l[0]]
                out.append('    c=%s;'%x)
            if guarda and l[0] in('SQ','SQI','ISW'):
                r=l[3] if l[0]=='ISW' else l[2]; im=0 if l[0]=='SQI' else l[5]
                out.append('    hGuarda(ctx,kick,ax,an,cy+%d,%s);'%(cy-1,'%s%+d'%(I(r),im) if im else I(r)))
            x=par(p,info)
            if x: out.append('    '+x)
        if cy: out.append('    cy+=%d;'%cy)
        prox=nos[todas[ix+1]] if ix+1<len(todas) else None
        if fim[0]=='go':
            if fim[1]!=prox: out.append('    goto N%d;'%fim[1])
        elif fim[0]=='jr': out.append('    switch (%s) { %s default: goto N%d; }'%(I(dec(fim[1])[1][3]),' '.join('case %d: goto N%d;'%x for x in list(zip(saidas[fim[1]],fim[2:]))[:-1]),fim[-1]))
        elif fim[0]=='br':
            if fim[3] is None: out.append('    goto N%d;'%fim[2])
            else: out.append('    if(c) goto N%d;%s'%(fim[2],'' if fim[3]==prox else ' goto N%d;'%fim[3]))
        else: out.append('    cy+=%d; pc=0x%x; %sgoto fim;'%(fim[1],fim[3],'' if fim[2]=='e' else 'fx=fx%x; fy=fy%x; fq=0x%x; '%(fim[2],fim[2],fim[2])))
    fin=sorted(x for x in finais if x!='e'); pre_=sorted(x for x in precisa if x!='e')
    txt='\n'.join(out); alvos=set(re.findall(r'goto (N\d+)',txt+' '.join('goto N%d'%nos[(s,V0)] for s in starts)))
    out=[x for x in out if not(re.match(r'N\d+: ;',x) and x.split(':')[0] not in alvos)]; usa=lambda r,n: [v for v in range(1,n) if v in (wvf if r=='v' else wvi) or re.search(r'\b%s%d\b'%(r,v),txt)]
    H=['// %s: image %s, resumed at %s'%(nome,chave,', '.join('0x%x'%s for s in starts)),'static __attribute__((noinline)) uint64_t hleLot%s(VU1State &s, uint8_t *mem, uint32_t top, uint32_t itop, uint64_t cy, VU1Interpreter &ctx, uint64_t (*kick)(VU1Interpreter &, uint64_t, uint32_t))'%nome,'{','    float *const D = reinterpret_cast<float *>(mem);',
       '    __m128 '+', '.join('v%d = _mm_loadu_ps(s.vf[%d])'%(v,v) for v in usa('v',32))+';','    uint32_t '+', '.join('i%d = uint32_t(s.vi[%d]) & 0xFFFFu'%(v,v) for v in usa('i',16))+';',
       '    __m128 acc = _mm_loadu_ps(s.acc), ri = _mm_set1_ps(s.i), q0 = _mm_set1_ps(s.q), q1 = q0, fx = acc, fy = acc%s;'%''.join(', fx%x = acc, fy%x = acc'%(x,x) for x in fin),
       '    uint32_t st = s.status, pc = s.pc, fq = 0, ob = 0, me = s.mac%s; uint64_t cl = s.clip; bool c = false; (void)me; (void)ob; (void)c; (void)q1;'%''.join(', m%x = 0'%x for x in pre_)]
    if guarda: H.append('    uint32_t ax = 0, an = 0; // the packet in flight: address and qwords')
    if usap: H.append('    __m128 p0 = _mm_set1_ps(s.p), p1 = p0; (void)p1;')
    H.append('    switch (pc) { %s default: return ~0ull; }'%' '.join('case 0x%x: goto N%d;'%(s,nos[(s,V0)]) for s in starts))
    T=['fim:','    '+' '.join('_mm_storeu_ps(s.vf[%d], v%d);'%(v,v) for v in sorted(wvf)),'    '+' '.join('s.vi[%d] = int16_t(i%d);'%(v,v) for v in sorted(wvi)),
       '    _mm_storeu_ps(s.acc, acc); s.i = _mm_cvtss_f32(ri); s.q = _mm_cvtss_f32(q0); s.clip = uint32_t(cl) & 0xFFFFFFu; s.pc = pc; s.top = top; s.itop = itop; s.stoppedByD = s.stoppedByT = false;',
       '    switch (fq) { '+' '.join('case 0x%x: hFimFlags(s, st, fx, fy, %d, %d); break;'%(x,*fk[x]) for x in fin)+' default: s.status = st; }']
    if usap: T.append('    s.p = _mm_cvtss_f32(p0);')
    T+=['    return cy;','}']
    print(nome,'nos',len(blocos),'lideres',len(lid),'pares',len(vis),'precisa',len(precisa),'finais',len(finais),'vi de entrada',{hex(s):sorted(vivo[s]) for s in starts},'maior',max(sum(1 for k in blocos if k[0]==p) for p in lid),file=sys.stderr)
    # the code the lots can reach, as [first, last] pcs, and its FNV-1a (one step per 32-bit word)
    faixas=[]; soma=14695981039346656037
    for p in sorted(vis):
        if faixas and faixas[-1][1]==p-8: faixas[-1][1]=p
        else: faixas.append([p,p])
        for w in W[p//4:p//4+2]: soma=((soma^w)*1099511628211)&(2**64-1)
    print(nome,'codigo',' '.join('%x-%x'%tuple(x) for x in faixas),file=sys.stderr)
    C=['constexpr uint16_t kFaixas%s[][2] = {%s};'%(nome,', '.join('{0x%x, 0x%x}'%tuple(x) for x in faixas)),'constexpr uint64_t kSoma%s = 0x%016xull;'%(nome,soma)]
    return '\n'.join(C+H+out+T)+'\n'
def recs(p):
    with open(p,'rb') as f:
        while True:
            h=f.read(32)
            if len(h)<32: return
            w=struct.unpack('<8I',h); s,c,d=w[5],w[6],w[7]; b=f.read(2*s+c+2*d)
            if len(b)<2*s+c+2*d: return
            yield h[:4],b[s:s+c]
def fnv(c,m={}):
    if c not in m:
        k=14695981039346656037
        for x in c: k=((k^x)*1099511628211)&(2**64-1)
        m[c]=k
    return m[c]
# name, code hash, resume addresses and what the caller guarantees (the acceptance test of ps2_vu1_hle.cpp):
#   volta  VI that hold a return address at the resume, in pairs
#   fixo   ILW that always read the same value (a return address), or one of several
#   salto  branches that always, or never, are taken: an empty light list, 1020.w = 0, 1023.z = 0 and
#          1023.x = 10; V: 1023.x has the bits of 10
#   zero   the program tests the zero flags of the MAC, not only the signs
#   guarda the scratch area of the clipper reaches the other output buffer: a store into the packet in flight first
#          lets the transfer catch up
FAM=[('L','f306906b',[0x3968],dict(volta={15:0x198//8},fixo={0x1d0:0x1ff8//8},salto={0x218:True,0xc68:False},guarda=True)),
     ('P1','ecf39b88',[0x10f0,0x2208,0xdc0],{}),('P2','e43bcbb6',[0x11e8,0x2308,0xe88],{}),
     ('P3','9061475d',[0x1c20,0x2d40,0x18c0],dict(salto={0xd0:False,0x4f8:True,0xc08:False,0xc60:True})),
     ('P4','3075dec8',[0x1080,0x22c0,0xc70],{}),
     ('S','bc29e2b9',[0x2d78],dict(volta={15:0x138//8},fixo={0x170:(0x1000//8,0x1120//8,0x12a0//8,0x13e8//8,0x15d0//8)},guarda=True,zero=True)),
     ]
SOLTAS=[('V','796a5357',[0xf20,0xbe8,0x2040],dict(salto={0x110:True}))]
def main():
    img={}
    fam=FAM
    for tr in sys.argv[2:]:
        m=re.search(r'prog1-0000-([0-9a-f]{16})\.bin$',tr)
        if m:
            img[m[1]]=open(tr,'rb').read().ljust(16384,b'\0'); fam=[x for x in SOLTAS if m[1].startswith(x[1])]; continue
        for kind,code in recs(tr):
            if kind==b'VUR1': img.setdefault('%016x'%fnv(code),code)
        if all(any(h.startswith(k) for h in img) for _,k,_,_ in FAM): break
    out=[]
    for n,k,S,o in fam:
        h=next((h for h in img if h.startswith(k)),None)
        if h is None: sys.exit('no lot of %s in the traces'%n)
        out.append(gera(n,h,img[h],S,**o))
    with open(sys.argv[1],'w',newline='\n') as f:
        f.write('// Generated by ps2recomp/diagnostics/vu1_hle_draw_gen.py from the game\'s own microcode: do not edit.\n'+'\n'.join(out))
if __name__=='__main__': main()
