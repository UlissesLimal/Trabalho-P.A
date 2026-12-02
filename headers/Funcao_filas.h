//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_FUNCAO_FILAS_H
#define TRABALHO_PA_FUNCAO_FILAS_H
#include "users_functions.h"
void inicializar_filas(struct patient *filas[]);
void carregar_filas(struct patient *filas[]);
void inserir_ordenado(struct patient *filas[], TipoOrgao orgao, struct patient *novo_paciente);
void salvar_filas(struct patient *filas[]);
void pesquisar_posicao(struct patient *filas[],int id_usuario);// posicao, prioridade, orgao
void imprimir_todos_pacientes(struct patient *filas[]);
void imprimir_fila_por_orgao( struct patient *filas[], TipoOrgao orgao);
void listar_usuarios_ordem_alfabetica();
void listar_usuarios_codigo();
#endif //TRABALHO_PA_FUNCAO_FILAS_H
