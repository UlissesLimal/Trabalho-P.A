// Created by Mateus on 11/29/26.

#ifndef TRABALHO_PA_FILA_DONATIONS_H
#define TRABALHO_PA_FILA_DONATIONS_H

#include "users_functions.h"
#include "donations.h"

void inserir_doacao_chegada(struct donation *filas_doacoes[], TipoOrgao orgao, struct donation *nova_doacao, int *contador_chegada);

#endif // TRABALHO_PA_FILA_DONATIONS_H