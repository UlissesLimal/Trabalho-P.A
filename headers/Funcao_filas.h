//
// Criado por uliss em 10/11/26.
//

#ifndef TRABALHO_PA_FUNCAO_FILAS_H
#define TRABALHO_PA_FUNCAO_FILAS_H
#include "funcoes_usuarios.h"
void inicializar_filas(struct paciente *filas[]);
void carregar_filas(struct paciente *filas[]);
void inserir_ordenado(struct paciente *filas[], TipoOrgao orgao, struct paciente *novo_paciente);
void salvar_filas(struct paciente *filas[]);
void pesquisar_posicao(struct paciente *filas[],int id_usuario);// posicao, prioridade, orgao
void imprimir_todos_pacientes(struct paciente *filas[]);
void imprimir_fila_por_orgao( struct paciente *filas[], TipoOrgao orgao);
void listar_usuarios_ordem_alfabetica();
void listar_usuarios_codigo();
#endif //TRABALHO_PA_FUNCAO_FILAS_H
