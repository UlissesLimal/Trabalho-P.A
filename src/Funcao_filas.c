//
// Created by uliss on 11/13/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "../headers/Funcao_filas.h"
#include "../headers/users_functions.h"
#include <string.h>
#include <ctype.h>


// DECLARAÇÃO DAS FILAS DE TRANSPLANTE DE CADA ORGÃO
// //Função para inicializar todas as filas do vetor como vazias (NULL)
void inicializar_filas(struct patient *filas[]) {
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        filas[i] = NULL; // Cada posição do vetor começa sem nenhum paciente
    }
}
//Paciente *filas_de_transplante[TOTAL_ORGAOS]; -> Colocar na main
// função salvamento

// Vetor de nomes legiveis indexado diretamente pelos valores de TipoOrgao (0 a 4)
static const char *NOMES_ORGAOS[TOTAL_ORGAOS] = {
    "CORACAO",
    "RIM",
    "FIGADO",
    "PULMAO",
    "CORNEA"
};
void carregar_filas(struct patient *filas[]) {
    if (filas == NULL) return;
    FILE *arquivo = fopen("data/patient_data.txt", "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo de pacientes");
        return;
    }
    struct patient dados = {0};
    int total = 0;
    int leitura;
    while ((leitura = fscanf(arquivo," ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
    &dados.ID_patient_search,
    dados.name_patient,
    &dados.age_patient,
    &dados.weight_patient,
    &dados.height_patient,
    dados.blood_type_patient,
    &dados.priority_patient,
    dados.necessary_organ_patient,
    dados.patient_availability)) == 9){
        int orgao_enum = -1;
        char orgao_normalizado[20];
        strcpy(orgao_normalizado, dados.necessary_organ_patient);
        for (int i = 0; orgao_normalizado[i] != '\0'; i++) {
            orgao_normalizado[i] = (char)toupper((unsigned char)orgao_normalizado[i]);
        }
        for (int i = 0; i < TOTAL_ORGAOS; i++) {
            if (strcmp(orgao_normalizado, NOMES_ORGAOS[i]) == 0) {
                orgao_enum = i;
                break;
            }
        }
        if (orgao_enum == -1) {
            printf("Orgao invalido no paciente %d.\n", dados.ID_patient_search);
            continue;
        }
        struct patient *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            printf("Erro de alocacao de memoria ao carregar paciente.\n");
            break;
        }
        *novo = dados;
        novo->orgao_enum = (TipoOrgao)orgao_enum;
        novo->prox = NULL;
        inserir_ordenado(filas, novo->orgao_enum, novo);
        total++;
    }
    if (ferror(arquivo)) {
        perror("Erro ao ler pacientes");
    } else if (leitura != EOF && leitura != 9) {
        fprintf(stderr, "Registro de paciente invalido: leitura interrompida.\n");
    }
    fclose(arquivo);
    //printf("Total de pacientes carregados: %d\n", total);
}

void salvar_filas(struct patient *filas[]) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    FILE *arquivo = fopen("data/salvar_filas.txt", "w");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo para salvamento");
        return;
    }
    int erro = 0;
    for (int i = 0; i < TOTAL_ORGAOS && !erro; i++) {
        struct patient *atual = filas[i];
        while (atual != NULL) {
            if (fprintf(arquivo, "%d,%s,%d,%d,%d,%s,%d,%s,%s, %d\n",
            atual->ID_patient_search,
            atual->name_patient,
            atual->age_patient,
            atual->weight_patient,
            atual->height_patient,
            atual->blood_type_patient,
            atual->priority_patient,
            atual->necessary_organ_patient,
            atual->patient_availability,
            (int)atual->orgao_enum) < 0) {
                erro = 1;
                break;
            }
            atual = atual->prox;
        }
    }
    if (fclose(arquivo) == EOF) erro = 1;
    if (erro) fprintf(stderr, "Erro ao salvar filas.\n");
    //else printf("Filas salvas com sucesso!\n");
}







//chamando a função salvamento na main
//salvar_filas(filas_de_transplante);

void inserir_ordenado(struct patient *filas[], TipoOrgao orgao, struct patient *novo_paciente) {
    if (filas == NULL || novo_paciente == NULL || orgao < 0 || orgao >= TOTAL_ORGAOS) {
        return;
    }
    //1. Compara a urgencia do novo paciente com a do primeiro da fila e o inseri como primeiro se//
    //a sua urgencia for maior ou se o primeiro for null//
    novo_paciente->prox = NULL;
    struct patient **inicio_fila = &filas[orgao]; // ATUALIZA A CABEÇA DA FILA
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
    salvar_filas(filas);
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

// Percorre todas as filas de orgaos e imprime todos os pacientes cadastrados
void imprimir_todos_pacientes(struct patient *filas[]) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    int total_geral = 0;
    FILE *arquivo = fopen("data/salvar_filas.txt", "w");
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
                   "Sangue: %s | Prioridade: %d | Orgao: %s", "Disponibilidade: %s\n",
                   posicao,
                   atual->ID_patient_search,
                   atual->name_patient,
                   atual->age_patient,
                   atual->weight_patient,
                   atual->height_patient,
                   atual->blood_type_patient,
                   atual->priority_patient,
                   orgao_no,
                   atual->patient_availability);
            if (arquivo != NULL) {
                fprintf(arquivo, "  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
                   "Sangue: %s | Prioridade: %d | Orgao: %s", "Disponibilidade: %s\n",
                   posicao,
                   atual->ID_patient_search,
                   atual->name_patient,
                   atual->age_patient,
                   atual->weight_patient,
                   atual->height_patient,
                   atual->blood_type_patient,
                   atual->priority_patient,
                   orgao_no,
                   atual->patient_availability);
            }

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
void listar_usuarios_ordem_alfabetica() {
    FILE *arquivo = fopen("data/patient_data.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    struct patient lista[100];
    int total = 0;
    while (total < 100 &&
           fscanf(arquivo, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
                  &lista[total].ID_patient_search,
                  lista[total].name_patient,
                  &lista[total].age_patient,
                  &lista[total].weight_patient,
                  &lista[total].height_patient,
                  lista[total].blood_type_patient,
                  &lista[total].priority_patient,
                  lista[total].necessary_organ_patient,
                  lista[total].patient_availability) == 9) {
        total++;
    }
    fclose(arquivo);
    if (total == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (strcmp(lista[j].name_patient, lista[j + 1].name_patient) > 0) {
                struct patient aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    printf("\n=== PACIENTES EM ORDEM ALFABETICA ===\n");
    for (int i = 0; i < total; i++) {
        printf("%d. Nome: %s | ID: %d | Idade: %d | Sangue: %s | Prioridade: %d | Orgao: %s | Status: %s\n",
               i + 1,
               lista[i].name_patient,
               lista[i].ID_patient_search,
               lista[i].age_patient,
               lista[i].blood_type_patient,
               lista[i].priority_patient,
               lista[i].necessary_organ_patient,
               lista[i].patient_availability);
    }
}
void listar_usuarios_por_codigo() {
    FILE *arquivo = fopen("data/patient_data.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    struct patient lista[100];
    int total = 0;
    while (total < 100 &&
           fscanf(arquivo, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
                  &lista[total].ID_patient_search,
                  lista[total].name_patient,
                  &lista[total].age_patient,
                  &lista[total].weight_patient,
                  &lista[total].height_patient,
                  lista[total].blood_type_patient,
                  &lista[total].priority_patient,
                  lista[total].necessary_organ_patient,
                  lista[total].patient_availability) == 9) {
        total++;
    }
    fclose(arquivo);
    if (total == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (lista[j].ID_patient_search > lista[j + 1].ID_patient_search) {
                struct patient aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    printf("\n=== PACIENTES POR CODIGO (ID) ===\n");
    for (int i = 0; i < total; i++) {
        printf("ID: %d | Nome: %s | Idade: %d | Sangue: %s | Prioridade: %d | Orgao: %s | Status: %s\n",
               lista[i].ID_patient_search,
               lista[i].name_patient,
               lista[i].age_patient,
               lista[i].blood_type_patient,
               lista[i].priority_patient,
               lista[i].necessary_organ_patient,
               lista[i].patient_availability);
    }
}