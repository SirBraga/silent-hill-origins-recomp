# Silent Hill Origins — recompilação estática para PC

Recompilação estática do *Silent Hill: Origins* de PS2 (NTSC, `SLUS_217.31`) para macOS (Apple Silicon) e Windows
x64. O código do console vira C++ nativo; o hardware que não é código (GS, SPU2, DMA, VIF, timers) é implementado em
C++ nativo.

## Regras do projeto

- **Responder sempre em português (pt-BR).**
- **Recompilar, nunca emular.** EE, VU0/VU1 e IOP rodam código recompilado. Interpretadores existem só como
  referência para validar e como rede de segurança, e cada caso que cai neles é um defeito a corrigir.
- **Efeitos gráficos modernos são opcionais:** cada um tem liga/desliga e vem desligado por padrão, preservando o
  visual original.
- **Nunca publicar** ELF, ISO, dumps, memory card nem pacotes com eles. O repositório público é só o renderizador:
  https://github.com/SirBraga/ps2-native-gs.
- Pedir permissão antes de baixar qualquer coisa (dizer nome, origem e tamanho) e antes de fechar ou reabrir o jogo
  do usuário.
- Depois de terminar uma mudança, abrir o jogo para o usuário testar.

## Mapa

| Caminho | O quê |
|---|---|
| `tools/PS2Recomp/ps2xRuntime` | runtime: EE, VU, GS frontend, SPU2, pad, janela (raylib), menu ESC (`src/lib/ps2_debug_panel.cpp`) |
| `tools/PS2Recomp/ps2xIOP` | IOP; código recompilado em `src/emulator/black_iop_recompiled.inc` (gerado) |
| `ps2recomp/gpu/native` | renderizador nativo (Metal/Vulkan, `gpu.h`), shaders MSL e GLSL, efeitos (nitidez, AO, SMAA) |
| `ps2recomp/diagnostics` | geradores (`iop_recompile.py`, `vu1_recompile.cpp`), `gs_replay.cpp` |
| `launcher/` | launcher (ImGui) — o "Silent Hill Origins.exe"; textos em português no código, inglês em `src/i18n.cpp` (texto novo: pôr nos dois e rodar `i18n_test`) |
| `recomp/disc` | disco extraído pelo launcher (`.layout` + arquivos) |
| `recomp/diagnostics` | dumps de GS, traços de VU, imagens capturadas (dados do jogo: locais) |
| `docs/WINDOWS.md` | como compilar e testar no Windows |
| `docs/claude-memory/` | anotações acumuladas das sessões no Mac (contexto, armadilhas, como medir) |

## Estado (2026-12-26)

- O jogo roda no Mac (Metal) e no Windows (Vulkan), com menu ESC, launcher e tradução pt-BR.
- **IOP:** recompilado. No Mac, 99,99% nativo (`PS2X_IOP_RECOMP_STATS=1`) e 0 diferenças no modo de verificação
  (`PS2X_IOP_RECOMP_VERIFY=16`).
- **VU1:** alto nível, em C++ nativo escrito à mão, **ligado por padrão** (`src/lib/vu/ps2_vu1_native.h`, uma `Malha*` por
  família de programas; `ps2_vu1_hle.cpp` reconhece o programa e confere). O que a versão nativa não cobre volta para o código
  recompilado (`ps2recomp/rebuild_vu.sh`), com o mesmo resultado, só mais lento. Medido em 11 salas e na estrada: ficam fora a
  C1 com 1023.x=8 (~0,4% da VU no saguão) e a L com pc 0 (0,01%). A família V (`black_vu1_hle_veil.inc`, gerada por
  `vu1_hle_draw_gen.py` a partir do programa extraído) cobre as malhas pretas com névoa do mezanino e do corredor leste do sanatório. `PS2X_VU_NATIVE=0` ou `PS2X_VU_HLE=0` desligam;
  `PS2X_VU_HLE_VERIFY=1` (sombra) ou `=2` (lado a lado, com lixo no que não é mantido) comparam e exigem `mismatches=0`;
  `PS2X_VU_HLE_STATS=1` mostra os lotes aceitos e recusados por família e, em `no family`, os programas que nenhuma reconhece. A comparação deixa o jogo lento.
- **VU0:** recompilada, sem passar pelo interpretador.
- **GS, malhas inteiras:** o renderizador lê a tira de uma vez (`strip_vertices.h`). `PS2X_GS_NATIVE_MESH=0` desliga e
  `PS2X_GS_NATIVE_MESH_VERIFY=1` compara. O caminho do Metal ainda não foi compilado com isso.
- **GS, texturas reenviadas a cada quadro** (piscina, palco): a transferência é copiada por bloco (`upload_blocks.h`,
  `PS2X_GS_NATIVE_UPLOAD_BLOCKS=0` desliga; teste: `upload_blocks_test.cpp`), a placa amplia as páginas
  (`PS2X_GS_NATIVE_REFRESH_CPU=1` volta à CPU) e a apresentação entra na fila do GS sem parar o jogo (`PS2X_GS_PRESENT_WAIT=1` volta).
- **GS, camadas de tela cheia** (2026-12-27): o jogo pinta a tela ~23 vezes por quadro nas salas com lanterna; com o shader vazio ainda sobram 3/4 do
  tempo da placa, então o ganho vem de pintar menos vezes, não de baratear o pixel. (1) `known_depth.h`: a malha da sala é redesenhada a cada
  passada de luz; se a profundidade dela já está lá, não é regravada, e o teste de alfa que só decidia isso não vira dois desenhos
  (`PS2X_GS_NATIVE_KNOWN_DEPTH=0` desliga; teste: `known_depth_test.cpp`). (2) `ScreenStep`: preenchimentos, releituras do próprio quadro e trocas de
  canal seguidas saem num desenho só, com a mesma conta (`PS2X_GS_NATIVE_SCREEN_STEPS=0` desliga). (3) limpar cor e Z é `vkCmdClearAttachments`.
  Imagem idêntica nas 5 gravações. Sala de exame, 4× com todos os efeitos, 1080p: 7,4 para 6,3 ms no replay.
- **GS, resolução interna automática** (2026-12-27; launcher e menu ESC: "Priorizar os quadros por segundo", ligada por padrão): na GTX 1660 Ti, 4× com
  todos os efeitos cabe raspando em 165 Hz e, com a placa cheia, o Windows a empresta aos outros programas por 20 a 40 ms de cada vez (106 a 140
  quadros). `auto_scale.h` baixa um degrau (mínimo 2×) quando a placa enche ou quadros se perdem, desfaz se não ajudou e só sobe com muita
  folga. Troca com o jogo aberto, sem perder a imagem (`resize`, ~4 ms na primeira vez); a lista do menu ESC também vale na hora.
  `PS2X_GS_NATIVE_AUTO_SCALE=1` liga, `..._AUTO_SCALE_LOG=1` mostra a carga, `PS2X_GS_NATIVE_SCALE_STEPS=<flip>:<escala>,...` força trocas no replay.
  Teste: `auto_scale_test.cpp`. Medir com outro jogo 3D em primeiro plano não vale: o Windows
  segura a imagem do teste (70 a 110 quadros em qualquer resolução); com um programa comum na frente, 165 no exame. `PS2X_GS_VULKAN_PRESENT=mailbox`
  escapa disso, mas derruba o Stage para 97; prioridade na placa (D3DKMT) não mudou nada.
- **GS em placas AMD, "caminho simples"** (2026-12-27): sem input attachment, rasterization order nem dual-source, que falham em drivers AMD no Windows
  (relato: RX 580, texturas e letras que não aparecem). Ligado sozinho só em AMD no Windows; `PS2X_GS_VULKAN_PLAIN=1/0` força. Imagem idêntica na
  NVIDIA. **Falta confirmar numa AMD de verdade.** `PS2X_GS_VULKAN_POISON=1` enche a memória nova de lixo, para achar leitura do que não foi escrito.
- **AMD, queda ao entrar no hospital** (relato de 2026-12-27, versão não informada): **não reproduzida** na NVIDIA, no SwiftShader nem no lavapipe. O validador do
  Vulkan achou dois erros, sem prova de que sejam a causa: na 2.0, com a oclusão ligada, desenho em imagem sem `COLOR_ATTACHMENT` (a 2.1 não tem); na 2.0 e
  na 2.1, semáforo da janela reusado antes de a placa terminar (`AcquireSemaphores`, corrigido na 2.1.1). Shader recusado agora pula o desenho, e
  `[native-gs] vulkan: ... failed (-4)` no log é o driver reiniciado. Falta o `runner.log` de quem tem AMD.
- **Validador do Vulkan e drivers por software:** já estão no Android SDK (`emulator/lib64/vulkan`). Variáveis: `VK_LOADER_LAYERS_DISABLE=~implicit~` (sem ela o SwiftShader
  falha), `VK_DRIVER_FILES=<...>\lvp_icd.json` (lavapipe: roda o jogo a 60 em 1×), `VK_LAYER_PATH`, `VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation` e
  `VK_LAYER_SETTINGS_PATH` (pasta com `vk_layer_settings.txt`). Rodar com `PS2X_GS_VULKAN_PLAIN=1` e `=0` depois de mexer em `gpu_vulkan.cpp`: tem de dar zero erros.
- **EE, cadeias de DMA:** a cadeia da VIF1 é percorrida enquanto é montada (`ps2_vif1_scan.h`, `PS2X_VIF1_SCAN_VERIFY=1`) e
  os buffers são reaproveitados (`PS2X_DMA_CHAIN_VERIFY=1`).
- **EE, velocidade** (2026-12-26): o código gerado cobra o tempo que cada instrução levava no PS2, e o jogo dormia até alcançá-lo: 85 a
  100 ms sem quadro novo em cada porta, para ~10 ms de trabalho. `PS2X_EE_SPEED` (1 a 16, padrão 4; 1 = console) deixa o código do jogo
  mais rápido sem mexer em vblank, timers, IOP e som; nas portas sobra um quadro atrasado (33 ms). Com o cartão de memória em uso volta
  a 1× (`ps2xEeConsoleSpeedFor`, chamada em `RPC.cpp`): o menu de salvar consulta o cartão sem parar e o som corria 1,6× rápido demais.
  Medir: `PS2X_EE_HITCH_LOG=45`; "pace" é o tempo dormido de propósito.
- **Mais de 60 quadros** (2026-12-26, launcher: 30/60/120/Monitor, padrão 60): `PS2X_VBLANK_HZ=<61..240>` com `SHO_VSYNC_INTERVAL=1`.
  O piso de 1/60 s que o jogo dá à duração do quadro (0x1D6EA0) vira a duração do vblank (`PATCHES` em `ee_postprocess.py`).
  Vídeos e cartão de memória pedem de volta os 60 vblanks (`ps2xConsoleBlanksFor`); quem conta vblanks como relógio usa
  `ps2xFieldsQ32`. Acima de 60, um vblank atrasado vale o tempo que passou: o PC fraco perde quadros, não velocidade.
  Se a placa não acompanha, o vblank espera (`ps2xPictureBehindNs`, 20 ms, `PS2X_PICTURE_BEHIND_MS`): sem isso a fila enchia e o jogo parava até 0,7 s.
  Um vblank atrasado até dois períodos não perde quadro: o seguinte vem mais cedo (`PS2X_VBLANK_SLACK`, em oitavos de período, padrão 16; 4 = antes).
  Antes, 3 ms de atraso já custavam um quadro (157 a 162 com a placa folgada). `[vblank]` com `PS2X_EE_HITCH_LOG` mostra esperas e perdas.
- **Cheats** (menu ESC > Cheats): `ps2recomp/overrides/sho_cheats.cpp` registra a página em `ps2_cheats.h`; o menu só
  desenha o que foi registrado. Desligados por padrão e não são salvos. A tabela de cheats dos desenvolvedores
  (0x338758) ficou no jogo, mas só é enviada ao entrar numa área; por isso os cheats são aplicados a cada quadro.
  Teste: `ps2recomp/diagnostics/sho_cheats_test.cpp` (comando no topo do arquivo); com o jogo aberto,
  `SHO_CHEATS=<nomes>` e `SHO_CHEATS_TRACE=1`. Falta confirmar em combate: morte com um golpe, munição e desgaste.
- **Efeitos opcionais:** nitidez (CAS), oclusão de ambiente (a partir do Z), SMAA e halo das luzes (`PS2X_GS_NATIVE_BLOOM`, 0..1).
  Todos são calculados sobre uma cópia da cena 3D tirada antes do 2D do jogo. À parte: `PS2X_GS_NATIVE_GRAIN` (0..1, 1 = original)
  reduz o granulado que o próprio jogo desenha.

## Pendências, em ordem

1. **Windows, menu ESC preto:** confirmar com o jogo aberto. Correção provável já no código: a janela só troca o
   buffer do OpenGL com o menu ESC aberto; com ele fechado, ficava coberta pela janela-filha do Vulkan.
2. **Vídeo do menu, texto embaralhado:** conferir a imagem depois de uns minutos parado no menu. O travamento não
   ocorreu mais (ver Resolvidas).
   A issue #5 mostra algo parecido no Windows: a caixa "sem jogo salvo" aparece, mas o texto dela não. Não reproduzido
   na GTX 1660 Ti (o texto sai certo).
3. **EE, escalonador:** cerca de 12% da thread do jogo. O resto do perfil é plano (as 10 funções mais pesadas do jogo somam 12
   a 13%).
4. **Meta: 120 fps reais** (mais quadros de verdade, sem acelerar o jogo).

Resolvidas:
- **Lag em salas específicas** (2026-12-26): duas causas, ambas no renderizador. (1) Os efeitos opcionais custavam ~4 ms por quadro em 4×, quase
  o mesmo que o jogo (~4,8 ms: ele pinta a tela ~23 vezes na sala de exame, sem comando defeituoso). Agora ~2,4 ms: a oclusão lê o Z do jogo
  antes do primeiro desenho que o altera (`settleSceneDepth`) em vez de copiá-lo, o SMAA só procura onde há borda (`smaaMask`), o halo é
  espalhado pequeno e `fullBarrier` nomeia os estágios. (2) Ao entrar numa sala, enquanto os shaders compilavam, desenhava o genérico que lê o
  destino, e `OverlapRun` testava ~11 mil triângulos na CPU (15 ms). Agora o substituto usa a mesma mistura fixa (`standInPipeline`). Na troca
  de andar do elevador o buraco foi de 49-66 para 34-42 ms; sobra um quadro atrasado, do ritmo do jogo.
  Em aberto: em 2 de 18 corridas do roteiro `salvar` a 120, o toque no ponto de salvar não abriu a tela; voltou 1 vez em ~35 a 165 (2026-12-27), causa não achada.
- **Queda rara ao abrir** (2026-12-27, ~1 em 100): a thread do jogo consultava a tabela de servidores RPC do IOP (`canBindIopRpc`) sem a trava,
  enquanto a thread do IOP registrava os módulos. Toda chamada ao IOP a partir de `PS2Runtime` precisa de um `IopEntry`
  (`IopEntry(nullptr)` só trava, sem adiantar o IOP). Achada pelo `[crash]`; nomes das funções: `toolchains/scripts/simb.py`.
- **Som falhando e jogo parado ao salvar** (2026-12-27): cada página gravada no memory card abria, escrevia e fechava o arquivo na thread
  do jogo; com o disco ocupado eram até décimos de segundo de jogo e som parados. Agora outra thread grava, na mesma ordem
  (`card_writes.h`; teste: `iop_card_writes_tests.cpp`), e `finishCardWrites` espera tudo ir para o arquivo antes de o jogo sair.
- **AO sumia nas transições de sala** (2026-12-26): ao sair de uma sala, o jogo copia o último quadro para a área do Z (bloco 7168) e o
  redesenha em 2D, cada vez mais escuro, por ~50 quadros; sem 3D novo, os efeitos caíam no 6º. Agora a cena 3D e a oclusão acompanham
  a cópia (`keepSceneOfCopy`) e o redesenho (`noteHeldPicture`). Gravar uma porta: `toolchains/scripts/gfx_porta.py`.
- **Bloco branco no menu com a ISO traduzida por fãs:** o menu dela tem 8 texturas próprias, e a nossa tradução trocava por 4.
  Corrigido em `launcher/src/cd_overlay.cpp`.
- **Textura piscando na lateral:** não apareceu mais no teste de 2026-12-26. A causa nunca foi identificada; se voltar, anotar
  a cena e o lado.
- **Windows, 4× na GTX 1660 Ti** (`66a3928`): o renderizador lia memória write-combined. A thread do GS caiu de ~95%
  para ~30% de um núcleo.
- **Windows, IOP a 96–98% de um núcleo** (`a47b6b1`): esperas com prazo viravam espera ocupada; agora ~9%. Usar
  `ps2x_wait::waitFor/waitUntil` em esperas novas.
- **Windows, "Não respondendo" em 1×:** não ocorreu em 55 s de vídeos e menu em 1× na GTX 1660 Ti (2026-12-24), nem
  numa sessão em 4× com cena 3D; nenhum aviso `[window]`. Se voltar, o vigia imprime
  `[window] ... has been in '<etapa>'`.
- **Vídeo do menu travando ao repetir** (`CD.cpp`, `sceCdStSeek/SeekF`): testado no Windows em 2026-12-24, duas
  repetições do `MENUW.PSS` em duas instâncias, sempre a 30 quadros/s. `PS2X_MPEG_TRACE=1` mostra cada repetição.
- **ISO modificada (ex.: tradução de fãs):** os arquivos do `SH.ARC` mudam de lugar e a sobreposição de idioma caía
  por cima dos vizinhos. O launcher acha cada arquivo pelo hash e grava uma cópia ajustada em `recomp/disc`
  (`launcher/src/cd_overlay.cpp`; teste: `ninja -C launcher/build cd_overlay_test`).
- **Trocar de ISO:** o launcher só copiava o ELF para `orig/` na primeira vez; com outra ISO, o ELF antigo lia o disco novo
  nos lugares errados (`[guest-fault]` ao começar o jogo). Agora compara e atualiza (`launcher/src/disc_elf.cpp`; teste:
  `disc_elf_test`). A ISO dublada (Nemesis Fandubs) tem o mesmo código do ELF recompilado; só os dados mudam.
- **Resolução interna até 6×** (issue #8, telas 4K): `kMaxInternalScale` em `launcher/src/launcher.h` e a lista do menu
  ESC. O renderizador aceita até 8×. Na GTX 1660 Ti, cena da estrada: 4× = 3,7 ms de GPU (6,4 com todos os efeitos),
  6× = 7,8 ms (13,5).
- **Sombra da lanterna serrilhada:** opção "Sombras suaves" no launcher e no menu ESC
  (`PS2X_GS_NATIVE_SOFT_SHADOWS`), desligada por padrão.

## Diagnóstico rápido

- Se o jogo cair, o log termina com `[crash]`: exceção, módulo+deslocamento, registradores e pilha (`ps2_crash_report.cpp`, só Windows).
- Parada sem ninguém trabalhando: `PS2X_EE_HITCH_LOG=45` diz quanto cada thread rodou ("ran") em cada buraco, `PS2X_EE_STALL_LOG=80` mostra
  a pilha de todas quando nenhum vblank sai por 80 ms (módulo+deslocamento), e `PS2X_GS_NATIVE_SLOW_LOG=15` os comandos lentos da placa.
  Cuidado: o próprio log e a captura do som para teste param a thread que escreve quando o disco está cheio de trabalho.
- `[cpu]` no log: CPU por thread. `PS2X_IOP_RECOMP_STATS=1`: quanto do IOP ainda é interpretado.
  `PS2X_VU_RECOMP_STATS=1`: o mesmo para o VU (e `PS2X_VU_RECOMP_CAPTURE=<pasta>` salva programas não capturados).
- Em caminho quente, ler `getenv` uma vez só (`static const`): no Windows cada chamada custa de 20 a 55 mil ciclos.
- Para comparar imagens entre dois replays, usar `PS2X_GS_SYNC_PIPELINES=1`: sem ela, enquanto um shader compila em segundo
  plano, o desenho sai por outro que arredonda diferente (até 9 níveis de 255). Engasga; não usar no jogo.
- `gs-replay <dump> --module <módulo> --out <pasta>` / `--diff A B`: renderizador isolado.
  `PS2X_GS_NATIVE_SCANOUT_PRESENT=1` (imagem com efeitos), `..._SCANOUT_SCENE=1`, `..._SCANOUT_AO=1`.
- Custo de GPU: `PS2X_GS_NATIVE_STATS=1` ("GPU mean"; com o jogo aberto há um piso de ~2 ms),
  `PS2X_GS_NATIVE_PASS_TIMES=1` (tempo por alvo e por etapa, serializado: ~1 ms de viés por etapa),
  `PS2X_GS_NATIVE_FILL_STATS=1` (área desenhada por tipo de shader), `PS2X_GS_NATIVE_PASS_LOG=1` (cada passe e quem o encerrou).
- Shaders de pós-processamento: sempre ler textura no nível 0 (`sampleL0`/`textureL0`); derivadas implícitas em
  fluxo divergente deixavam o resultado não determinístico.
