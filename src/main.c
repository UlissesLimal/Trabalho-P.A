#include <stdio.h>
#include <stdlib.h>
#include <string.h>//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include "../headers/painel.h"
#include "../headers/Funcao_filas.h"
#include "Funcao_filas.h"
int main(){
    struct patient *filas[TOTAL_ORGAOS] = {NULL};
    carregar_filas(filas);
    struct patient *filas_de_transplante[TOTAL_ORGAOS] = {NULL};
    painel_login();
    return 0;
}