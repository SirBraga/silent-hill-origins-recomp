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

## Estado (2026-10-15)

- O jogo roda no Mac (Metal) e no Windows (Vulkan), com menu ESC, launcher e tradução pt-BR.
- **IOP:** recompilado. No Mac, 99,99% nativo (`PS2X_IOP_RECOMP_STATS=1`) e 0 diferenças no modo de verificação
  (`PS2X_IOP_RECOMP_VERIFY=16`).
- **VU:** recompilado. Todos os programas do executável são recompilados (`ps2recomp/rebuild_vu.sh`).
- **Cheats** (menu ESC > Cheats): `ps2recomp/overrides/sho_cheats.cpp` registra a página em `ps2_cheats.h`; o menu só
  desenha o que foi registrado. Desligados por padrão e não são salvos. A tabela de cheats dos desenvolvedores
  (0x338758) ficou no jogo, mas só é enviada ao entrar numa área; por isso os cheats são aplicados a cada quadro.
  Teste: `ps2recomp/diagnostics/sho_cheats_test.cpp` (comando no topo do arquivo); com o jogo aberto,
  `SHO_CHEATS=<nomes>` e `SHO_CHEATS_TRACE=1`. Falta confirmar em combate: morte com um golpe, munição e desgaste.
- **Efeitos opcionais:** nitidez (CAS), oclusão de ambiente (a partir do Z) e SMAA. Todos são calculados sobre uma
  cópia da cena 3D tirada antes do 2D do jogo.

## Pendências, em ordem

1. **Windows, menu ESC preto:** confirmar com o jogo aberto. Correção provável já no código: a janela só troca o
   buffer do OpenGL com o menu ESC aberto; com ele fechado, ficava coberta pela janela-filha do Vulkan.
2. **Vídeo do menu, texto embaralhado:** conferir a imagem depois de uns minutos parado no menu. O travamento não
   ocorreu mais (ver Resolvidas).
   A issue #5 mostra algo parecido no Windows: a caixa "sem jogo salvo" aparece, mas o texto dela não. Não reproduzido
   na GTX 1660 Ti (o texto sai certo).
   Com a ISO traduzida por fãs, a nossa tradução por cima deixa um bloco branco no rodapé do menu (o layout deles usa uma
   textura que o nosso arquivo substitui); sem a sobreposição (`PS2X_CD_OVERLAY` vazio) o rodapé sai certo.
3. **AO some nas transições de sala:** correção provável no código (quadro parado mantém os efeitos); falta um dump
   de uma transição para confirmar.
4. **VU: entradas no meio de blocos.** O gerador `ps2recomp/diagnostics/vu1_recompile.cpp` já tem a mudança, que
   ainda **não foi validada**; o código em `src/lib/vu/black_vu1_recompiled*` é a versão anterior, que é válida. O
   traço de gameplay mostra 0,9% dos ciclos de VU no interpretador, por desvios que caem no meio de blocos diretos.
   Para aplicar, rodar `ps2recomp/rebuild_vu.sh` e exigir `mismatches=0` no `ps2x_vu1_trace_replay`.
5. **Meta: 120 fps reais** (mais quadros de verdade, sem acelerar o jogo).

Resolvidas:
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

- `[cpu]` no log: CPU por thread. `PS2X_IOP_RECOMP_STATS=1`: quanto do IOP ainda é interpretado.
  `PS2X_VU_RECOMP_STATS=1`: o mesmo para o VU (e `PS2X_VU_RECOMP_CAPTURE=<pasta>` salva programas não capturados).
- `gs-replay <dump> --module <módulo> --out <pasta>` / `--diff A B`: renderizador isolado.
  `PS2X_GS_NATIVE_SCANOUT_PRESENT=1` (imagem com efeitos), `..._SCANOUT_SCENE=1`, `..._SCANOUT_AO=1`.
- Custo de GPU: `PS2X_GS_NATIVE_STATS=1` ("GPU mean"; com o jogo aberto há um piso de ~2 ms),
  `PS2X_GS_NATIVE_PASS_TIMES=1` (tempo por alvo e por etapa, serializado: ~1 ms de viés por etapa),
  `PS2X_GS_NATIVE_FILL_STATS=1` (área desenhada por tipo de shader), `PS2X_GS_NATIVE_PASS_LOG=1` (cada passe e quem o encerrou).
- Shaders de pós-processamento: sempre ler textura no nível 0 (`sampleL0`/`textureL0`); derivadas implícitas em
  fluxo divergente deixavam o resultado não determinístico.
