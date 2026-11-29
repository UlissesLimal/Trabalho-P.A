#include <stdio.h>
#include <stdlib.h>
#include <string.h>//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include "../headers/painel.h"
typedef enum {
    CORACAO = 0,
    RIM = 1,
    FIGADO = 2,
    PULMAO = 3,
    CORNEA = 4,
    TOTAL_ORGAOS
} TipoOrgao;
int main(){
    painel_login();
    return 0;
}