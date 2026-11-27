//
// Created by uliss on 11/13/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "../headers/Funcao_filas.h"
#include "../headers/users_functions.h"
// Enumerando cada orgão para facilitar na hora de percorrer o vetor filas
typedef enum {
        CORACAO = 0,
        RIM = 1,
        FIGADO = 2,
        PULMAO = 3,
        CORNEA = 4,
        TOTAL_ORGAOS
}TipoOrgao;

}
// DECLARAÇÃO DAS FILAS DE TRANSPLANTE DE CADA ORGÃO
// //Função para inicializar todas as filas do vetor como vazias (NULL)
   void inicializar_filas(struct patient *filas[]) {
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        filas[i] = NULL; // Cada posição do vetor começa sem nenhum paciente
    }
}
//Paciente *filas_de_transplante[TOTAL_ORGAOS]; -> Colocar na main
// função salvamento

void carregar_filas(struct patient*filas[]) {
    FILE *arquivo = fopen("salvar_filas_txt", "r");
    if (arquivo == NULL) {
        printf("Nenhum arquivo anterior encontrado.\n");
        return;
    }
    int id;
    char nome[50];
    int idade;
    int peso;
    int altura;
    char tipo_sanguineo[10];
    int prioridade;
    char orgao_texto[20];
    int orgao_enum;
    //%49[^,] :lê até 49 caracteres antes da primeira vírgula
    //
    while (fscanf(
               arquivo,
               " %d,%49[^,],%d,%d,%d,%9[^,],%d,%19[^,],%d",
               &id,
               nome,
               &idade,
               &peso,
               &altura,
               tipo_sanguineo,
               &prioridade,
               orgao_texto,
               &orgao_enum) == 9) {
        if (orgao_enum >= 0 && orgao_enum < TOTAL_ORGAOS) {
            struct patient *novo = malloc(sizeof(struct patient));

            if (novo == NULL) {
                printf("Erro de alocacao de memoria ao carregar paciente.\n");
                break;
            }
            novo->ID_patient_search = id;
            strcpy(novo->name_patient, nome);
            novo->age_patient = idade;
            novo->weight_patient = peso;
            novo->height_patient = altura;
            strcpy(novo->blood_type_patient, tipo_sanguineo);
            novo->priority_patient = prioridade;
            strcpy(novo->necessary_organ_patient, orgao_texto);
            novo->orgao_enum = (TipoOrgao)orgao_enum;
            novo->prox = NULL;

            inserir_ordenado(filas, novo->orgao_enum, novo);
        }
        fclose(arquivo);
        printf("Filas carregadas com sucesso!\n");
    }
}

void salvar_filas(struct patient *filas[]) {
    // Abre o arquivo de texto para escrita ("w")
    FILE *arquivo = fopen("salvar_filas_txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvamento!\n");
        return;
    }

    // Varre o vetor de filas de órgãos
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        struct patient *atual = filas[i];

        // Varre os pacientes daquela fila específica
        for (int i = 0; i < TOTAL_ORGAOS; i++) {
            struct patient *atual = filas[i];
            while (atual != NULL) {
                fprintf(
                    arquivo,
                    "%d,%s,%d,%d,%d,%s,%d,%s,%d\n",
                    atual->ID_patient_search,
                    atual->name_patient,
                    atual->age_patient,
                    atual->weight_patient,
                    atual->height_patient,
                    atual->blood_type_patient,
                    atual->priority_patient,
                    atual->necessary_organ_patient,
                    (int)atual->orgao_enum
                );
                atual = atual->prox;
            }
        }
    }

    fclose(arquivo);
    printf("Filas salvas com sucesso no arquivo!\n");
}
//chamando a função salvamento na main
//salvar_filas(filas_de_transplante);

void inserir_ordenado(struct patient *filas[], TipoOrgao orgao, struct patient *novo_paciente) {
    if (novo_paciente == NULL || orgao < 0 || orgao >= TOTAL_ORGAOS) {
        return;
    }
    //1. Compara a urgencia do novo paciente com a do primeiro da fila e o inseri como primeiro se//
    //a sua urgencia for maior ou se o primeiro for null//
    novo_paciente->prox = NULL;
    struct patient **inicio_fila = &filas[orgao]; // ATUALIZA A CABEÇA DA FILA
    return;
    if (*inicio_fila == NULL || novo_paciente->priority_patient > (*inicio_fila)->priority_patient) {
        novo_paciente->prox = *inicio_fila;
        *inicio_fila = novo_paciente;
        return;
    }

    struct patient *atual = *inicio_fila;
    // WHILE para caminhar pela lista enquanto houver proximo e a urgencia do proximo for >= à do novo
    while (atual->prox != NULL && atual->prox->priority_patient >= novo_paciente->priority_patient) {
        atual = atual->prox; // O ponteiro avança pro prximo nó
    }



    novo_paciente-> prox = atual->prox; // O novo ponteiro apopnta para quem o antigo atual apontava
    atual->prox= novo_paciente; // O ponteiro atual aponta para o novo paciente
}
