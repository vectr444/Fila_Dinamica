#include <stdio.h>
#include <string.h>
#include "requisicao.h"

int main() {
    printf("========================================\n");
    printf("   Sistema de Triagem Hospitalar\n");
    printf("========================================\n\n");

    // Cria a fila de triagem
    Requisicao* fila = criarRequisicao();
    if (fila == NULL) {
        printf("Falha ao inicializar a fila de triagem.\n");
        return 1;
    }

    // Lista de nomes dos pacientes para cadastro
    printf("[+] Cadastrando 10 pacientes na fila de triagem...\n\n");

    char listaNomes[10][50] = {
        "Ana Paula", "Bruno Silva", "Carlos Lima", "Daniela Costa", "Eduardo Reis",
        "Fernanda Souza", "Gabriel Alves", "Helena Rocha", "Igor Santos", "Julia Mendes"
    };

    for (int i = 0; i < 10; i++) {
        Paciente pac;
        pac.id = i + 1;
        strcpy(pac.nome, listaNomes[i]);
        pac.idade = 20 + i * 2;
        pac.prioridade = (i % 3) + 1;

        if (inserirPaciente(fila, &pac)) {
            printf("   -> %s (ID %d) adicionado com sucesso.\n", pac.nome, pac.id);
        } else {
            printf("   -> Falha ao adicionar %s.\n", pac.nome);
        }
    }

    printf("\n");
    imprimirRequisicao(fila);
    printf("\n");

    // Atendimento dos 3 primeiros pacientes da fila
    printf("[>] Chamando 3 pacientes para atendimento...\n\n");
    Paciente atendido;

    for (int i = 0; i < 3; i++) {
        if (removerPaciente(fila, &atendido)) {
            printf("   Atendendo agora: %s (ID %d) - Prioridade %d\n",
                   atendido.nome, atendido.id, atendido.prioridade);
        } else {
            printf("   Nenhum paciente na fila para atender.\n");
        }
    }

    printf("\n");
    printf("[i] Situacao atual da fila:\n\n");
    imprimirRequisicao(fila);
    printf("\n");

    // Encerramento e liberacao de memoria
    printf("[x] Encerrando o sistema e liberando recursos...\n");
    destruirRequisicao(&fila);

    if (fila == NULL) {
        printf("   Memoria liberada corretamente. Ponteiro anulado.\n");
    }

    printf("\n========================================\n");
    printf("   Sistema encerrado com sucesso.\n");
    printf("========================================\n");

    return 0;
}
