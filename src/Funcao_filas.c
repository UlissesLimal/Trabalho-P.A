//
// Created by uliss on 11/13/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "../headers/Funcao_filas.h"
#include "../headers/users_functions.h"
struct paciente {// recebe os dados do paciente do arquivo
    int ID_patient_search;
    char name_patient[50];
    int age_patient;
    int weight_patient;
    int height_patient;
    char blood_type_patient[10];
    int priority_patient;
    char necessary_organ_patient[20];
    struct paciente *proximo;
};
// Enumerando cada orgão para facilitar na hora de percorrer o vetor filas
typedef enum {
        CORACAO = 0,
        RIM = 1,
        FIGADO = 2,
        PULMAO = 3,
        CORNEA = 4,
        TOTAL_ORGAOS
}TipoOrgao;

// DECLARAÇÃO DAS FILAS DE TRANSPLANTE DE CADA ORGÃO
void inicializar_filas(Paciente *filas[]) {  //Função para inicializar todas
                                            //as filas do vetor como vazias (NULL)
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        filas[i] = NULL; // Cada posição do vetor começa sem nenhum paciente
    }
}
//Paciente *filas_de_transplante[TOTAL_ORGAOS]; -> Colocar na main
// função salvamento
void salvar_filas(Paciente* filas[]) {
    // Abre o arquivo de texto para escrita ("w")
    FILE *arquivo = fopen("salvar_filas_txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvamento!\n");
        return;
    }

    // Varre o vetor de filas de órgãos
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        Paciente *atual = filas[i];

        // Varre os pacientes daquela fila específica
        while (atual != NULL) {
            fprintf(arquivo, "%s,%d,%d\n", atual->nome, atual->tipo_orgao, atual->urgencia);
            atual = atual->proximo;
        }
    }

    fclose(arquivo);
    printf("Filas salvas com sucesso no arquivo!\n");
}
//chamando a função salvamento na main
//salvar_filas(filas_de_transplante);

void ordenar(struct paciente **inicio_fila, struct paciente *novo_paciente) {
    if (*inicio_fila == NULL || novo_paciente->priority_patient > (*inicio_fila)-> priority_patient) {
         //1. Compara a urgencia do novo paciente com a do primeiro da fila e o inseri como primeiro se//
         //a sua urgencia for maior ou se o primeiro for null//
         novo_paciente->proximo = *inicio_fila;
         *inicio_fila = novo_paciente; // ATUALIZA A CABEÇA DA FILA
         return;
    }
    struct paciente *atual = *inicio_fila;
    // WHILE para caminhar pela lista enquanto houver proximo e a urgencia do proximo for >= à do novo
    while (atual->proximo != NULL && atual->proximo->priority_patient >= novo_paciente->priority_patient) {
        atual = atual->proximo; // O ponteiro avança pro prximo nó

    }
    novo_paciente-> proximo = atual->proximo; // O novo ponteiro apopnta para quem o antigo atual apontava
    atual->proximo= novo_paciente; // O ponteiro atual aponta para o novo paciente
}
