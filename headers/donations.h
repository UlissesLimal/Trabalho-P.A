//
// Created by vini on 14/11/2026.
//

#ifndef TRABALHO_PA_DONATIONS_H
#define TRABALHO_PA_DONATIONS_H
#include <stdio.h>
#include <stddef.h>
#include <time.h>
#include "users_functions.h"
//  /*preciso incluir os dados dos pacientes e dos doadores
//  so que eu quero que vcs verifiquem pra ter certeza se ta tudo certo ai
// */
struct donation{ //lista de dados para a doação
    int donation_ID;
    char necessary_organ_patient[20];
    char Donor_availability[20];
    char Patient_availability[20];
    TipoOrgao orgao_enum;
    int arrival_order;
    struct donation *prox;

    typedef enum {
        DOACAO_SUCESSO = 1,
        DOACAO_ERRO_ARGUMENTOS = -1,
        DOACAO_STATUS_INVALIDO = -2,
        DOACAO_INDISPONIVEL = -3,
        DOACAO_ERRO_TIPO_SANGUINEO = -4,
        DOACAO_SANGUE_INCOMPATIVEL = -5,
        DOACAO_ERRO_ORGAO = -6,
        DOACAO_ORGAO_INCOMPATIVEL = -7,
        DOACAO_ERRO_REGISTRO = -8
    } ResultadoDoacao;
};
int verify_Organ(struct patient *patient, struct user_data_donor *donor);
int register_Donation(struct patient *patient, struct user_data_donor *donor);
int verify_Compatibility(char blood_type[], char blood_type_patient[]);
int verify_Availability(char Donor_Availability[], char Patient_Availability[]);
int verify_Donation(struct patient *patient, struct user_data_donor *donor);
void consultAvailability(struct patient *patient, struct user_data_donor *donor);
int show_Priority(struct patient *patient);
int verify_Priority(struct patient *patient);
void order_Donation_queue();
ResultadoDoacao make_Donation(struct patient *patient, struct user_data_donor *donor);
void show_Donation_history(struct patient);

#endif //TRABALHO_PA_DONATIONS_H