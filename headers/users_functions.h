//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_FUNCTIONS_H
#define TRABALHO_PA_USERS_FUNCTIONS_H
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
struct user_data_donor{ //Lista de dados do doador
    int ID;
    char name[50];
    int age;
    int weight;
    int height;
    char blood_type[10];
    int priority;
    char necessary_organ[20];
    char donor_availability[20];
};
struct patient {// armazena os dados do paciente a qual foi realizada a busca
    int ID_patient_search;
    char name_patient[50];
    int age_patient;
    int weight_patient;
    int height_patient;
    char blood_type_patient[10];
    int priority_patient;
    char necessary_organ_patient[20];
    char patient_availability[20];
    struct patient *prox;
    TipoOrgao orgao_enum;
};
//--------outros------------
void limpar_buffer_stdin();
int ler_int(const char *msg);
void buscar_paciente_por_nome();
//--------DOADORES-----------
void add_donor();// adiciona doador na lista
void delete_donor();// deleta o doador que voce quer
void show_search_donor(int ID);//Retorna o doador buscado
int select_donor(); // Busca pelo ID as informcaoes do paciente ou doador
bool search_donor(int ID, struct user_data_donor *donor); // Verifica se o doador esta cadastrado
void salvar_alteracao_dados_donor(struct user_data_donor *atualizado);//salva os dados atualizados do doador
void editar_cadastro_donor();//edita o cadastro do doador
//---------PACIENTES----------
void add_patient();
void delete_patient();
void show_search_patient(int ID);// recebe os dados do arquivo e carrega no struct para mostrar na tela
int select_patient();// recebe o id do paciente buscado pelo usuario
bool search_patient(int ID, struct patient *patient);// busca o usuario no arquivo e retorna verdadeiro ou falso se ele pertencer ou nao
void salvar_alteracao_patient(struct patient *atualizado); // recebe as alteracoes que foram realizadas no struct e salva em um arquivo
void editar_cadastro_patient();// Permite o usuario editar os dados do paciente no struct que sera armazenado posteriormente na salvar_cadostro_patient
void meus_dados_paciente(int meu_id);// recebe o id inserido no login do usuario e realiza coleta de dados para reconhecer qual usuario logador e mostrar os dados
#endif //TRABALHO_PA_USERS_FUNCTIONS_H