//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../headers/users_functions.h"
void receive_donor_data(struct user_data_donor **lista) {
    FILE *file = fopen("data/donor_data.txt", "r");
    *lista = NULL;
    struct user_data_donor *ultimo = NULL;
    if (file == NULL) {
        printf("Arquivo de doadores nao encontrado. Iniciando lista vazia.\n");
        return;
    }
    struct user_data_donor *donor_data = malloc(sizeof(struct user_data_donor));
    if (donor_data == NULL) {
        fclose(file);
        return;
    }
    while (fscanf(file, "%d", &donor_data->ID) == 1) {
        fscanf(file, "%49s", donor_data -> name);
        fscanf(file, "%d", &donor_data->age);
        fscanf(file, "%d", &donor_data->weight);
        fscanf(file, "%d", &donor_data->height);
        fscanf(file, "%9s", donor_data->blood_type);
        fscanf(file, "%d", &donor_data->priority);
        fscanf(file, "%19s", donor_data->necessary_organ);
        donor_data->prox = NULL;
        if (*lista == NULL) {
            *lista = donor_data;
        }else {
            ultimo->prox = donor_data;
        }
        ultimo = donor_data;
        donor_data = malloc(sizeof(struct user_data_donor));
        if (donor_data == NULL) {
            break;
        }
    }
    free(donor_data);
    fclose(file);
}
void add_donor(struct user_data_donor **lista) {
    struct user_data_donor *novo = malloc(sizeof(struct user_data_donor));
    if (novo == NULL) {
        printf("Erro de alocacao de memoria.\n");
        return;
    }
    printf("\n--- Novo Cadastro de Doador ---\n");
    printf("ID: ");
    scanf("%d", &novo->ID);
    struct user_data_donor *atual = *lista;
    while (atual != NULL) {
        if (atual->ID == novo->ID) {
            printf("Esse ID de doador ja existe!\n");
            free(novo);
            return;
        }
        atual = atual->prox;
    }
    printf("Nome: ");
    scanf("%49s", novo->name);
    printf("Idade: ");
    scanf("%d", &novo->age);
    printf("Peso: ");
    scanf("%d", &novo->weight);
    printf("Altura: ");
    scanf("%d", &novo->height);
    printf("Tipo sanguineo: ");
    scanf("%9s", novo->blood_type);
    printf("Prioridade: ");
    scanf("%d", &novo->priority);
    printf("Orgao necessario: ");
    scanf("%19s", novo->necessary_organ);
    novo->prox = *lista;
    *lista = novo;
    printf("Doador cadastrado com sucesso!\n");
    save_donor_data(*lista);
}
void delete_donor(struct user_data_donor **lista) {
    int busca_id;
    printf("Digite o ID que voce quer excluir: ");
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
        *lista = atual->prox;
    }else {
        anterior->prox = atual->prox;
    }
    free(atual);
    printf("Doador excluido com sucesso!\n");
    save_donor_data(*lista);
}
void save_donor_data(struct user_data_donor *lista) {
    FILE *temp = fopen("data/temp_donor.txt", "w");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporario de doadores.\n");
        return;
    }
    struct user_data_donor *atual = lista;
    while (atual != NULL) {
        fprintf(temp, "%d\n", atual -> ID);
        fprintf(temp, "%s\n", atual -> name);
        fprintf(temp, "%d\n", atual -> age);
        fprintf(temp, "%d\n", atual -> weight);
        fprintf(temp, "%d\n", atual -> height);
        fprintf(temp, "%s\n", atual -> blood_type);
        fprintf(temp, "%d\n", atual -> priority);
        fprintf(temp, "%s\n", atual -> necessary_organ);
        atual = atual -> prox;
    }
    fclose(temp);
    remove("data/donor_data.txt");
    rename("data/temp_donor.txt", "data/donor_data.txt");
    printf("Dados de doadores salvos com sucesso!\n");
}
int select_donor() {
    int ID_donor;
    printf("Digite o ID do doador: ");
    scanf("%d", &ID_donor);
    struct user_data_donor donor;
    if (select_donor(ID_donor, &donor)) {
        printf("Doador encontrado!!\n");
        show_search_donor(ID_donor);
    }else {
        printf("ID de doador nao encontrado!!\n");
    }
    return ID_donor;
}
void show_search_donor(int ID) {
    struct user_data_donor donor;
    if (search_donor(ID, &donor)) {
        printf("Nome: %s\n", donor.name);
        printf("Idade: %d\n", donor.age);
        printf("Peso: %d\n", donor.weight);
        printf("Altura: %d\n", donor.height);
        printf("Tipo sanguineo: %s\n", donor.blood_type);
        printf("Prioridade: %d\n", donor.priority);
        printf("Orgao: %s\n", donor.necessary_organ);
    }
}
bool search_donor(int ID, struct user_data_donor *donor) {
    FILE *file = fopen("data/donor_data.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }
    int ID_user_donor;
    while ((fscanf(file, "ID: %d", &ID_user_donor)) == 1) {
        if (ID_user_donor == ID) {
            donor->ID = ID;
            fscanf(file, "%49s", donor->name);
            fscanf(file, "%d", &donor->age);
            fscanf(file, "%d", &donor->weight);
            fscanf(file, "%d", &donor->height);
            fscanf(file, "%9s", donor->blood_type);
            fscanf(file, "%d", &donor->priority);
            fscanf(file, "%19s", donor->necessary_organ);
            break;
        }else {
            fscanf(file, "%*49s\n%*d\n%*d\n%*d\n&*9s\n%*d\n%19s\n");
        }
    }
    fclose(file);
    return(ID_user_donor == ID);
}
void editar_cadastro_donor(struct user_data_donor *d) {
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
    while (escolha_modificacao != 1 && escolha_modificacao != 2 && escolha_modificacao != 3 &&
    escolha_modificacao != 4 && escolha_modificacao != 5 && escolha_modificacao != 6 && escolha_modificacao !=7) {
        printf("Opcao invalida! Digite novamente: ");
        scanf("%d", &escolha_modificacao);
    }
    switch (escolha_modificacao) {
        case 1: {
            int c;
            while ((c = getchar()) != '\n' && c != EOF){}
            printf("Nome(Alteracao): ");
            if (fgets(d->name, sizeof(d->name), stdin)) {
                d->name[strcspn(d->name, "\n")] = '\0';
            }
            break;
        }
        case 2:
            printf("Idade(Alteracao): ");
            scanf("%d", &d->age);
            break;
        case 3:
            printf("Peso(Alteracao): ");
            scanf("%d", &d->weight);
            break;
        case 4:
            printf("Altura(Alteracao): ");
            scanf("%d", &d->height);
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%9s", d->blood_type);
            break;
        case 6:
            printf("Orgao Necessario(Alteracao): ");
            scanf("%19s", &d->priority);
            break;
        case 7:
            printf("Prioridade(Alteracao): ");
            scanf("%d", &d->priority);
    }
    salvar_alteracao_dados_donor(d);
    printf("Alteracao de cadastro concluida com sucesso\n");
}
void salvar_alteracao_dados_donor(struct user_data_donor *atualizado) {
    struct user_data_donor doador;
    FILE *original = fopen("data/donor_data.txt", "r");
    FILE *temporario = fopen("data/donor_data.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, "ID: %d", &doador.ID) == 1) {
        fscanf(original, "%49s", doador.name);
        fscanf(original, "%d", &doador.age);
        fscanf(original, "%d", &doador.weight);
        fscanf(original, "%d", &doador.height);
        fscanf(original, "%9s", doador.blood_type);
        fscanf(original, "%d", &doador.priority);
        fscanf(original, "%19s", doador.necessary_organ);
        if (doador.ID == atualizado->ID) {
            fprintf(temporario, "ID: %d\n", atualizado->ID);
            fprintf(temporario, "%s\n", atualizado->name);
            fprintf(temporario, "%d\n", atualizado->age);
            fprintf(temporario, "%d\n", atualizado->weight);
            fprintf(temporario, "%d\n", atualizado->height);
            fprintf(temporario, "%s\n", atualizado->blood_type);
            fprintf(temporario, "%d\n", atualizado->priority);
            fprintf(temporario, "%s\n", atualizado->necessary_organ);
            encontrou = 1;
        }else{
            fprintf(temporario, "ID: %d\n", doador.ID);
            fprintf(temporario, "%s\n", doador.name);
            fprintf(temporario, "%d\n", doador.age);
            fprintf(temporario, "%d\n", doador.weight);
            fprintf(temporario, "%d\n", doador.height);
            fprintf(temporario, "%s\n", doador.blood_type);
            fprintf(temporario, "%d\n", doador.priority);
            fprintf(temporario, "%s\n", doador.necessary_organ);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("data/donor_data.txt");
        rename("data/donor_data.tmp", "data/donor_data.txt");
    }else {
        remove("data/donor_data.tmp");
    }
}
void save_patient_data(struct patient *lista) {
    FILE *temp = fopen("data/temp_patient.txt", "w");
    if (temp == NULL){
        printf("Erro ao criar arquivo temporario de pacientes.\n");
        return;
    }
    struct patient *atual = lista;
    while (atual != NULL) {
        fprintf(temp, "%d", atual->ID_patient_search);
        fprintf(temp, "%s", atual->name_patient);
        fprintf(temp, "%d", atual->age_patient);
        fprintf(temp, "%d", atual->weight_patient);
        fprintf(temp, "%d", atual->height_patient);
        fprintf(temp, "%s", atual->blood_type_patient);
        fprintf(temp, "%d", atual->priority_patient);
        fprintf(temp, "%s", atual->necessary_organ_patient);
        atual = atual->prox;
    }
    fclose(temp);
    remove("data/patient_data.txt");
    rename("data/temp_patient.txt", "data/patient_data.txt");
    printf("Dados de pacientes salvos com sucesso!\n");
}
void receive_patient_data(struct patient **lista) {
    FILE*file = fopen("data/patient_data.txt", "r");
    *lista = NULL;
    struct patient *ultimo = NULL;
    if (file == NULL) {
        printf("Arquivo de pacientes nao encontrado.\n");
        return;
    }
    struct patient *patient_data = malloc(sizeof(struct patient));
    if (patient_data == NULL) {
        fclose(file);
        return;
    }
    while (fscanf(file, "%d", &patient_data->ID_patient_search) == 1) {
        fscanf(file, "%49s", patient_data->name_patient);
        fscanf(file, "%d", &patient_data->age_patient);
        fscanf(file, "%d", &patient_data->weight_patient);
        fscanf(file, "%d", &patient_data->height_patient);
        fscanf(file, "%9s", patient_data->blood_type_patient);
        fscanf(file, "%d", &patient_data->priority_patient);
        fscanf(file, "%19s", patient_data->necessary_organ_patient);
        patient_data->prox = NULL;
        if (*lista == NULL) {
            *lista = patient_data;
        }else {
            ultimo->prox = patient_data;
        }
        ultimo = patient_data;
        patient_data = malloc(sizeof(struct patient));
        if (patient_data == NULL) {
            break;
        }
    }
    free(patient_data);
    fclose(file);
}
void add_patient(struct patient **lista) {
    struct patient *novo = malloc(sizeof(struct patient));
    if (novo == NULL) {
        printf("Erro de alocacao de memoria.\n");
        return;
    }
    printf("\n--- Novo Cadastro de Paciente ---\n");
    printf("ID: ");
    scanf("%d", &novo->ID_patient_search);
    struct patient *atual = *lista;
    while (atual != NULL) {
        if (atual->ID_patient_search == novo->ID_patient_search) {
            printf("Esse ID de paciente ja existe.\n");
            free(novo);
            return;
        }
        atual = atual->prox;
    }
    printf("Nome: ");
    scanf("%49s", novo->name_patient);
    printf("Idade: ");
    scanf("%d", &novo->age_patient);
    printf("Peso: ");
    scanf("%d", &novo->weight_patient);
    printf("Altura: ");
    scanf("%d", &novo->height_patient);
    printf("Tipo sanguineo: ");
    scanf("%9s", novo->blood_type_patient);
    printf("Prioridade: ");
    scanf("%d", &novo->priority_patient);
    printf("Orgao necessario: ");
    scanf("%19s", novo->necessary_organ_patient);
    novo->prox = *lista;
    *lista = novo;
    printf("Paciente cadastrado com sucesso");
    save_patient_data(*lista);
}
void delete_patient(struct patient **lista) {
    int busca_id;
    printf("Digite o ID do paciente que voce excluir.\n");
    scanf("%d", &busca_id);
    struct patient *atual = *lista;
    struct patient *anterior = NULL;
    while (atual != NULL && atual->ID_patient_search != busca_id) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        printf("Paciente nao encontrado.\n");
        return;
    }
    if (anterior == NULL) {
        *lista = atual->prox;
    }else {
        anterior->prox = atual->prox;
    }
    free(atual);
    printf("Paciente excluido com sucesso.\n");
    save_patient_data(*lista);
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
void salvar_alteracao_dados(struct patient *atualizado){// salva as alteracoes de dados realizados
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