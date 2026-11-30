// Insere uma nova doacao no final da fila correspondente ao 'orgao' (ordem de chegada )
// filas_doacoes: vetor de filas, uma posicao por orgao (0 a TOTAL_ORGAOS - 1)
// orgao: indice/enum do orgao da doacao
// nova_doacao: ponteiro para o no da doacao que sera inserido
// contador_chegada: ponteiro para o contador geral que define a ordem de chegada (1, 2, 3...)
#include <stdio.h>
#include <stdlib.h>
#include "donations.h"
#include "fila_donations.h"
#include "users_functions.h"
void inserir_doacao_chegada(struct donation *filas_doacoes[], TipoOrgao orgao, struct donation *nova_doacao, int *contador_chegada) {
       // Garante que o no existe e que 'orgao' esta dentro dos limites validos do vetor de filas
       if (nova_doacao == NULL || orgao < 0 || orgao >= TOTAL_ORGAOS) {
           return;
       }

       // Registra o orgao tipado dentro do proprio no da doacao
       nova_doacao->orgao_enum = orgao;

       // Incrementa o contador geral e grava o numero de chegada nessa doacao
       nova_doacao->arrival_order = ++(*contador_chegada);

       // Como o no entrara no fim da fila, ele ainda nao aponta para nenhum proximo elemento
      nova_doacao->prox = NULL;

       // Ponteiro duplo para a cabeca da fila do orgao escolhido (permite alterar o primeiro no se estiver vazia)
       struct donation **inicio_fila = &filas_doacoes[orgao];

       // Se a fila desse orgao estiver vazia, a nova doacao vira a primeira da fila
       if (*inicio_fila == NULL) {
           *inicio_fila = nova_doacao;
           return;
        }

       // Ponteiro auxiliar para percorrer a fila do orgao a partir do inicio
       struct donation *atual = *inicio_fila;

       // Avanca ate encontrar o ultimo no da fila (aquele cujo 'prox' e NULL)
       while (atual->prox != NULL) {
           atual = atual->prox;
       }

       // Encadeia a nova doacao apos o ultimo no, preservando a ordem de chegada
       atual->prox = nova_doacao;
   }

