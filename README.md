# <h1 align="center">🚀 Armagedom</h1>

⚔️ Prepare sua estratégia, escolha seus alvos e enfrente um planeta adversário nesta simulação de guerra!

Jogo de estratégia desenvolvido em C como projeto final da disciplina **Laboratório de Programação I**, ministrada pelo professor João Araujo, na Universidade do Estado do Rio de Janeiro (UERJ).

O projeto tem como objetivo implementar uma simulação de batalha entre dois planetas, utilizando matrizes para representar os territórios, estruturas de dados para auxiliar na estratégia de ataque e geração aleatória de mapas para posicionar as ilhas.

## 📖 Sobre o Projeto

Inspirado no episódio *A Taste of Armageddon* (*Um Gosto de Armagedon*), o projeto apresenta uma simulação de guerra entre os planetas Eminiar VII e Vendikar.

Cada planeta é representado por um tabuleiro de 26 linhas e 26 colunas, no qual são distribuídas ilhas de diferentes formatos e populações. O objetivo é realizar ataques ao território adversário, identificar os acertos e destruir completamente suas ilhas.

O programa disponibiliza modos de execução interativo e automático. No modo automático, uma estratégia de busca de alvos utiliza os resultados dos ataques para orientar as próximas jogadas.

## ✨ Funcionalidades

- 🌍 **Geração de planetas:** criar tabuleiros com ilhas de diferentes formatos e orientações.
- 🗺️ **Representação dos territórios:** exibir simultaneamente os tabuleiros dos dois planetas.
- 💥 **Sistema de ataques:** selecionar coordenadas para realizar disparos e identificar acertos ou erros.
- 📊 **Contabilização de baixas:** acompanhar a população restante nos dois planetas.
- 🏝️ **Identificação de ilhas destruídas:** reconhecer quando uma ilha perde todos os seus habitantes.
- 🧠 **Inteligência artificial:** selecionar automaticamente os alvos e explorar posições próximas após um acerto.
- 🎮 **Modo interativo:** permitir que o jogador escolha as coordenadas dos ataques.
- 🤖 **Modo automático:** executar partidas sem intervenção humana.

## 🛠️ Tecnologias utilizadas

- **C** — linguagem de programação.
- **GCC** — compilador utilizado no projeto.
- **Matrizes** — representação dos tabuleiros e dos territórios.
- **Structs** — organização dos dados das ilhas.
- **Alocação dinâmica de memória** — gerenciamento das estruturas utilizadas para armazenar as ilhas.
- **Listas encadeadas:** implementação de pilhas para armazenar posições de ataque.
- **Algoritmos aleatórios** — geração dos mapas e seleção de alvos.
- **Bibliotecas padrão de C** — manipulação de arquivos, entrada e saída, geração de números aleatórios e controle de execução.

## 🚀 Como executar

### 📋 Pré-requisitos

- GCC instalado no computador.
- Terminal compatível com comandos de sistema Unix.

Verifique a instalação pelo terminal:

```bash
gcc --version
```

### ⚙️ Compilação

Compile o código-fonte:

```bash
gcc armagedom.c -o armagedom
```

### ▶️ Execução

O programa disponibiliza dois modos de execução.

**Modo interativo**

Permite que o jogador informe as coordenadas dos ataques durante a partida:

```bash
./armagedom
```

**Modo automático**

Executa uma simulação entre dois planetas controlados pela inteligência artificial:

```bash
./armagedom -a
```

## ⌨️ Argumentos do console

O programa utiliza argumentos passados pelo terminal para selecionar o modo de execução.

| Argumento | Descrição |
|---|---|
| `-a` | Ativa o modo automático, no qual os ataques são realizados pela inteligência artificial. |
| Sem argumento | Inicia o modo interativo, permitindo informar manualmente as coordenadas dos ataques. |

### 🎮 Interação durante a partida

No modo interativo, o programa solicita as coordenadas do alvo pelo terminal.

| Entrada | Descrição |
|---|---|
| `A-Z` | Identifica a linha do tabuleiro. |
| `00-25` | Identifica a coluna do tabuleiro. |
| `B15` | Exemplo de coordenada de ataque: linha B, coluna 15. |

**Observações:**

- As linhas são identificadas pelas letras de `A` a `Z`.
- As colunas são numeradas de `0` a `25`.
- Não é possível atacar novamente uma posição que já foi atingida.
- Ao acertar uma ilha, o jogador continua realizando ataques até errar o alvo.

## 🗺️ Representação do tabuleiro

O tabuleiro possui 26 linhas e 26 colunas. Cada posição representa um quadrante do planeta, com ilhas distribuídas em diferentes formatos.

As ilhas são identificadas pelos seguintes caracteres:

| Identificador | Tipo de ilha | População |
|:---:|---|:---:|
| `.` | Ilha de um quadrante | 1 milhão |
| `i` | Ilha de dois quadrantes | 2 milhões |
| `I` | Ilha de quatro quadrantes | 4 milhões |
| `p` | Ilha de cinco quadrantes | 5 milhões |
| `q` | Ilha de quatro quadrantes em formato especial | 4 milhões |
| `t` | Ilha de três quadrantes em formato triangular | 3 milhões |

Durante a partida, os ataques são representados por:

| Símbolo | Significado |
|:---:|---|
| `~` | Posição não atingida ou mar. |
| `X` | Ataque que atingiu o mar. |
| `Y` | Ataque que atingiu uma ilha. |
| `Z` | Ilha completamente destruída. |

## 🧠 Inteligência artificial

O modo automático utiliza uma estratégia baseada nos resultados dos ataques anteriores.

- Seleciona posições aleatórias para realizar os primeiros ataques.
- Após acertar uma ilha, armazena posições próximas em uma pilha.
- Prioriza os alvos armazenados para tentar atingir outras partes da mesma ilha.
- Ajusta a seleção de posições conforme a população restante do planeta adversário.
- Reinicia a estratégia de busca quando uma ilha é completamente destruída.

## 🔗 Referências

- [Repositório do projeto](https://github.com/d0ugcarv/trabalho_final_armagedom)
- *Star Trek* — episódio [A Taste of Armageddon](https://www.imdb.com/title/tt0708461/).
