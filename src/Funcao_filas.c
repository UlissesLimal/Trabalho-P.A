//
// Created by uliss on 11/13/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "../headers/Funcao_filas.h"
#include "../headers/users_functions.h"
#include "donations.h"
#include <string.h>// Enumerando cada orgão para facilitar na hora de percorrer o vetor filas


// DECLARAÇÃO DAS FILAS DE TRANSPLANTE DE CADA ORGÃO
// //Função para inicializar todas as filas do vetor como vazias (NULL)
void inicializar_filas(struct patient *filas[]) {
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        filas[i] = NULL; // Cada posição do vetor começa sem nenhum paciente
    }
}
//Paciente *filas_de_transplante[TOTAL_ORGAOS]; -> Colocar na main
// função salvamento

void carregar_filas(struct patient *filas[]) {
    FILE *arquivo = fopen("patient_data.txt", "r");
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
    // Abre o arquivo de texto para escrita ("a") adicona a nova fila no fim do arquivo
    FILE *arquivo = fopen("salvar_filas_txt", "a");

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


void pesquisar_posicao(struct patient *filas[],int id_usuario) {
    // Verifica se o vetor de filas e valido antes de tentar acessar suas posicoes
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }

    // Laco externo: percorre cada fila de orgao (de 0 ate TOTAL_ORGAOS - 1)
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        // Aponta para o primeiro paciente da fila do orgao atual
        struct patient *atual = filas[i];

        // Reinicia o contador de posicao em 1 para cada nova fila de orgao
        int posicao = 1;

        // Laco interno: caminha no por no dentro da fila do orgao 'i' ate o fim (NULL)
        while (atual != NULL) {
            // Compara o ID do paciente atual com o ID que o usuario digitou
            if (atual->ID_patient_search == id_usuario) {
                printf("\n--- Paciente Encontrado ---\n");
                printf("ID: %d\n", atual->ID_patient_search);
                printf("Nome: %s\n", atual->name_patient);
                printf("Orgao: %s (codigo %d)\n", atual->necessary_organ_patient, (int)atual->orgao_enum);
                printf("Prioridade: %d\n", atual->priority_patient);
                printf("Posicao na fila do orgao: %d\n", posicao);

                // Encerra a funcao imediatamente, pois os IDs sao unicos no sistema
                return;
            }

            // Avanca para o proximo paciente da fila e incrementa a posicao
            atual = atual->prox;
            posicao++;
        }
    }

    // Se saiu dos dois lacos sem dar 'return', o ID nao existe em nenhuma das filas
    printf("Paciente com ID %d nao encontrado em nenhuma fila.\n", id_usuario);
}

// Vetor de nomes legiveis indexado diretamente pelos valores de TipoOrgao (0 a 4)
static const char *NOMES_ORGAOS[TOTAL_ORGAOS] = {
    "CORACAO",
    "RIM",
    "FIGADO",
    "PULMAO",
    "CORNEA"
};

// Percorre todas as filas de orgaos e imprime todos os pacientes cadastrados
void imprimir_todos_pacientes(struct patient *filas[]) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }

    int total_geral = 0;

    printf("\n==================== FILAS DE PACIENTES ====================\n");

    // Percorre cada fila de orgao (de CORACAO ate CORNEA)
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        const char *nome_orgao;

        // Valida se o indice 'i' esta dentro do vetor NOMES_ORGAOS
        if (i >= 0 && i < TOTAL_ORGAOS) {
            nome_orgao = NOMES_ORGAOS[i];
        } else {
            nome_orgao = "DESCONHECIDO";
        }

        printf("\n--- Orgao: %s (codigo %d) ---\n", nome_orgao, i);

        struct patient *atual = filas[i];

        // Se a fila desse orgao estiver vazia, avisa e passa para o proximo
        if (atual == NULL) {
            printf("  Nenhum paciente na fila.\n");
            continue;
        }

        int posicao = 1;

        // Caminha no por no na fila ordenada daquele orgao
        while (atual != NULL) {
            const char *orgao_no;

            // Traduz o enum do paciente com seguranca; se estiver fora da faixa, usa o texto salvo
            if (atual->orgao_enum >= 0 && atual->orgao_enum < TOTAL_ORGAOS) {
                orgao_no = NOMES_ORGAOS[atual->orgao_enum];
            } else {
                orgao_no = atual->necessary_organ_patient;
            }

            printf("  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
                   "Sangue: %s | Prioridade: %d | Orgao: %s\n",
                   posicao,
                   atual->ID_patient_search,
                   atual->name_patient,
                   atual->age_patient,
                   atual->weight_patient,
                   atual->height_patient,
                   atual->blood_type_patient,
                   atual->priority_patient,
                   orgao_no);

            atual = atual->prox;
            posicao++;
            total_geral++;
        }
    }

    printf("\nTotal geral de pacientes nas filas: %d\n", total_geral);
    printf("==============================================================\n");
}
void imprimir_fila_por_orgao(struct patient *filas[], TipoOrgao orgao) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }

    if (orgao < 0 || orgao >= TOTAL_ORGAOS) {
        printf("Orgao invalido.\n");
        return;
    }

    const char *nome_orgao = NOMES_ORGAOS[orgao];
    struct patient *atual = filas[orgao];

    printf("\n--- Fila de Pacientes: %s (codigo %d) ---\n", nome_orgao, (int)orgao);

    if (atual == NULL) {
        printf("  Nenhum paciente na fila de %s.\n", nome_orgao);
        return;
    }

    int posicao = 1;

    // Percorre a fila ja ordenada por prioridade (e estabilidade FIFO)
    while (atual != NULL) {
        printf("  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
               "Sangue: %s | Prioridade: %d\n",
               posicao,
               atual->ID_patient_search,
               atual->name_patient,
               atual->age_patient,
               atual->weight_patient,
               atual->height_patient,
               atual->blood_type_patient,
               atual->priority_patient);

        atual = atual->prox;
        posicao++;
    }
}