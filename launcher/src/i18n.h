#pragma once
#include <initializer_list>
#include <string>
#include <vector>

namespace launcher
{
    // The interface is written in Brazilian Portuguese; the catalog (i18n.cpp) has the English for each text.
    enum class Language { Portuguese, English };
    struct Translation { const char *pt, *en; };

    const std::vector<Translation> &catalog();
    Language languageFromCode(const std::string &code); // "pt" or "en"
    const char *languageCode(Language language);

    void setLanguage(Language language);
    Language language();

    // The text in the current language. A text outside the catalog (a path, a name) comes back as it is.
    const char *tr(const char *pt);

    // Status texts are kept untranslated, with their arguments, and translated when drawn: they follow a language
    // change. `pt` has one %s for each argument.
    std::string message(const char *pt, std::initializer_list<std::string> args);
    std::string trMessage(const std::string &stored);
}
