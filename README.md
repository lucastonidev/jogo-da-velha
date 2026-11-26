# Trabalho Prático 03 — Jogo da Velha em C

Projeto desenvolvido para a disciplina **COM06850 - Introdução à Ciência da Computação** (UFES).  
**Professora:** Simone Dornelas Costa  
**Grupo:** 5

## Integrantes

* LORENZO BARBOSA ALVES
* LUCAS GUEDES BRAZ
* LUCAS TONIATO RODRIGUES
* KALEL MOREIRA AXIS CORDEIRO

## Sobre o Projeto

Este programa implementa o clássico **Jogo da Velha** em linguagem C, no modo **Jogador Humano (`X`) vs. Computador (`O`)**.

Principais funcionalidades implementadas:
* Escolha de quem inicia a partida (Jogador ou Computador).
* Exibição do tabuleiro em modo texto a cada rodada.
* Validação das jogadas do usuário (impedindo posições fora do tabuleiro, casas já ocupadas ou entradas inválidas).
* Detecção automática de vitória ou empate.
* **Desafio do Grupo 5 (Destaque Visual da Vitória):** ao final da partida, caso haja um vencedor, o tabuleiro é exibido uma última vez destacando em **negrito** a linha, coluna ou diagonal vencedora (utilizando códigos de formatação ANSI do terminal).

## Estratégia do Computador

Para garantir que o computador seja invencível (vencendo ou empatando em qualquer partida), foi implementado o algoritmo **Minimax**.

Na vez do computador, a função `jogadaComputador` testa cada posição vazia do tabuleiro e chama a função recursiva `minimax`, que simula todas as sequências possíveis de jogadas até o fim da partida:
* Retorna **1** se o caminho leva à vitória do computador.
* Retorna **-1** se o caminho leva à vitória do jogador humano.
* Retorna **0** se o caminho leva ao empate.

O computador sempre escolhe a jogada que maximiza a sua pontuação, assumindo que o jogador humano também fará as melhores jogadas possíveis para tentar vencer. Dessa forma, ele bloqueia qualquer tentativa de vitória do jogador e aproveita todas as chances de ganhar.

## Como Compilar e Executar

É necessário ter um compilador C instalado (como o `gcc`).

### Linux / macOS
No terminal, dentro da pasta onde está o arquivo `jogo.c`, execute:

```bash
gcc jogo.c -o jogo
./jogo
```

### Windows (Prompt de Comando / PowerShell)
No terminal, dentro da pasta do projeto, execute:

```bash
gcc jogo.c -o jogo.exe
jogo.exe
```

## Como Jogar

1. Ao iniciar o programa, digite `1` para o Jogador (`X`) começar ou `2` para o Computador (`O`) começar.
2. Na sua vez, digite a **linha** e a **coluna** desejadas (valores de `0` a `2`), separados por espaço. Exemplo: `1 1` para jogar no centro do tabuleiro.
3. O jogo continua até haver vitória do computador ou empate.