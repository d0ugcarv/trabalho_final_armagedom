<h1 align="center">🚀 Armagedom</h1>

<p align="center">
  Simulador de Guerra Interplanetária desenvolvido em C.
</p>

Projeto desenvolvido em **C** para a disciplina **Laboratório de Programação I**, com o objetivo de implementar um jogo de estratégia baseado em batalhas entre dois planetas, utilizando matrizes, estruturas de dados, algoritmos de ataque e comunicação via rede.

## 📖 Sobre o Projeto

Inspirado no episódio *A Taste of Armageddon*, de Star Trek, o projeto apresenta uma simulação de guerra entre os planetas **Eminiar VII** e **Vendikar**.

Após a destruição dos computadores responsáveis por simular uma guerra entre os dois planetas, surge a necessidade de desenvolver um novo sistema de combate. Nesse cenário, os jogadores assumem o controle de seus respectivos planetas e precisam localizar e destruir as ilhas do adversário.

O jogo utiliza uma interface em linha de comando (CLI), com um tabuleiro bidimensional que representa o território de cada planeta.

## 🎮 Funcionamento do Jogo

Cada planeta possui um tabuleiro de **26 × 26 posições**, identificado por linhas de A a Z e colunas de 0 a 25.

O território é composto por 14 ilhas de diferentes formatos e tamanhos, totalizando uma população de 38 milhões de habitantes por planeta.

### Tipos de ilhas

| Tipo | Formato | Quantidade |
|---|---|---:|
| Ponto | 1 posição | 4 |
| Pequena | 2 posições | 2 |
| Maior | 4 posições | 2 |
| Principal | 5 posições | 1 |
| Quadrada | 2 × 2 posições | 2 |
| Triangular | 3 posições | 3 |

As ilhas podem estar posicionadas horizontalmente ou verticalmente, e sua disposição pode variar entre as partidas.

### Mecânica de combate

- Cada jogador realiza ataques indicando uma coordenada do tabuleiro.
- Os ataques podem atingir o mar ou alguma ilha.
- O resultado de cada ataque é registrado no mapa correspondente.
- Quando uma ilha é completamente destruída, seu tipo é identificado.
- O jogador continua atacando enquanto acertar uma ilha.
- A partida termina quando toda a população do planeta adversário é eliminada.

## 🧠 Inteligência Artificial

O projeto também contempla um modo de jogo automático, no qual um algoritmo realiza os ataques sem intervenção humana.

A estratégia implementada utiliza os resultados dos ataques anteriores para orientar as próximas jogadas. Quando uma ilha é atingida, o algoritmo procura explorar as posições próximas para tentar destruí-la completamente.

Essa abordagem utiliza uma pilha para armazenar e organizar posições de ataque.

## 🌐 Comunicação em Rede

A proposta do projeto prevê partidas entre dois programas executados em computadores diferentes, utilizando comunicação por datagramas UDP.

O repositório também contém exemplos separados de comunicação cliente-servidor:

- **`talker.c`**: demonstra o envio de mensagens para outro computador.
- **`listener.c`**: demonstra o recebimento de mensagens por meio de um socket UDP.

A comunicação utiliza a biblioteca de sockets disponibilizada pelo sistema operacional.

## 🛠️ Tecnologias e Conceitos

- **Linguagem C:** implementação da lógica do jogo.
- **Sockets UDP:** comunicação entre processos pela rede.
- **Matrizes:** representação dos territórios e dos ataques.
- **Structs:** representação das ilhas e suas propriedades.
- **Alocação dinâmica de memória:** gerenciamento das estruturas utilizadas durante a partida.
- **Listas encadeadas e pilhas:** organização dos movimentos da inteligência artificial.
- **Manipulação de arquivos:** leitura das configurações iniciais dos planetas.

## 📂 Estrutura do Repositório

```text
trabalho_final_armagedom/
│
├── battle.c          # Implementação principal do jogo
├── listener.c        # Exemplo de recebimento de mensagens UDP
├── talker.c          # Exemplo de envio de mensagens UDP
├── projeto.txt       # Anotações de desenvolvimento
├── Armagedom2024.pdf # Especificação original do trabalho
├── LICENSE           # Licença MIT
└── README.md         # Documentação do projeto
```

## ⚙️ Como Compilar

É necessário possuir um compilador C, como o GCC, e um ambiente Linux ou compatível com as bibliotecas de sockets utilizadas.

Para compilar o jogo principal:

```bash
gcc battle.c -o battle
```

Para compilar os exemplos de comunicação:

```bash
gcc listener.c -o listener
gcc talker.c -o talker
```

## ▶️ Como Executar

Para iniciar o jogo principal:

```bash
./battle
```

O código também possui uma rotina de jogo com configuração de planeta fornecida por arquivo, por meio da função de execução multiplayer.

Os exemplos de comunicação UDP podem ser executados separadamente:

Terminal 1 — Listener:

```bash
./listener
```

Terminal 2 — Talker:

```bash
./talker localhost
```

Para comunicação entre computadores diferentes, substitua `localhost` pelo endereço IP do computador que executa o listener.

## 📚 Documentação

A especificação original do trabalho está disponível em:

[Armagedom2024.pdf](./Armagedom2024.pdf)

## 🎓 Contexto Acadêmico

- **Disciplina:** Laboratório de Programação I
- **Instituição:** Universidade do Estado do Rio de Janeiro (UERJ)
- **Professor:** João Araujo
- **Projeto:** Um Gosto de Armagedon

## 📄 Licença

Este projeto está disponibilizado sob a licença MIT. Consulte o arquivo [LICENSE](./LICENSE) para mais informações.

---

*Vida longa e próspera! 🖖*
