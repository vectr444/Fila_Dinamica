#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "requisicao.h"

// No interno da fila encadeada
typedef struct No {
    Paciente dados;
    struct No* proximo;
} No;

// Estrutura interna da fila (encapsulada pelo header)
struct Requisicao {
    No* frente;      // Ponteiro para o primeiro elemento
    No* tras;        // Ponteiro para o ultimo elemento
    int tamanho;     // Quantidade de pacientes na fila
};

// Aloca e inicializa uma fila vazia
Requisicao* criarRequisicao() {
    Requisicao* fila = (Requisicao*) malloc(sizeof(Requisicao));

    if (fila != NULL) {
        fila->frente = NULL;
        fila->tras = NULL;
        fila->tamanho = 0;
    }

    return fila;
}

// Percorre a fila liberando cada no e, por fim, a propria estrutura
void destruirRequisicao(Requisicao** fila) {
    if (fila == NULL || *fila == NULL) return;

    Requisicao* ref = *fila;
    No* atual = ref->frente;

    while (atual != NULL) {
        No* aux = atual;
        atual = atual->proximo;
        free(aux);
    }

    free(ref);
    *fila = NULL;
}

// Insere um paciente no final da fila (enqueue)
int inserirPaciente(Requisicao* fila, Paciente* pac) {
    if (fila == NULL || pac == NULL) return 0;

    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->dados = *pac;
    novo->proximo = NULL;

    if (fila->tras == NULL) {
        // Fila estava vazia: frente e tras apontam para o mesmo no
        fila->frente = novo;
        fila->tras = novo;
    } else {
        // Encadeia no final e atualiza o ponteiro de tras
        fila->tras->proximo = novo;
        fila->tras = novo;
    }

    fila->tamanho++;
    return 1;
}

// Remove o paciente da frente da fila (dequeue) e copia seus dados
int removerPaciente(Requisicao* fila, Paciente* saida) {
    if (fila == NULL || fila->frente == NULL) return 0;

    No* removido = fila->frente;

    if (saida != NULL) {
        *saida = removido->dados;
    }

    fila->frente = removido->proximo;

    // Se a fila ficou vazia, o ponteiro de tras tambem deve ser anulado
    if (fila->frente == NULL) {
        fila->tras = NULL;
    }

    free(removido);
    fila->tamanho--;

    return 1;
}

// Imprime todos os pacientes da fila no terminal
void imprimirRequisicao(Requisicao* fila) {
    if (fila == NULL) {
        printf("Fila de requisicoes invalida.\n");
        return;
    }

    printf("=== Fila de Triagem (Pacientes: %d) ===\n", fila->tamanho);

    No* atual = fila->frente;
    int posicao = 1;

    while (atual != NULL) {
        printf("  %d) [ID %d] %s | Idade: %d | Prioridade: %d\n",
               posicao++,
               atual->dados.id,
               atual->dados.nome,
               atual->dados.idade,
               atual->dados.prioridade);
        atual = atual->proximo;
    }
}
