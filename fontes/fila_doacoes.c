// Insere uma nova doacao no final da fila correspondente ao 'orgao' (ordem de chegada )
// filas_doacoes: vetor de filas, uma posicao por orgao (0 a TOTAL_ORGAOS - 1)
// orgao: indice/enum do orgao da doacao
// nova_doacao: ponteiro para o no da doacao que sera inserido
// contador_chegada: ponteiro para o contador geral que define a ordem de chegada (1, 2, 3...)
#include <stdio.h>
#include <stdlib.h>
#include "fila_doacoes.h"
//que Deus abençoe esse codigo
void inserir_doacao_chegada(struct doacao *filas_doacoes[], TipoOrgao orgao, struct doacao *nova_doacao, int *contador_chegada) {
       // Garante que o no existe e que 'orgao' esta dentro dos limites validos do vetor de filas
       if (nova_doacao == NULL || orgao < 0 || orgao >= TOTAL_ORGAOS) {
           return;
       }
       nova_doacao->tipo_orgao = orgao;// Registra o orgao tipado dentro do proprio no da doacao
       nova_doacao->ordem_chegada = ++(*contador_chegada);  // Incrementa o contador geral e grava o numero de chegada nessa doacao
       nova_doacao->prox = NULL;// Como o no entrara no fim da fila, ele ainda nao aponta para nenhum proximo elemento
       struct doacao **inicio_fila = &filas_doacoes[orgao];// Ponteiro duplo para a cabeca da fila do orgao escolhido (permite alterar o primeiro no se estiver vazia)
       if (*inicio_fila == NULL) {       // Se a fila desse orgao estiver vazia, a nova doacao vira a primeira da fila
           *inicio_fila = nova_doacao;
           return;
        }
       struct doacao *atual = *inicio_fila;// Ponteiro auxiliar para percorrer a fila do orgao a partir do inicio
       while (atual->prox != NULL) {       // Avanca ate encontrar o ultimo no da fila (aquele cujo 'prox' e NULL)
           atual = atual->prox;
       }
       atual->prox = nova_doacao;       // Encadeia a nova doacao apos o ultimo no, preservando a ordem de chegada
   }

