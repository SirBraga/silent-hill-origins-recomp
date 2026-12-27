#include "i18n.h"
#include <string_view>
#include <unordered_map>

namespace launcher
{
    namespace
    {
        constexpr char kArgumentSeparator = '\x1f';
        Language g_language = Language::Portuguese;
    }

    const std::vector<Translation> &catalog()
    {
        static const std::vector<Translation> texts = {
            // navigation and headers
            {"Jogar", "Play"},
            {"Vídeo", "Video"},
            {"Controles", "Controls"},
            {"Avançado", "Advanced"},
            {"Sobre", "About"},
            {"As mudanças valem na próxima vez que o jogo abrir.", "Changes apply the next time the game opens."},
            {"Clique em uma tecla e pressione a nova. O botão direito remove.", "Click a key and press the new one. Right-click removes it."},
            {"O controle segue os botões do PS2.", "The controller follows the PS2 buttons."},
            {"Cada pasta em mods/ é um pacote.", "Each folder in mods/ is a package."},
            {"Disco, idioma do jogo e diagnóstico.", "Disc, game language and diagnostics."},
            {"Restaurar padrão", "Restore defaults"},
            {"Recarregar", "Reload"},
            {"Encerrar", "Stop"},
            {"Extraindo %d%%", "Extracting %d%%"},

            // play page
            {"Escolha a ISO do Silent Hill Origins", "Choose the Silent Hill Origins ISO"},
            {"Todos", "All"},
            {"Pronto para jogar", "Ready to play"},
            {"Motor do jogo não encontrado", "Game engine not found"},
            {"Ver o log", "View the log"},
            {"Gráficos %d×", "Graphics %d×"},
            {"Extraindo os arquivos do disco", "Extracting the disc files"},
            {"Abrir o jogo ao terminar", "Start the game when done"},
            {"Só acontece na primeira vez. Depois a ISO não é mais necessária.", "This happens only once. The ISO is not needed afterwards."},
            {"Para começar, escolha a ISO do jogo (SLUS-21731).", "To begin, choose the game's ISO (SLUS-21731)."},
            {"Escolher ISO…", "Choose ISO…"},
            {"Extrair esta ISO", "Extract this ISO"},
            {"Ou arraste o arquivo para esta janela.", "Or drop the file on this window."},
            {"Arquivo não encontrado", "File not found"},
            {"ISO válida, mas não parece ser Silent Hill Origins (SLUS-21731)",
             "Valid ISO, but it does not look like Silent Hill Origins (SLUS-21731)"},
            {"Não é uma imagem ISO 9660", "Not an ISO 9660 image"},

            // video page
            {"Janela", "Window"},
            {"Resolução da janela", "Window resolution"},
            {"Personalizada", "Custom"},
            {"Largura e altura", "Width and height"},
            {"Tela cheia", "Full screen"},
            {"Usa a opção 16:9 do próprio jogo", "Uses the game's own 16:9 option"},
            {"Quadros por segundo", "Frames per second"},
            {"30 é o original; acima de 60 exige mais do PC", "30 is the original; above 60 asks more of the PC"},
            {"Monitor", "Monitor"},
            {"Imagem", "Picture"},
            {"Resolução interna", "Internal resolution"},
            {"Múltiplo da resolução do PS2", "Multiple of the PS2 resolution"},
            {"Priorizar os quadros por segundo", "Prioritize frame rate"},
            {"Baixa a resolução interna nas cenas em que a placa não dá conta", "Lowers the internal resolution in scenes the GPU cannot keep up with"},
            {"Gama", "Gamma"},
            {"Acima de 1 clareia as sombras", "Above 1 brightens the shadows"},
            {"Renderizador", "Renderer"},
            {"módulo não encontrado", "module not found"},
            {"Efeitos opcionais", "Optional effects"},
            {"Suavizar bordas", "Anti-aliasing"},
            {"SMAA deixa as bordas limpas sem borrar; FXAA é mais leve", "SMAA cleans edges without blurring; FXAA is lighter"},
            {"Desligado", "Off"},
            {"Nitidez", "Sharpening"},
            {"Realça detalhes e texturas sem criar halos", "Brings out detail and textures without halos"},
            {"Intensidade da nitidez", "Sharpening strength"},
            {"Oclusão de ambiente", "Ambient occlusion"},
            {"Sombra nos cantos e onde objetos se encostam", "Shadows in corners and where objects touch"},
            {"Intensidade da oclusão", "Occlusion strength"},
            {"Sombras suaves", "Soft shadows"},
            {"Tira o serrilhado da sombra da lanterna", "Smooths the jagged flashlight shadow"},
            {"Suavidade", "Softness"},
            {"Halo das luzes", "Light glow (bloom)"},
            {"Brilho em volta do fogo, da lanterna e dos faróis", "Glow around fire, the flashlight and headlights"},
            {"Intensidade do halo", "Glow strength"},
            {"Reduzir granulado", "Reduce film grain"},
            {"Menos chuvisco na imagem: cores e texturas mais limpas", "Less noise in the picture: cleaner colors and textures"},
            {"Granulado restante", "Grain left"},
            {"0 tira tudo", "0 removes all of it"},

            // controls page
            {"Teclado e mouse", "Keyboard and mouse"},
            {"Controle", "Controller"},
            {"Mouse", "Mouse"},
            {"Nenhum controle detectado. Conecte um por USB ou Bluetooth.", "No controller detected. Connect one by USB or Bluetooth."},
            {"Botões equivalentes no padrão Xbox (ainda não editáveis)", "Equivalent Xbox buttons (not editable yet)"},
            {"Clique do analógico esq.", "Left stick click"},
            {"Clique do analógico dir.", "Right stick click"},
            {"Ver", "View"},
            {"Analógico esq. ↑", "Left stick ↑"},
            {"Analógico esq. ↓", "Left stick ↓"},
            {"Analógico esq. ←", "Left stick ←"},
            {"Analógico esq. →", "Left stick →"},
            {"Analógico dir. ↑", "Right stick ↑"},
            {"Analógico dir. ↓", "Right stick ↓"},
            {"Analógico dir. ←", "Right stick ←"},
            {"Analógico dir. →", "Right stick →"},
            {"pressione…", "press a key…"},
            {"Esta tecla também está em outra ação", "This key is also used by another action"},
            {"Sensibilidade da câmera", "Camera sensitivity"},
            {"O mouse controla a câmera", "The mouse moves the camera"},
            {"Botões", "Buttons"},
            {"Gatilhos", "Triggers"},
            {"Sistema", "System"},
            {"Direcional", "D-pad"},
            {"Movimento", "Movement"},
            {"Câmera", "Camera"},
            {"Cruz (X)", "Cross (X)"},
            {"Círculo (O)", "Circle (O)"},
            {"Quadrado", "Square"},
            {"Triângulo", "Triangle"},
            {"Select (pular vídeo)", "Select (skip video)"},
            {"Direcional ↑", "D-pad ↑"},
            {"Direcional ↓", "D-pad ↓"},
            {"Direcional ←", "D-pad ←"},
            {"Direcional →", "D-pad →"},
            {"Analógico esquerdo ↑", "Left stick ↑"},
            {"Analógico esquerdo ↓", "Left stick ↓"},
            {"Analógico esquerdo ←", "Left stick ←"},
            {"Analógico esquerdo →", "Left stick →"},
            {"Câmera ↑", "Camera ↑"},
            {"Câmera ↓", "Camera ↓"},
            {"Câmera ←", "Camera ←"},
            {"Câmera →", "Camera →"},
            {"Espaço", "Space"},
            {"Shift esq.", "Left Shift"},
            {"Shift dir.", "Right Shift"},
            {"Ctrl esq.", "Left Ctrl"},
            {"Ctrl dir.", "Right Ctrl"},
            {"Alt esq.", "Left Alt"},
            {"Alt dir.", "Right Alt"},
            {"Tecla ", "Key "},

            // mods, about and advanced pages
            {"Nenhum mod encontrado em mods/.", "No mods found in mods/."},
            {"Feito por Pedro Braga", "Made by Pedro Braga"},
            {"Launcher do Silent Hill Origins recompilado: o jogo do PS2 traduzido por recompilação estática para rodar de forma nativa, sem emulação.",
             "Launcher for the recompiled Silent Hill Origins: the PS2 game, statically recompiled to run natively, with no emulation."},
            {"Versão", "Version"},
            {"Jogo", "Game"},
            {"Créditos", "Credits"},
            {"Ícones de controle", "Controller icons"},
            {"Interface", "Interface"},
            {"Janela e entrada", "Window and input"},
            {"Recompilador", "Recompiler"},
            {"Idioma do jogo", "Game language"},
            {"O português usa a tradução do projeto", "Portuguese uses the project's translation"},
            {"Disco", "Disc"},
            {"Caminho da ISO (ou arraste o arquivo para cá)", "Path to the ISO (or drop the file here)"},
            {"Procurar…", "Browse…"},
            {"Arquivos extraídos", "Extracted files"},
            {"Extrair de novo", "Extract again"},
            {"Extraindo…", "Extracting…"},
            {"Prontos: a ISO não é mais necessária", "Ready: the ISO is no longer needed"},
            {"Escolha a ISO: ela é extraída automaticamente", "Choose the ISO: it is extracted automatically"},
            {"Diagnóstico", "Diagnostics"},
            {"Mostrar FPS no terminal", "Show FPS in the terminal"},
            {"Desligado, só registra travadas", "When off, only stutters are logged"},
            {"Modo depuração", "Debug mode"},
            {"Painel de depuração do jogo", "The game's debug panel"},
            {"Motor do jogo", "Game engine"},
            {"encontrado", "found"},
            {"não encontrado", "not found"},
            {"Pasta do projeto", "Project folder"},
            {"Log da última execução", "Log of the last run"},
            {"Atualizar", "Refresh"},
            {"(sem log ainda — inicie o jogo)", "(no log yet — start the game)"},
            {"Variáveis de ambiente", "Environment variables"},
            {"(vazio)", "(empty)"},

            // status and errors
            {"O macOS abriu o launcher numa cópia isolada. No Terminal, rode: xattr -dr com.apple.quarantine <pasta do jogo> e abra de novo (veja o LEIA-ME).",
             "macOS opened the launcher from an isolated copy. In Terminal, run: xattr -dr com.apple.quarantine <game folder> and open it again (see LEIA-ME)."},
            {"O mod \"%s\" falhou ao ativar (código %s)", "The mod \"%s\" failed to turn on (code %s)"},
            {"O mod \"%s\" falhou ao desativar (código %s)", "The mod \"%s\" failed to turn off (code %s)"},
            {"A ISO não é uma imagem ISO 9660", "The ISO is not an ISO 9660 image"},
            {"Falha ao ler um diretório da ISO", "Could not read a folder of the ISO"},
            {"Não foi possível criar %s", "Could not create %s"},
            {"Falha ao ler %s", "Could not read %s"},
            {"Falha ao ler a ISO", "Could not read the ISO"},
            {"Runtime não encontrado. Compile o runtime primeiro (ps2recomp/rebuild_ee.sh).",
             "Runtime not found. Build the runtime first (ps2recomp/rebuild_ee.sh)."},
            {"Aguarde: extraindo o disco", "Please wait: extracting the disc"},
            {"Escolha a ISO do jogo (ela é extraída uma vez; depois não é mais necessária)",
             "Choose the game's ISO (it is extracted once and not needed afterwards)"},
            {"ISO não encontrada: %s", "ISO not found: %s"},
            {"Extraindo o disco para recomp/disc (só na primeira vez)…", "Extracting the disc to recomp/disc (first time only)…"},
            {"ELF não encontrado: %s", "ELF not found: %s"},
            {"Falha ao iniciar o jogo", "Could not start the game"},
            {"fork falhou", "fork failed"},
            {"Jogo em execução", "Game running"},
            {"Jogo em execução, com os textos da própria ISO (a tradução do projeto não se encaixa nela)",
             "Game running with the ISO's own texts (the project's translation does not fit this ISO)"},
            {"O jogo foi encerrado", "The game was closed"},
            {"O jogo terminou com erro (veja o log)", "The game ended with an error (see the log)"},
        };
        return texts;
    }

    Language languageFromCode(const std::string &code) { return code == "en" ? Language::English : Language::Portuguese; }
    const char *languageCode(Language language) { return language == Language::English ? "en" : "pt"; }
    void setLanguage(Language language) { g_language = language; }
    Language language() { return g_language; }

    const char *tr(const char *pt)
    {
        if (!pt || g_language == Language::Portuguese) return pt;
        static const std::unordered_map<std::string_view, const char *> english = []
        {
            std::unordered_map<std::string_view, const char *> m;
            for (const Translation &t : catalog()) m.emplace(t.pt, t.en);
            return m;
        }();
        const auto it = english.find(pt);
        return it == english.end() ? pt : it->second;
    }

    std::string message(const char *pt, std::initializer_list<std::string> args)
    {
        std::string stored = pt;
        for (const std::string &a : args) stored += kArgumentSeparator + a;
        return stored;
    }

    std::string trMessage(const std::string &stored)
    {
        size_t end = stored.find(kArgumentSeparator);
        std::string text = tr(stored.substr(0, end).c_str());
        for (size_t at = 0; end != std::string::npos;)
        {
            const size_t begin = end + 1;
            end = stored.find(kArgumentSeparator, begin);
            const std::string arg = stored.substr(begin, end == std::string::npos ? end : end - begin);
            at = text.find("%s", at);
            if (at == std::string::npos) break;
            text.replace(at, 2, arg);
            at += arg.size();
        }
        return text;
    }
}
