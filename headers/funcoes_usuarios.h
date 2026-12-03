//
// Criado por uliss em 10/11/26.
//

#ifndef TRABALHO_PA_FUNCOES_USUARIOS_H
#define TRABALHO_PA_FUNCOES_USUARIOS_H
#include <stdio.h>
#include <stdbool.h>
typedef enum {
    CORACAO = 0,
    RIM = 1,
    FIGADO = 2,
    PULMAO = 3,
    CORNEA = 4,
    TOTAL_ORGAOS
}TipoOrgao;
struct dados_doador{ //Lista de dados do doador
    int ID;
    char nome[50];
    int idade;
    int peso;
    int altura;
    char tipo_sanguineo[10];
    int prioridade;
    char orgao_necessario[20];
    char disponibilidade_doador[20];
};
struct paciente {// armazena os dados do paciente a qual foi realizada a busca
    int id_paciente;
    char nome_paciente[50];
    int idade_paciente;
    int peso_paciente;
    int altura_paciente;
    char tipo_sanguineo_paciente[10];
    int prioridade_paciente;
    char orgao_necessario_paciente[20];
    char disponibilidade_paciente[20];
    struct paciente *prox;
    TipoOrgao tipo_orgao;
};
//--------outros------------
void limpar_entrada_padrao();
int ler_inteiro(const char *mensagem);
int comparar_sem_distinguir_maiusculas(const char *primeiro, const char *segundo);
bool contem_nome(const char *nome, const char *trecho);
//--------DOADORES-----------
void adicionar_doador();// adiciona doador na lista
void excluir_doador();// deleta o doador que voce quer
void exibir_dados_doador(int ID);//Retorna o doador buscado
int selecionar_doador(); // Busca pelo ID as informcaoes do paciente ou doador
bool buscar_doador(int ID, struct dados_doador *doador); // Verifica se o doador esta cadastrado
void salvar_alteracao_dados_doador(struct dados_doador *atualizado);//salva os dados atualizados do doador
void editar_cadastro_doador();//edita o cadastro do doador
//---------PACIENTES----------
void adicionar_paciente();
void excluir_paciente();
void exibir_dados_paciente(int ID);// recebe os dados do arquivo e carrega no struct para mostrar na tela
int selecionar_paciente();// recebe o id do paciente buscado pelo usuario
bool buscar_paciente(int ID, struct paciente *paciente);// busca o usuario no arquivo e retorna verdadeiro ou falso se ele pertencer ou nao
void salvar_alteracao_paciente(struct paciente *atualizado); // recebe as alteracoes que foram realizadas no struct e salva em um arquivo
void editar_cadastro_paciente();// Permite o usuario editar os dados do paciente no struct que sera armazenado posteriormente na salvar_alteracao_paciente
void meus_dados_paciente(int meu_id);// recebe o id inserido no acesso do usuario e realiza coleta de dados para reconhecer qual usuario logador e mostrar os dados
#endif //TRABALHO_PA_FUNCOES_USUARIOS_H
