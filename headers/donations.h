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
struct donation {//lista de dados para a doação
    int donation_ID;
    int donor_ID;
    int patient_ID;
    time_t donation_date;
    char donated_organ[20];
    TipoOrgao orgao_enum;
    int arrival_order;
    struct donation *prox;
};
typedef enum {
    DONATION_SUCCESS = 1,
    DONATION_ERROR_ARGUMENTS = -1,
    DONATION_INVALID_STATUS = -2,
    DONATION_UNAVAILABLE = -3,
    DONATION_ERROR_BLOOD_TYPE = -4,
    DONATION_INCOMPATIBLE_BLOOD = -5,
    DONATION_ERROR_ORGAN = -6,
    DONATION_INCOMPATIBLE_ORGAN = -7,
    DONATION_ERROR_REGISTRATION = -8,
    DONATION_ALREADY_REGISTERED = -9
} Result_Donation;
int verify_Organ(struct patient *patient, struct user_data_donor *donor);
int register_Donation(struct patient *patient, struct user_data_donor *donor);
int verify_Compatibility(struct patient *patient, struct user_data_donor *donor);
int consult_Compatibility(struct patient *patient, struct user_data_donor *donor);//consultar compatibilidade no painel
int valid_Blood_Type(const char *type);
int verify_Availability(struct patient *patient, struct user_data_donor *donor);
int verify_Donation(struct patient *patient, struct user_data_donor *donor);//retornar a verificação de compatibilidade
void consult_Availability(struct patient *patient, struct user_data_donor *donor);
int find_Compatible_Patient(struct user_data_donor *donor, struct patient *patient );
Result_Donation make_Donation(struct patient *patient, struct user_data_donor *donor);
void show_Result_Donation(Result_Donation result);
int load_Donation_history(struct donation **history);
int donation_already_registered(struct user_data_donor *donor);
#endif //TRABALHO_PA_DONATIONS_H