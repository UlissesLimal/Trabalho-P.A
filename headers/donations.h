//
// Created by vini on 14/11/2026.
//

#ifndef TRABALHO_PA_DONATIONS_H
#define TRABALHO_PA_DONATIONS_H
#include <stdio.h>
#include <stddef.h>
#include <time.h>
#include "users_functions.h"
 /*preciso incluir os dados dos pacientes e dos doadores
 so que eu quero que vcs verifiquem pra ter certeza se ta tudo certo ai
*/
struct donation{ //lista de dados para a doação
    int donation_ID;
    char necessary_organ_patient[20];
    char Donor_availability[20];
    char Patient_availability[20];
};
int verify_Compatibility(char blood_type[], char blood_type_patient[]);
int verifyAvailability(char Donor_Availability[], char Patient_Availability[]);
void order_Donation_queue();
void make_Donation();
void show_Donation_history(struct patient);

#endif //TRABALHO_PA_DONATIONS_H