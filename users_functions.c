//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "headers/users_functions.h"
struct user_data_donor{ //Lista de dados do doador
    int ID;
    char name[50];
    int age;
    int weight;
    int height;
    char blood_type[10];
    int priority;
    char necessary_organ[20];
    struct user_data_donor *prox;
};
struct patient {// recebe os dados do paciente buscado
    int ID_patient_search;
    char name_patient[50];
    int age_patient;
    int weight_patient;
    int height_patient;
    char blood_type_patient[10];
    int priority_patient;
    char necessary_organ_patient[20];
};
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
};
void select_patient() { // Recebe o ID do paciente para busca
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
    FILE *file= fopen("patient_data.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return NULL;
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
