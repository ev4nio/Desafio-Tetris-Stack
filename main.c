/*
 * PROJETO: Tetris Stack
 * DESCRIÇÃO: Simulação de fila de peças futuras (Next Queue) usando Fila Circular.
 * ESTRUTURA DE DADOS: Fila Estática Circular (Circular Queue).
 * DATA: 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Necessário para gerar peças aleatórias

// Capacidade máxima da fila de visualização (ex: mostra as próximas 5 peças)
#define MAX_FILA 5

// --- Definição das Estruturas ---

// Representa a peça do jogo
struct Peca {
    char nome;  // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;     // Identificador único da peça
};

// Estrutura de controle da Fila Circular
struct Fila {
    struct Peca itens[MAX_FILA];
    int inicio;
    int fim;
    int total; // Quantidade atual de peças na fila
};

// Variável global para gerar IDs únicos sequenciais
int contadorIds = 0;

// --- Protótipos das Funções ---
void inicializarFila(struct Fila *f);
struct Peca gerarPeca();
void inserirPeca(struct Fila *f); // Enqueue
void jogarPeca(struct Fila *f);   // Dequeue
void exibirFila(struct Fila *f);
void limparBuffer();

int main() {
    struct Fila filaPecas;
    int opcao;

    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // Configuração inicial
    inicializarFila(&filaPecas);

    printf("=== TETRIS STACK: CONTROLE DE PEÇAS ===\n");
    printf("Sistema iniciado. Fila carregada.\n");

    do {
        // Exibe o estado atual antes do menu
        exibirFila(&filaPecas);

        // Menu de Opções
        printf("\n--- Painel de Controle ---\n");
        printf("1. Jogar peça atual (Dequeue)\n");
        printf("2. Adicionar nova peça (Enqueue)\n");
        printf("0. Sair\n");
        printf("Escolha uma ação: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                jogarPeca(&filaPecas);
                break;
            case 2:
                inserirPeca(&filaPecas);
                break;
            case 0:
                printf("Encerrando Tetris Stack...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
        printf("\n"); // Pula linha para organização visual

    } while (opcao != 0);

    return 0;
}

// --- Implementação das Funções ---

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Inicializa a fila e já preenche com algumas peças iniciais
void inicializarFila(struct Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;

    // O desafio pede para inicializar com um número fixo de elementos.
    // Vamos encher a fila inicialmente.
    for(int i = 0; i < MAX_FILA; i++) {
        inserirPeca(f);
    }
}

// Gera uma peça aleatória com ID incremental
struct Peca gerarPeca() {
    struct Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L', 'Z', 'S', 'J'};
    
    // Sorteia um índice de 0 a 6
    nova.nome = tipos[rand() % 7];
    nova.id = contadorIds++;
    
    return nova;
}

// Função ENQUEUE: Adiciona no final da fila circular
void inserirPeca(struct Fila *f) {
    if (f->total >= MAX_FILA) {
        printf("[AVISO] A fila de visualização está cheia! Jogue uma peça antes.\n");
        return;
    }

    struct Peca p = gerarPeca();

    // Insere na posição 'fim'
    f->itens[f->fim] = p;

    // Lógica Circular: Se fim for 4 e MAX for 5, (4+1)%5 = 0. Volta ao início.
    f->fim = (f->fim + 1) % MAX_FILA;
    f->total++;

    // Só exibe mensagem se o sistema já estiver rodando (id > 5 assume que passou da inicialização)
    if (p.id >= MAX_FILA) {
        printf("[NOVA PEÇA] Gerada: [%c %d]\n", p.nome, p.id);
    }
}

// Função DEQUEUE: Remove do início da fila circular
void jogarPeca(struct Fila *f) {
    if (f->total == 0) {
        printf("[ERRO] Não há peças na fila para jogar!\n");
        return;
    }

    struct Peca p = f->itens[f->inicio]; // Pega a peça da frente

    // Lógica Circular para o início
    f->inicio = (f->inicio + 1) % MAX_FILA;
    f->total--;

    printf("[JOGADA] Peça utilizada: [%c %d]\n", p.nome, p.id);
}

// Percorre a fila circular corretamente para exibição
void exibirFila(struct Fila *f) {
    printf("\nFila de peças [Próximas]: ");
    if (f->total == 0) {
        printf("(Vazia)");
    } else {
        int i = f->inicio;
        for (int count = 0; count < f->total; count++) {
            printf("[%c %d] ", f->itens[i].nome, f->itens[i].id);
            
            // Avança o índice circularmente apenas para impressão
            i = (i + 1) % MAX_FILA;
        }
    }
    printf("\n------------------------------------------------\n");
}