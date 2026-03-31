#ifndef REQUISICAO_H
#define REQUISICAO_H

// Estrutura que representa um paciente no sistema de triagem
typedef struct {
    int id;            // Identificador unico do paciente
    char nome[50];     // Nome completo do paciente
    int idade;         // Idade do paciente
    int prioridade;    // Nivel de prioridade (1 a 3)
} Paciente;

// Tipo opaco para encapsular a fila de requisicoes
typedef struct Requisicao Requisicao;

// Cria e retorna uma nova fila de requisicoes vazia
Requisicao* criarRequisicao();

// Libera toda a memoria da fila e anula o ponteiro externo
void destruirRequisicao(Requisicao** fila);

// Adiciona um paciente ao final da fila. Retorna 1 se ok, 0 se falhou
int inserirPaciente(Requisicao* fila, Paciente* pac);

// Remove o paciente do inicio da fila e copia seus dados em 'saida'. Retorna 1 se ok, 0 se vazia
int removerPaciente(Requisicao* fila, Paciente* saida);

// Exibe no terminal todos os pacientes presentes na fila
void imprimirRequisicao(Requisicao* fila);

#endif
