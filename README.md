# Tetris Stack - Sistema de Fila de Peças

Este projeto simula a lógica da "Next Queue" (Fila de Próximas Peças) de um jogo estilo Tetris, desenvolvido em linguagem C para a ByteBros.

## 🎯 Objetivo
Implementar uma estrutura de dados do tipo **Fila Circular (Circular Queue)** para gerenciar a entrada e saída de peças do jogo, garantindo performance e uso eficiente de memória.

## 📋 Funcionalidades
O sistema gerencia um buffer fixo de peças (ex: 5 próximas peças):

* **Gerar Peça Automática:** Cria peças com tipos ('I', 'O', 'T', 'L', etc.) e IDs únicos.
* **Jogar Peça (Dequeue):** Remove a peça da frente da fila para ser usada no tabuleiro.
* **Adicionar Peça (Enqueue):** Insere uma nova peça no final da fila, respeitando a circularidade do vetor.
* **Visualizar:** Exibe o estado atual da fila na ordem correta.

## 🛠️ Tecnologias e Conceitos
* Linguagem C
* Structs (Estruturas Compostas)
* Algoritmo de Fila Circular (Uso de operador Modulo `%`)
* Geração de números aleatórios (`rand`)

## 🚀 Como executar
Compile o código `main.c` e execute o programa. O sistema iniciará com a fila cheia e permitirá interações via menu numérico.
