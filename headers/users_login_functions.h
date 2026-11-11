//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#define TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H
#include <stdio.h>
static inline bool autenticator_user_admin(const char *path, int id, int password) {
    FILE *file = fopen(path, "r");

    if (file == NULL) { //se o arquivo nao abrir
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }
    int id_archive;
    int password_archive;

    while ((fscanf(file, " ID: %d\n SENHA: %d", &id_archive, &password_archive)) == 2) { //procura pelo id e senha correspondente inserida se existi
        if (id_archive == id && password_archive == password) {
            break;
        }
    }
    fclose(file);
    return (id_archive == id && password_archive == password);
}
static inline bool autenticator_user_patient(const char *path_p, int id, int password) {
    //autenticacao de login do paciente
    FILE *file = fopen(path_p, "r");

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo. \n");
        return false;
    }

    int id_archive_patient;
    int password_archive_patient;

    while ((fscanf(file, " ID: %d\n SENHA: %d", &id_archive_patient, &password_archive_patient)) == 2) {
        if (id_archive_patient == id && password_archive_patient == password) {
            break;
        }
    }
    fclose(file);
    return (id_archive_patient == id && password_archive_patient == password);
}
static inline void login_functions_administrator() { // autenticacao de login do administrador
    int id_user_administrator;
    int password_user_administrator;
    int count = 0;
    printf("============ Login ============\n");
    printf("        (ADMINISTRADOR)\n");
    printf("ID: ");
    scanf("%d", &id_user_administrator);
    printf("SENHA(apenas numero): ");
    scanf("%d", &password_user_administrator);
    if (autenticator_user_admin("users_login_administrator.txt", id_user_administrator, password_user_administrator)) {
        printf("Login realizado com sucesso");
    }else {
        printf("ID ou Senha incorreto!!!\n");
        count = 1 + count;
        while (count != 0) {
            printf("Digite um ID e Senha Valido:\n");
            printf("ID: ");
            scanf("%d", &id_user_administrator);
            printf("SENHA(apenas numero): ");
            scanf("%d", &password_user_administrator);
            if (autenticator_user_admin("users_login_administrator.txt", id_user_administrator, password_user_administrator)) {
                //retorna se o login e verdadeiro portanto entra na pagina ou e falso
                printf("Login realizado com sucesso");
                count = 0;
            } else {
                continue;
            }
        }
    }
}
static inline void login_functions_users() {
    int id_user_patient;
    int password_user_patient;
    int count = 0;
    printf("============ Login ============\n");
    printf("          (Paciente)\n");
    printf("ID: ");
    scanf("%d", &id_user_patient);
    printf("SENHA(apenas numero): ");
    scanf("%d", &password_user_patient);
    if (autenticator_user_patient("users_login.txt", id_user_patient, password_user_patient)) {
        printf("Login realizado com sucesso");
    } else {
        printf("ID ou senha incorreto!!!");
        count = 1 + count;
        while (count != 0) {
            printf("Digite um ID e Senha valido: ");
            printf("ID: ");
            scanf("%d", &id_user_patient);
            printf("SENHA(apenas numeros): ");
            scanf("%d", &password_user_patient);
            if (autenticator_user_patient("users_login.txt", id_user_patient, password_user_patient)) {
                printf("Login realizado com sucessor");
                count = 0;
            }else {
                continue;
            }
        }
    }
}
#endif //TRABALHO_PA_USERS_LOGIN_FUNCTIONS_H