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
            // navigation, header and rail
            {"Jogar", "Play"},
            {"Vídeo", "Video"},
            {"Controles", "Controls"},
            {"Avançado", "Advanced"},
            {"Sobre", "About"},
            {"por Pedro Braga", "by Pedro Braga"},
            {"Aponte para a imagem do disco e inicie.", "Point to the disc image and start."},
            {"Janela, proporção e taxa de atualização do jogo.", "Game window, aspect ratio and frame rate."},
            {"Escolha o dispositivo. No teclado, clique em uma tecla e pressione a nova.",
             "Choose the device. For the keyboard, click a key and press the new one."},
            {"Pacotes em mods/<nome>/mod.ini: variáveis de ambiente e comandos de instalação.",
             "Packages in mods/<name>/mod.ini: environment variables and install commands."},
            {"Diagnóstico e o ambiente que será passado ao jogo.", "Diagnostics and the environment passed to the game."},
            {"Quem fez, versão e créditos.", "Author, version and credits."},
            {"Restaurar padrão", "Restore defaults"},
            {"Recarregar", "Reload"},
            {"Pronto para jogar", "Ready to play"},
            {"Motor não compilado", "Engine not built"},
            {"EXTRAINDO %d%%", "EXTRACTING %d%%"},
            {"ENCERRAR", "STOP"},
            {"JOGAR", "PLAY"},
            {"CONFIGURAÇÃO ATUAL", "CURRENT SETTINGS"},
            {"Janela", "Window"},
            {"Quadros", "Frames"},
            {"Gráficos", "Graphics"},
            {"Proporção", "Aspect"},
            {"cheia", "full"},
            {"Nativo", "Native"},
            {"ativo", "active"},
            {"ativos", "active"},

            // play page
            {"Escolha a ISO do Silent Hill Origins", "Choose the Silent Hill Origins ISO"},
            {"Todos", "All"},
            {"IMAGEM DO DISCO", "DISC IMAGE"},
            {"Caminho da ISO (ou arraste o arquivo para cá)", "Path to the ISO (or drop the file here)"},
            {"Procurar…", "Browse…"},
            {"Arquivo não encontrado", "File not found"},
            {"ISO válida, mas não parece ser Silent Hill Origins (SLUS-21731)",
             "Valid ISO, but it does not look like Silent Hill Origins (SLUS-21731)"},
            {"Não é uma imagem ISO 9660", "Not an ISO 9660 image"},
            {"ARQUIVOS DO DISCO", "DISC FILES"},
            {"Pasta", "Folder"},
            {"o jogo lê os arquivos extraídos daqui", "the game reads the extracted files from here"},
            {"Extraindo…", "Extracting…"},
            {"Pronto: a ISO não é mais necessária", "Ready: the ISO is no longer needed"},
            {"Escolha a ISO: ela é extraída automaticamente", "Choose the ISO: it is extracted automatically"},
            {"Extrair de novo", "Extract again"},
            {"SISTEMA", "SYSTEM"},
            {"Motor do jogo", "Game engine"},
            {"encontrado", "found"},
            {"não compilado (ps2recomp/build.sh)", "not built (ps2recomp/build.sh)"},
            {"Estado", "Status"},
            {"Pronto", "Ready"},
            {"Pasta do projeto", "Project folder"},
            {"LOG DA ÚLTIMA EXECUÇÃO", "LOG OF THE LAST RUN"},
            {"Atualizar", "Refresh"},
            {"(sem log ainda — inicie o jogo)", "(no log yet — start the game)"},

            // video page
            {"JANELA", "WINDOW"},
            {"Resolução da janela", "Window resolution"},
            {"Personalizada", "Custom"},
            {"Tela cheia", "Full screen"},
            {"usa a opção 16:9 do próprio jogo", "uses the game's own 16:9 option"},
            {"RENDERIZAÇÃO", "RENDERING"},
            {"Renderizador", "Renderer"},
            {"Metal no Mac, Vulkan no Windows", "Metal on Mac, Vulkan on Windows"},
            {"Nativo (Vulkan)", "Native (Vulkan)"},
            {"Nativo (Metal)", "Native (Metal)"},
            {"módulo não encontrado", "module not found"},
            {"Resolução interna", "Internal resolution"},
            {"múltiplo da resolução do PS2", "multiple of the PS2 resolution"},
            {"Gama", "Gamma"},
            {"acima de 1 clareia as sombras", "above 1 brightens the shadows"},
            {"EFEITOS DE IMAGEM", "IMAGE EFFECTS"},
            {"Suavizar bordas", "Anti-aliasing"},
            {"SMAA: bordas limpas sem borrar texturas · FXAA: mais leve", "SMAA: clean edges, sharp textures · FXAA: lighter"},
            {"Desligado", "Off"},
            {"Nitidez", "Sharpening"},
            {"realça detalhes e texturas sem criar halos", "brings out detail and textures without halos"},
            {"Intensidade da nitidez", "Sharpening strength"},
            {"Oclusão de ambiente", "Ambient occlusion"},
            {"sombra nos cantos e onde objetos se encostam", "shadows in corners and where objects touch"},
            {"Intensidade da oclusão", "Occlusion strength"},
            {"Sombras suaves", "Soft shadows"},
            {"tira o serrilhado da sombra da lanterna", "smooths the jagged flashlight shadow"},
            {"Suavidade", "Softness"},
            {"TAXA DE QUADROS", "FRAME RATE"},
            {"Quadros por segundo", "Frames per second"},
            {"30 = original · 60 = mais fluido", "30 = original · 60 = smoother"},

            // controls page
            {"Teclado e mouse", "Keyboard and mouse"},
            {"Controle", "Controller"},
            {"CONTROLE", "CONTROLLER"},
            {"Nenhum controle detectado. Conecte um por USB ou Bluetooth.", "No controller detected. Connect one by USB or Bluetooth."},
            {"MAPEAMENTO", "MAPPING"},
            {"O layout do controle segue o PS2 e ainda não é editável. Botões equivalentes no padrão Xbox:",
             "The controller layout follows the PS2 and cannot be edited yet. Equivalent Xbox buttons:"},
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
            {"o mouse controla a câmera", "the mouse moves the camera"},
            {"Dica: botão direito em uma tecla remove o atalho.", "Tip: right-click a key to remove the binding."},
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
            {"VERSÃO", "VERSION"},
            {"Jogo", "Game"},
            {"CRÉDITOS", "CREDITS"},
            {"Ícones de controle", "Controller icons"},
            {"Interface", "Interface"},
            {"Janela e entrada", "Window and input"},
            {"Recompilador", "Recompiler"},
            {"JOGO", "GAME"},
            {"Idioma do jogo", "Game language"},
            {"português usa a tradução com acentos", "Portuguese uses the project's translation"},
            {"Mostrar FPS no terminal", "Show FPS in the terminal"},
            {"senão só registra travadas", "otherwise only stutters are logged"},
            {"Modo depuração", "Debug mode"},
            {"painel de depuração do runtime", "runtime debug panel"},
            {"VARIÁVEIS DE AMBIENTE", "ENVIRONMENT VARIABLES"},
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
