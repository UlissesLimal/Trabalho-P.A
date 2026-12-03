//
// Criado por vini em 14/11/2026.
//

#ifndef TRABALHO_PA_DOACOES_H
#define TRABALHO_PA_DOACOES_H
#include <stdio.h>
#include <stddef.h>
#include <time.h>
#include "funcoes_usuarios.h"
//  /*preciso incluir os dados dos pacientes e dos doadores
//  so que eu quero que vcs verifiquem pra ter certeza se ta tudo certo ai
// */
struct doacao {//lista de dados para a doação
    int id_doacao;
    int id_doador;
    int id_paciente;
    time_t data_doacao;
    char orgao_doado[20];
    TipoOrgao tipo_orgao;
    int ordem_chegada;
    struct doacao *prox;
};
typedef enum {
    DOACAO_SUCESSO = 1,
    DOACAO_ERRO_ARGUMENTOS = -1,
    DOACAO_SITUACAO_INVALIDA = -2,
    DOACAO_INDISPONIVEL = -3,
    DOACAO_ERRO_TIPO_SANGUINEO = -4,
    DOACAO_SANGUE_INCOMPATIVEL = -5,
    DOACAO_ERRO_ORGAO = -6,
    DOACAO_ORGAO_INCOMPATIVEL = -7,
    DOACAO_ERRO_REGISTRO = -8,
    DOACAO_JA_REGISTRADA = -9
} ResultadoDoacao;//retornar diferentes casos para a verificação da doação
int verificar_orgao(struct paciente *paciente, struct dados_doador *doador);//verificar se o órgão é o mesmo
int registrar_doacao(struct paciente *paciente, struct dados_doador *doador);//registrar doação
int verificar_compatibilidade(struct paciente *paciente, struct dados_doador *doador);//verificar comapatibilidade sanguínea
int consultar_compatibilidade(struct paciente *paciente, struct dados_doador *doador);//consultar compatibilidade no painel
int validar_tipo_sanguineo(const char *tipo);//verificar se o tipo sanguíneo existe e respeita o sistema ABO e Rh  -> primeira coisa
int verificar_disponibilidade(struct paciente *paciente, struct dados_doador *doador);//verifica a disponibilidade
int verificar_doacao(struct paciente *paciente, struct dados_doador *doador);//retornar a verificação de compatibilidade -> retorna o verificar disponibilidade
void consultar_disponibilidade(struct paciente *paciente, struct dados_doador *doador);//possibilita a consulta da disponibilidade no painel
int encontrar_paciente_compativel(struct dados_doador *doador, struct paciente *paciente );//encontrar paciente compativel com doador sem precisar da digitação manual do ID do paciente
ResultadoDoacao realizar_doacao(struct paciente *paciente, struct dados_doador *doador);//definir cada retorno para cada erro na doação ou retornar sucesso e atualizar o status do paciente e usuario após a doação
void exibir_resultado_doacao(ResultadoDoacao resultado);//imprimir o motivo do erro de cada caso ou o sucesso para a doação
int carregar_historico_doacoes(struct doacao **historico);//armazenar os dados da doação e ser chamada no painel para poder imprimir
int doacao_ja_registrada(struct dados_doador *doador);//verifica se a doação ja aconteceu e barra futuras doações com as mesmas pessoas envolvidas
#endif //TRABALHO_PA_DOACOES_H