//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#define TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#include <stdio.h>
static inline bool autenticator_user_admin(const char *path, int id, int password);
static inline bool autenticator_user_patient(const char *path_p, int id, int password);
void login_functions_administrator(); // autenticacao de login do administrador
void login_functions_users();
#endif //TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H