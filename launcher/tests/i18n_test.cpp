// ninja -C launcher/build i18n_test && launcher/build/i18n_test
#include "../src/i18n.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

using namespace launcher;

namespace
{
    int failures = 0;
    void check(bool ok, const std::string &what)
    {
        std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str());
        failures += !ok;
    }

    std::string placeholders(const std::string &s)
    {
        std::string out;
        for (size_t i = 0; i + 1 < s.size(); ++i)
            if (s[i] == '%') out += s[++i];
        return out;
    }

    struct Literal { std::string text, call; int argument; }; // the innermost call it is in, and which argument

    // String literals of a C++ source, adjacent ones joined; comments and preprocessor lines skipped.
    std::vector<Literal> literals(const std::string &src)
    {
        std::vector<Literal> out;
        struct Call { std::string name; int argument; };
        std::vector<Call> calls;
        std::string word;
        bool joined = false, lineStart = true;
        for (size_t i = 0; i < src.size(); ++i)
        {
            const char c = src[i];
            if ((c == '/' && src.compare(i, 2, "//") == 0) || (c == '#' && lineStart))
            {
                i = src.find('\n', i);
                if (i == std::string::npos) break;
                lineStart = true;
                continue;
            }
            if (c == '\n') lineStart = true;
            if (std::isspace((unsigned char)c)) continue;
            lineStart = false;
            if (c == '\'')
            {
                for (++i; src[i] != '\''; ++i) i += src[i] == '\\';
                joined = false;
                continue;
            }
            if (c == '"')
            {
                std::string text;
                for (++i; src[i] != '"'; ++i)
                {
                    if (src[i] != '\\') { text += src[i]; continue; }
                    ++i;
                    text += src[i] == 'n' ? '\n' : src[i];
                }
                if (joined) out.back().text += text;
                else out.push_back({text, calls.empty() ? "" : calls.back().name, calls.empty() ? 0 : calls.back().argument});
                joined = true;
                continue;
            }
            joined = false;
            if (std::isalnum((unsigned char)c) || c == '_') { word += c; if (i + 1 < src.size() && !std::isalnum((unsigned char)src[i + 1]) && src[i + 1] != '_' && src[i + 1] != '(') word.clear(); continue; }
            if (c == '(' || c == '{') calls.push_back({c == '(' ? word : "{", 0});
            if ((c == ')' || c == '}') && !calls.empty()) calls.pop_back();
            if (c == ',' && !calls.empty()) ++calls.back().argument;
            word.clear();
        }
        return out;
    }

    // Accented Latin letters are what tells a Portuguese text from an identifier (× · … — and arrows are not letters).
    bool hasAccent(const std::string &s)
    {
        for (size_t i = 0; i + 1 < s.size(); ++i)
            if ((unsigned char)s[i] == 0xC3 && (unsigned char)s[i + 1] != 0x97) return true;
        return false;
    }

    bool isShownText(const Literal &l)
    {
        if (l.call == "tr" || l.call == "message" || l.call == "rowLabel" || l.call == "toggleRow") return l.argument < 2;
        return (l.call == "beginCard" && l.argument == 1) || hasAccent(l.text);
    }
}

int main()
{
    std::set<std::string> known;
    bool complete = true, sameArguments = true;
    for (const Translation &t : catalog())
    {
        if (!known.insert(t.pt).second) check(false, std::string("repeated in the catalog: ") + t.pt);
        complete &= *t.en != 0;
        if (placeholders(t.pt) != placeholders(t.en)) { sameArguments = false; std::printf("      %s\n", t.pt); }
    }
    check(complete, "every catalog text has English");
    check(sameArguments, "translations keep the placeholders");

    // Same in both languages.
    const std::set<std::string> neutral = {"Launcher", "ISO", "recomp/disc", "Widescreen 16:9", "Português", "Português (Brasil)", "Français", "Español"};
    size_t shown = 0, missing = 0;
    for (const char *name : {"ui.cpp", "launcher.cpp"})
    {
        std::ifstream in(std::string(LAUNCHER_SOURCE_DIR) + "/" + name, std::ios::binary);
        const std::string src((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        for (const Literal &l : literals(src))
        {
            if (!isShownText(l) || l.text.size() <= 2 || neutral.count(l.text)) continue; // <= 2: an accented letter
            ++shown;
            if (!known.count(l.text)) { ++missing; std::printf("      %s: not translated: \"%s\"\n", name, l.text.c_str()); }
        }
    }
    check(shown > 100, "the scan found the interface texts (" + std::to_string(shown) + ")");
    check(missing == 0, "every interface text is in the catalog");

    check(std::strcmp(tr("Vídeo"), "Vídeo") == 0, "Portuguese is the default");
    const std::string notFound = message("ISO não encontrada: %s", {"C:/100%s.iso"});
    const std::string mod = message("O mod \"%s\" falhou ao ativar (código %s)", {"HD %s", "3"});
    check(trMessage(notFound) == "ISO não encontrada: C:/100%s.iso", "message in Portuguese");
    setLanguage(Language::English);
    check(std::strcmp(tr("Vídeo"), "Video") == 0, "switches to English");
    check(std::strcmp(tr("C:/jogo.iso"), "C:/jogo.iso") == 0 && tr(nullptr) == nullptr, "other texts are left as they are");
    check(trMessage(notFound) == "ISO not found: C:/100%s.iso", "a stored message follows the language");
    check(trMessage(mod) == "The mod \"HD %s\" failed to turn on (code 3)", "arguments are not taken for placeholders");
    check(languageFromCode("en") == Language::English && languageFromCode("?") == Language::Portuguese, "language codes");
    return failures != 0;
}
