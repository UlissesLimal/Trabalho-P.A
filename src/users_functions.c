//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../headers/users_functions.h"
struct user_data_donor* receive_donor_data() {
    struct user_data_donor *donor_data = malloc(sizeof(struct user_data_donor));
    FILE *file = fopen("donor_data.txt","r");

    struct user_data_donor *lista = NULL;
    struct user_data_donor *ultimo = NULL;

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        free(donor_data);
        return NULL;
    }
    while (fscanf(file, "%d", &donor_data -> ID) == 1) {
        fscanf(file, "%49s", donor_data -> name);
        fscanf(file, "%d", &donor_data -> age);
        fscanf(file, "%d", &donor_data -> weight);
        fscanf(file, "%d", &donor_data -> height);
        fscanf(file, "%9s", donor_data -> blood_type);
        fscanf(file, "%d", &donor_data -> priority);
        fscanf(file, "%19s", donor_data -> necessary_organ);
        donor_data->prox = NULL;
        if (lista  == NULL) {
            lista = donor_data;
        } else {
            ultimo->prox = donor_data;
        }
        ultimo = donor_data;
        donor_data = malloc(sizeof(struct user_data_donor));
    }
    free(donor_data);
    fclose(file);
    return lista;
}
struct user_data_donor *add_donor(struct user_data_donor *lista){ // funca q adciona um novo doador
    struct user_data_donor *novo = malloc(sizeof(struct user_data_donor));
    printf("\n--- Novo Cadastro de Doador ---\n");
    printf("ID: ");
    scanf("%d", &novo -> ID);
    struct user_data_donor *atual = lista;
    while (atual != NULL) {
        if (atual-> ID == novo -> ID) {
            printf("Esse ID já existe!\n");
            free(novo);
            return lista;
        }
        atual = atual -> prox;
    }
   printf("Nome: ");
   scanf("%49s", novo->name);
   printf("Idade: ");
   scanf("%d", &novo->age);
   printf("Peso: ");
   scanf("%d", &novo->weight);
   printf("Tipo Sanguineo: ");
   scanf("%9s", novo->blood_type);
   printf("Prioridade: ");
   scanf("%d", &novo->priority);
   printf("Orgão Necessario: ");
   scanf("%19s", novo->necessary_organ);
   novo->prox = lista;
   printf("Doador cadastrado com sucesso!\n");
   return novo;
};
void delete_donor(struct user_data_donor **lista) { // funcao que exclui os dados do doador
    FILE *file = fopen("donor_data.txt","a");
    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo. \n");
        return;
    };
    if (lista == NULL || *lista == NULL) {
        printf("\nA lista de doadores esta vazia.\n");
        return;
    };
    int busca_id;
    printf("\nDigite o ID do doador para excluir: ");
    scanf("%d", &busca_id);
    struct user_data_donor *atual = *lista;
    struct user_data_donor *anterior = NULL;
    while (atual != NULL && atual->ID != busca_id) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        printf("Doador nao encontrado.\n");
        return;
    }
    if (anterior == NULL) {
        *lista = atual->prox; // Atualiza diretamente o ponteiro original da main
    } else {
        anterior->prox = atual->prox;
    }
    free(atual);
    printf("Doador excluido com sucesso!\n");
}
int select_patient() { // Recebe o ID do paciente para busca
    int ID_patient;
    printf("Digite o ID do paciente: ");
    scanf("%d", &ID_patient);
    struct patient patient;
    if (search_patient(ID_patient, &patient)) {
        printf("Paciente encontrado!!\n");
        show_search_patient(ID_patient);
    }else {
        printf("ID de paciente nao encontrado!!!\n");
    }
    return ID_patient;
}

void show_search_patient(int ID) { //Se o paciente existir ele armazena os dados no struct paciente e salva
    struct patient patient;
    if (search_patient(ID, &patient)) {
        printf("Nome: %s\n", patient.name_patient);
        printf("Idade: %d\n", patient.age_patient);
        printf("Peso: %d\n", patient.weight_patient);
        printf("Altura: %d\n", patient.height_patient);
        printf("Tipo sanguineo: %s\n", patient.blood_type_patient);
        printf("Prioridade: %d\n", patient.priority_patient);
        printf("Orgao: %s\n", patient.necessary_organ_patient);
    }
}
bool search_patient(int ID, struct patient *patient) { // Procura o ID do paciente no arquivo e verifica se ele existe
    FILE *file= fopen("data/patient_data.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }

    int ID_user_patient;

    while ((fscanf(file, "ID: %d", &ID_user_patient)) == 1 ) {
        if (ID_user_patient == ID) {
            patient -> ID_patient_search = ID;
            fscanf(file, "%49s", patient->name_patient);
            fscanf(file, "%d", &patient->age_patient);
            fscanf(file, "%d", &patient->weight_patient);
            fscanf(file, "%d", &patient->height_patient);
            fscanf(file, "%9s", patient->blood_type_patient);
            fscanf(file, "%d", &patient->priority_patient);
            fscanf(file, "%19s", patient->necessary_organ_patient);
            break;
        }else {
            fscanf(file, "%*49s\n%*d\n%*d\n%*d\n%*9s\n%*d\n%*19s\n");
        }
    }
    fclose(file);

    return(ID_user_patient == ID);
}
void editar_cadastro_patient(struct patient *p) { // modifica cadastro paciente
    int escolha_modificacao;
    printf("Qual dado deseja modificar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Altura\n");
    printf("[5] Tipo sanguineo\n");
    printf("[6] Orgao necessario\n");
    printf("[7] Prioridade\n");
    printf("opcao: ");
    scanf("%d", &escolha_modificacao);
    while (escolha_modificacao !=1 && escolha_modificacao !=2 && escolha_modificacao !=3 && escolha_modificacao !=4 && escolha_modificacao !=5 && escolha_modificacao !=6 && escolha_modificacao !=7 && escolha_modificacao != 0){
        printf("Escolha um opcao valida: ");
        scanf("%d", &escolha_modificacao);
    }
    switch (escolha_modificacao) {
        case 1:
            while (getchar() != '\n'); // limpa o /n deixado pelo scanf
            printf("Nome(Alteracao): ");
            if (fgets(p->name_patient, sizeof(p->name_patient), stdin)) {
                p->name_patient[strcspn(p->name_patient, "\n")] = '\0';
            }
            break;
        case 2:
            printf("Idade(Alteracao): ");
            scanf("%d", &p->age_patient);
            break;
        case 3:
            printf("Peso(Alteracao): ");
            scanf("%d", &p->weight_patient);
            break;
        case 4:
            printf("Altura(Alteracao): ");
            scanf("%d", &p->height_patient);
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%s", p->necessary_organ_patient);
            break;
        case 6:
            printf("Orgao necessario (alteracao): ");
            scanf("%19s", p->necessary_organ_patient);
            break;
        case 7:
            printf("Prioridade(Alteracao): ");
            scanf("%d", &p->priority_patient);
            break;
    }
    salvar_alteracao_dados(p);
    printf("Alteracao de cadastro concluida com sucesso");
}
void salvar_alteracao_dados(struct patient *atualizado){
    struct patient paciente;
    FILE *original = fopen("data/patient_data.txt","r");
    FILE *temporario = fopen("data/patient_data.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, "ID: %d",  &paciente.ID_patient_search) == 1) {
        fscanf(original, "%49s", paciente.name_patient);
        fscanf(original, "%d", &paciente.age_patient);
        fscanf(original, "%d", &paciente.weight_patient);
        fscanf(original, "%d", &paciente.height_patient);
        fscanf(original, "%9s", paciente.blood_type_patient);
        fscanf(original, "%d", &paciente.priority_patient);
        fscanf(original, "%19s", paciente.necessary_organ_patient);
        if (paciente.ID_patient_search == atualizado->ID_patient_search) {
            paciente = *atualizado;
            encontrou = 1;
        }
        fprintf(temporario, "ID: %d\n", paciente.ID_patient_search);
        fprintf(temporario, "%s\n", paciente.name_patient);
        fprintf(temporario, "%d\n", paciente.age_patient);
        fprintf(temporario, "%d\n", paciente.weight_patient);
        fprintf(temporario, "%d\n", paciente.height_patient);
        fprintf(temporario, "%s\n", paciente.blood_type_patient);
        fprintf(temporario, "%d\n", paciente.priority_patient);
        fprintf(temporario, "%s\n", paciente.necessary_organ_patient);
    }
    fclose(original);
    fclose(temporario);
    if (!encontrou) {
        remove("data/patient_data.tmp");
        printf("Paciente nao encontrado.\n");
        return;
    }
    remove("data/patient_data.txt");
    rename("data/patient_data.tmp", "data/patient_data.txt");
    printf("Cadastro atualizado com sucesso.\n");
}