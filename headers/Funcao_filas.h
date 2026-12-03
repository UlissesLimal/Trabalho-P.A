//
// Criado por uliss em 10/11/26.
//

#ifndef TRABALHO_PA_FUNCAO_FILAS_H
#define TRABALHO_PA_FUNCAO_FILAS_H
#include "funcoes_usuarios.h"
void inicializar_filas(struct paciente *filas[]);//inicializa as filas como null
void carregar_filas(struct paciente *filas[]);//carrega as filas salvas no arquivo
void liberar_filas(struct paciente *filas[]);
void inserir_ordenado(struct paciente *filas[], TipoOrgao orgao, struct paciente *novo_paciente);//ordena por prioridade, entradas(ponteiro apontado para uma fila de ponteiros,nuemro que representa o orgao,poeeiro da struct do novo pacientnt)
void salvar_filas(struct paciente *filas[]);//salva as filas no arquivo txt
void pesquisar_posicao(struct paciente *filas[],int id_usuario);// posicao, prioridade, orgao
void imprimir_todos_pacientes(struct paciente *filas[]);//printa ftodos aos pacietne s entes de todas a ssaas filas
void imprimir_fila_por_orgao( struct paciente *filas[], TipoOrgao orgao);// printa os pacientes printa os paicientes da fi
void listar_usuarios_ordem_alfabetica();
void listar_usuarios_codigo();
#endif //TRABALHO_PA_FUNCAO_FILAS_H
