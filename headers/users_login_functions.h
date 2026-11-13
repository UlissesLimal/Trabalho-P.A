//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#define TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#include <stdio.h>
#include <stdbool.h>
bool autenticator_user_admin(const char *path, int id, int password); // autenticacao de login admin
bool autenticator_user_patient(const char *path_p, int id, int password); // autenticacao de login user
void login_functions_administrator(); // painel e funcao de login do administrador
void login_functions_users();// painel e funcao de login do usuario
#endif //TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H