# Silent Hill: Origins — versão nativa para PC

Jogue **Silent Hill: Origins** (PS2) direto no seu computador, como um jogo de PC de verdade, com
melhorias gráficas opcionais e tradução para português.

**O jogo já está jogável no Mac e no Windows.** Não é um emulador: o código do PS2 foi convertido em
um programa nativo, por isso roda leve e com imagem nítida.

## ⬇️ Baixar

| Sistema | Situação | Download |
|---|---|---|
| **Windows** 10/11 64 bits | ✅ Jogável (versão 2.1.1) | 👉 **[Baixar para Windows](https://github.com/SirBraga/silent-hill-origins-recomp/releases/tag/v2.1.1-windows)** |
| **macOS** (Apple Silicon, M1 ou mais novo, macOS 13+) | ✅ Jogável (versão 1.0) | 👉 **[Baixar para Mac](https://github.com/SirBraga/silent-hill-origins-recomp/releases/tag/v1.0)** |

Todas as versões ficam em [Releases](https://github.com/SirBraga/silent-hill-origins-recomp/releases).

> **Você precisa da sua própria cópia do jogo.** Use a ISO do *Silent Hill: Origins* de PS2 americano
> (NTSC-U, SLUS-21731). Este projeto não inclui nem distribui nenhum arquivo do jogo.

![Página inicial do launcher](docs/img/launcher-jogar.png)

## 🚀 Novidades da 2.1 (Windows)

- **2.1.1:** corrige um erro na troca de imagens com a janela que alguns drivers, como os da AMD, podem não tolerar. O log
  também passa a dizer quando o driver da placa de vídeo reinicia.
- **Mais de 60 quadros por segundo:** opção de 120 ou da taxa do monitor, sem acelerar o jogo.
- **Quadros mais estáveis:** as salas que mais pesavam na placa ficaram mais leves. Quando a placa não dá conta da cena,
  a resolução interna baixa um degrau (nunca abaixo de 2×) e volta quando sobra folga. A opção se chama **Priorizar os
  quadros por segundo**, vem ligada e pode ser desligada no launcher ou no menu ESC.
- **Placas AMD:** novo modo de desenho para os casos em que texturas e letras não apareciam (relatado numa RX 580). Ainda
  não foi confirmado numa placa AMD: se você tem uma, conte numa
  [issue](https://github.com/SirBraga/silent-hill-origins-recomp/issues) se funcionou.
- **Oclusão de ambiente:** não some mais nas transições entre salas.
- **Halo das luzes** e **Reduzir granulado:** duas opções novas de imagem.
- **Salvar:** corrigidas as falhas de som e as paradas causadas por disco ocupado.
- **Corrigida** uma queda rara ao abrir o jogo.

## Novidades da 2.0 (Windows)

- **Muito mais leve:** a parte mais pesada do jogo no processador, a que monta as cenas 3D, agora é código
  nativo escrito à mão. Nas cenas medidas (uma sala e a estrada), ela gasta cerca de um terço do que gastava.
- **Launcher redesenhado:** a página inicial tem só o que você precisa para jogar, e as opções ficaram mais
  claras.
- **Som:** corrigidos o som ambiente mudo depois de carregar um save e o som acelerado ao salvar.
- **ISO traduzida por fãs:** corrigido o bloco branco no menu.

A versão para Mac ainda é a 1.0 e não tem essas mudanças, nem as sombras suaves, os cheats, o launcher em inglês
e a resolução de 5× e 6×.

## ✨ O que o jogo oferece

- **Imagem em alta resolução:** de 1× a 6× a resolução original (6× para telas 4K), em qualquer
  tamanho de janela ou em tela cheia.
- **Widescreen 16:9** de verdade, sem esticar a imagem.
- **60 quadros por segundo** (ou 30, como no original), com opção de 120 ou da taxa do monitor. São quadros de verdade:
  o jogo não acelera. Os vídeos continuam a 30, como foram gravados.
- **Em português do Brasil:** todos os textos traduzidos, com acentos. Também dá para jogar em inglês
  e nos outros idiomas do disco.
- **Melhorias gráficas opcionais**, cada uma com liga/desliga e intensidade ajustável:
  - **Nitidez:** realça detalhes e texturas;
  - **Oclusão de ambiente:** sombras nos cantos e onde os objetos se encostam;
  - **Antisserrilhado** (FXAA ou SMAA): bordas lisas;
  - **Sombras suaves:** tira os degraus da sombra da lanterna;
  - **Halo das luzes:** brilho em volta do fogo, da lanterna e dos faróis;
  - **Reduzir granulado:** menos chuvisco na imagem, com cores e texturas mais limpas.
- **Controle ou teclado e mouse**, com todos os botões configuráveis.
- **Launcher fácil:** escolha a ISO uma vez e jogue. Configurações de vídeo, idioma e controles ficam
  todas num só lugar.
- **Menu dentro do jogo** (tecla ESC) para mudar opções sem sair.
- **Cheats** no menu ESC, todos desligados por padrão: invencível, morte com um golpe, fôlego e munição infinitos,
  armas que não quebram, velocidade dupla, encher a vida e revelar os mapas.
- **Mods e pacotes de texturas.**

Nitidez, oclusão de ambiente, sombras suaves, halo e redução do granulado vêm **desligados**. De fábrica, o jogo abre em 4×, 16:9, 60
quadros, com FXAA e as sombras um pouco mais claras; tudo isso muda na página **Vídeo**.

![Página Vídeo do launcher](docs/img/launcher-video.png)

## 🎮 Como jogar (Windows)

1. Baixe o `.zip` da [versão para Windows](https://github.com/SirBraga/silent-hill-origins-recomp/releases/tag/v2.1.1-windows)
   e extraia a pasta onde quiser. Ela precisa de uns **3 GB livres**.
2. Abra **Silent Hill Origins.exe**. O programa não é assinado: se aparecer *"O Windows protegeu o
   computador"*, clique em **Mais informações** e depois em **Executar assim mesmo**.
3. Na página **Jogar**, clique em **Escolher ISO…** (ou arraste o arquivo para a janela). O launcher copia os
   arquivos do disco para dentro da pasta, o que leva uns minutos e só acontece na primeira vez. Depois
   disso a ISO não é mais necessária.
4. Aperte **Jogar**.

**Já tem uma versão anterior?** Extraia a nova em outra pasta e copie para ela a pasta `orig/mc0` da antiga:
é onde ficam os seus saves.

Precisa de uma placa de vídeo com **Vulkan** (NVIDIA, AMD ou Intel, com o driver atualizado) e de um
processador com SSE4.2. Testado numa GeForce GTX 1660 Ti em 4×.

## 🎮 Como jogar (Mac)

1. Baixe o `.zip` da [versão para Mac](https://github.com/SirBraga/silent-hill-origins-recomp/releases/tag/v1.0)
   e extraia a pasta onde quiser. Ela precisa de uns **3 GB livres**.
2. Como o app não é assinado pela Apple, o Mac vai bloquear a primeira abertura. Para liberar, abra o
   **Terminal**, digite o comando abaixo com um espaço no fim, arraste a pasta do jogo para a janela e
   aperte Enter:
   ```
   xattr -dr com.apple.quarantine
   ```
3. Abra **Silent Hill Origins.app**.
4. Na página **Jogar**, escolha a sua ISO e aperte **JOGAR**. Na primeira vez o launcher copia os
   arquivos do disco para dentro da pasta, o que leva uns minutos. Depois disso a ISO não é mais
   necessária.

O seu save fica na própria pasta do jogo, em `orig/mc0` (nos dois sistemas).

## ❓ Problemas

- **O jogo não abre ou fecha sozinho:** o launcher mostra o log da última vez que o jogo rodou, na
  página Avançado (Jogar, no Mac). O arquivo fica em `ps2recomp/logs/runner.log`.
- **"ISO não parece ser Silent Hill Origins":** o projeto só funciona com a versão americana
  (SLUS-21731).
- **Windows, tela preta ou erro ao abrir:** atualize o driver da placa de vídeo (o jogo usa Vulkan).
- Encontrou um bug? Abra uma [issue](https://github.com/SirBraga/silent-hill-origins-recomp/issues)
  e mande o `runner.log`.

---

<details>
<summary>Para desenvolvedores</summary>

Este é um projeto de recompilação estática: o código do EE, do VU0/VU1 e do IOP vira C++ nativo, e o
hardware que não é código (GS, SPU2, DMA, VIF, timers) foi reescrito em C++. O vídeo é desenhado por um
renderizador próprio, em Metal no Mac e em Vulkan no Windows.

- Branches: `macos` (versão do Mac) e `windows` (versão do Windows).
- Visão geral, mapa do código e pendências: [CLAUDE.md](CLAUDE.md)
- Compilar no Windows: [docs/WINDOWS.md](docs/WINDOWS.md). Configure o runtime com
  `-DPS2X_ENABLE_AGRESSIVE_LOGS=OFF -DPS2X_ENABLE_IOP_RPC_TRACE=OFF`: com os logs ligados (o padrão do
  CMake) o jogo fica num carregamento sem fim.
- Anotações técnicas: [docs/claude-memory/](docs/claude-memory/)
- Montar os pacotes: `ps2recomp/package_macos.sh <versão>` (no Mac, branch `macos`) e
  `ps2recomp/package_windows.sh <versão>` (no Windows pelo Git Bash, branch `windows`). Nenhum dos dois leva
  arquivos do jogo.
- O renderizador também é publicado à parte em [ps2-native-gs](https://github.com/SirBraga/ps2-native-gs).

</details>

*Silent Hill é marca registrada da Konami. Este é um projeto de fãs, sem fins lucrativos e sem ligação
com a Konami.*
