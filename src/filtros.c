//
// Created by Enzo on 12/1/26.
//
#include <stdio.h>
#include <string.h>
#include "../headers/users_functions.h"
#include "../headers/filtros.h"

#include "donations.h"

void filtrar_por_tipo_sanguineo() {
    char sangue_busca[10];
    printf("Digite o tipo sanguineo: \n");
   if (scanf(" %9s", sangue_busca) !=1) {
       printf("Erro ao ler tipo sanguineo!\n");
       return;
   }
    if (!valid_Blood_Type(sangue_busca) !=1) {
        printf("Tipo sabguineo nao valido!");
        return;
    }
    //------RECEPTORES------
    FILE *arq_pac = fopen("data/patient_data.txt", "r");
    struct patient p;
    int achou_pac = 0;
    printf("\n=== RECEPTORES (%s) ===\n", sangue_busca);
    if (arq_pac != NULL) {
        while (fscanf(arq_pac, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s",
            &p.ID_patient_search, p.name_patient, &p.age_patient, &p.weight_patient,
            &p.height_patient, p.blood_type_patient, &p.priority_patient, p.necessary_organ_patient,
            p.patient_availability) == 9) {
            if (strcmp(p.blood_type_patient, sangue_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Prioridade: %d | Orgao: %s | Status: %s\n",
                    p.ID_patient_search, p.name_patient, p.blood_type_patient, p.priority_patient, p.necessary_organ_patient,
                    p.patient_availability);
                achou_pac++;
            }
            }
        fclose(arq_pac);
    }
    if (achou_pac == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
    //--------DOADORES---------
    FILE *arq_don = fopen("data/donor_data.txt", "r");
    int id_d, idade_d, peso_d, altura_d, prioridade_d;
    char nome_d[50], sangue_d[10], orgao_d[20], status_d[20];
    int achou_don = 0;
    printf("\n=== DOADORES (%s) ===\n", sangue_busca);
    if (arq_don != NULL) {
        while (fscanf(arq_don, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s", &id_d,
            nome_d, &idade_d, &peso_d, &altura_d, sangue_d, &prioridade_d, orgao_d, status_d) == 9) {
            if (strcmp(sangue_d, sangue_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Orgao: %s | Status: %s\n", id_d, nome_d, sangue_d, orgao_d, status_d);
                achou_don++;
            }
            }
        fclose(arq_don);
    }
    if (achou_don == 0) {
        printf("Nenhum doador encontrado.\n");
    }
}
void filtrar_por_status() {
    char status_busca[20];
    printf("Digite o status (Disponivel/Indisponivel): \n");
    if (scanf(" %19s", status_busca) != 1) {
        printf("Erro ao ler o status!\n");
        return;
    }
    if (strcmp(status_busca, "Disponivel") != 0 &&
        strcmp(status_busca, "Indisponivel") != 0 ) {
        printf("Status invalido! Digite Disponivel ou Indisponivel\n");
        return;
    }
    //RECEPTORES
    FILE *arq_pac = fopen("data/patient_data.txt", "r");
    struct patient p;
    int achou_pac = 0;
    printf("\n=== RECEPTORES COM STATUS (%s) ===\n", status_busca);
    if (arq_pac != NULL) {
        while (fscanf(arq_pac, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
            &p.ID_patient_search, p.name_patient, &p.age_patient, &p.weight_patient,
            &p.height_patient, p.blood_type_patient, &p.priority_patient, p.necessary_organ_patient,
            p.patient_availability) == 9) {
            if (strcmp(p.patient_availability, status_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Prioridade: %d | Orgao: %s | Status: %s\n",
                    p.ID_patient_search, p.name_patient, p.blood_type_patient, p.priority_patient, p.necessary_organ_patient,
                    p.patient_availability);
                achou_pac++;
            }
        }
        fclose(arq_pac);
    }
    if (achou_pac == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
    FILE *arq_don = fopen("data/donor_data.txt", "r");
    int id_d, idade_d, peso_d, altura_d, prioridade_d;
    char nome_d[50], sangue_d[10], orgao_d[20], status_d[20];
    int achou_don = 0;
    printf("\n=== DOADORES COM STATUS (%s) ===\n", status_busca);
    if (arq_don != NULL) {
        while (fscanf(arq_don, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s", &id_d,
            nome_d, &idade_d, &peso_d, &altura_d, sangue_d, &prioridade_d, orgao_d, status_d) == 9) {
            if (strcmp(status_d, status_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Orgao: %s | Status: %s\n", id_d, nome_d, sangue_d, orgao_d, status_d);
                achou_don++;
            }
        }
        fclose(arq_don);
    }
    if (achou_don == 0) {
        printf("Nenhum doador encontrado.\n");
    }
}

