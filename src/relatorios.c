//
// Created by uliss on 11/30/26.
//
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../headers/users_functions.h"
#include "../headers/relatorios.h"
void calcular_media(void) {
    FILE *arq_doadores = fopen("data/donor_data.txt", "r");
    int total_doadores = 0;
    int soma_idade_d = 0, soma_peso_d = 0, soma_altura_d = 0;
    if (arq_doadores != NULL) {
        struct user_data_donor d;
        while (fscanf(arq_doadores, " ID: %d", &d.ID) == 1) {
            fscanf(arq_doadores, " %49[^\n]", d.name);
            fscanf(arq_doadores, "%d", &d.age);
            fscanf(arq_doadores, "%d", &d.weight);
            fscanf(arq_doadores, "%d", &d.height);
            fscanf(arq_doadores, "%9s", d.blood_type);
            fscanf(arq_doadores, "%d", &d.priority);
            fscanf(arq_doadores, "%19s", d.necessary_organ);
            fscanf(arq_doadores, "%19s", d.donor_availability);
            soma_idade_d = soma_idade_d + d.age;
            soma_peso_d = soma_peso_d + d.weight;
            soma_altura_d = soma_altura_d + d.height;
            total_doadores++;
        }
        fclose(arq_doadores);
    }
   FILE *arq_pacientes = fopen("data/patient_data.txt", "r");
   int total_pacientes = 0;
   int soma_idade_p = 0, soma_peso_p = 0, soma_altura_p = 0;
   if (arq_pacientes != NULL) {
       struct patient p;
       while (fscanf(arq_pacientes, " ID: %d", &p.ID_patient_search) == 1) {
           fscanf(arq_pacientes, " %49[^\n]", p.name_patient);
           fscanf(arq_pacientes, "%d", &p.age_patient);
           fscanf(arq_pacientes, "%d", &p.weight_patient);
           fscanf(arq_pacientes, "%d", &p.height_patient);
           fscanf(arq_pacientes, "%9s", p.blood_type_patient);
           fscanf(arq_pacientes, "%d", &p.priority_patient);
           fscanf(arq_pacientes, "%19s", p.necessary_organ_patient);
           fscanf(arq_pacientes, "%19s", p.patient_availability);
           soma_idade_p = soma_idade_p + p.age_patient;
           soma_peso_p = soma_peso_p + p.weight_patient;
           soma_altura_p = soma_altura_p + p.height_patient;
           total_pacientes++;
       }
       fclose(arq_pacientes);
   }
   FILE *relatorio = fopen("data/relatorios.txt", "a");//homemsexual
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    float media_idade_d = 0;
    float media_peso_d = 0;
    float media_altura_d = 0;

    fprintf(relatorio, "\n=== RELATORIO DE MEDIAS ===\n\n");
    fprintf(relatorio, "--- Doadores (Total: %d) ---\n", total_doadores);
    if (total_doadores > 0) {
        media_idade_d = (float)soma_idade_d / total_doadores;
        media_peso_d = (float)soma_peso_d / total_doadores;
        media_altura_d = (float)soma_altura_d / total_doadores;
        printf("Media de idade dos doadores: %.2f\n", media_idade_d);
        printf("Media de peso dos doadores: %.2f\n", media_peso_d);
        printf("Media de altura dos doadores: %.2f\n", media_altura_d);
        fprintf(relatorio, "Media de idade: %.2f\n", media_idade_d);
        fprintf(relatorio, "Media de peso: %.2f\n", media_peso_d);
        fprintf(relatorio, "Media de altura: %.2f\n", media_altura_d);
    }else {
        fprintf(relatorio, "Nenhum doador cadastrado para calcular media.\n");
    }
    float media_idade_p = 0;
    float media_peso_p = 0;
    float media_altura_p = 0;
    fprintf(relatorio, "\n--- Pacientes (Total: %d) ---\n", total_pacientes);
    if (total_pacientes > 0) {
        media_idade_p = (float)soma_idade_p / total_pacientes;
        media_peso_p = (float)soma_peso_p / total_pacientes;
        media_altura_p = (float)soma_altura_p / total_pacientes;
        printf("Media de idade dos pacientes: %.2f\n", media_idade_p);
        printf("Media de peso dos pacientes: %.2f\n", media_peso_p);
        printf("Media de altura dos pacientes: %.2f\n", media_altura_p);
        fprintf(relatorio, "Media de idade: %.2f\n", media_idade_p);
        fprintf(relatorio, "Media de peso: %.2f\n", media_peso_p);
        fprintf(relatorio, "Media de altura: %.2f\n", media_altura_p);
    }else {
        fprintf(relatorio, "Nenhum paciente cadastrado para calcular media.\n");
    }
    fclose(relatorio);
    printf("Medias adicionadas com sucesso!\n");
}
void doadores_por_orgao() {
    FILE *arq_doadores = fopen("data/donor_data.txt", "r");
    FILE *relatorio = fopen("data/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        if (arq_doadores != NULL) {
            fclose(arq_doadores);
        }
        return;
    }
    fprintf(relatorio, "\n=== TOTAL DE DOADORES POR ORGAO ===\n\n");
    if (arq_doadores == NULL) {
        fprintf(relatorio, "Nenhum doador cadastrado.\n");
        fclose(relatorio);
        return;
    }
    char orgaos [100][20];
    int contagens[100] = {0};
    int qtd_orgaos = 0;
    int total_doadores = 0;
    struct user_data_donor d;
    while (fscanf(arq_doadores, " ID: %d", &d.ID) == 1) {
        fscanf(arq_doadores, " %49[^\n]", d.name);
        fscanf(arq_doadores, "%d", &d.age);
        fscanf(arq_doadores, "%d", &d.weight);
        fscanf(arq_doadores, "%d", &d.height);
        fscanf(arq_doadores, "%9s", d.blood_type);
        fscanf(arq_doadores, "%d", &d.priority);
        fscanf(arq_doadores, "%19s", d.necessary_organ);
        fscanf(arq_doadores, "%19s", d.donor_availability);
        int indice = -1;
        for (int i = 0; i<qtd_orgaos; i++) {
            if (strcmp(orgaos[i], d.necessary_organ) == 0) {
                indice = i;
                break;
            }
        }
        if (indice != -1) {
            contagens[indice]++;
        }else if (qtd_orgaos < 100) {
            strcpy(orgaos[qtd_orgaos], d.necessary_organ);
            contagens[qtd_orgaos] = 1;
            qtd_orgaos++;
        }
        total_doadores++;
    }
    printf("A quatidade de orgaos e: %d\n", qtd_orgaos);
    printf("A quantidade total de doadores e: %d\n", total_doadores);
    fclose(arq_doadores);
    if (total_doadores > 0) {
        for (int i = 0; i<qtd_orgaos; i++) {
            fprintf(relatorio, "%s: %d\n", orgaos[i], contagens[i]);
        }
        fprintf(relatorio, "\nTotal de doadores: %d\n", total_doadores);
    }else {
        fprintf(relatorio, "Nenhum doador cadastrado.\n");
    }
    fclose(relatorio);
    printf("Relatorio por orgao gerado.\n");
}
void gerar_relatorios() {
    calcular_media();
    doadores_por_orgao();
}