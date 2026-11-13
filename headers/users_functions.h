//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_FUNCTIONS_H
#define TRABALHO_PA_USERS_FUNCTIONS_H
#include <stdio.h>
#include <stdbool.h>
struct user_data_donor* receive_donor_data();// le e armazena os dados dos pacientes e doadores
struct patient; // armazena os dados do paciente a qual foi realizada a busca
void show_search_patient(int ID);
void select_patient(); // Busca pelo ID as informcaoes do paciente ou doador
bool search_patient(int ID, struct patient *patient); // Verifica se o paciente esta cadastrado
#endif //TRABALHO_PA_USERS_FUNCTIONS_H