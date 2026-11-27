//
// Created by uliss on 11/10/26.
//

#ifndef TRABALHO_PA_USERS_FUNCTIONS_H
#define TRABALHO_PA_USERS_FUNCTIONS_H
#include <stdio.h>
#include <stdbool.h>
struct user_data_donor{ //Lista de dados do doador
    int ID;
    char name[50];
    int age;
    int weight;
    int height;
    char blood_type[10];
    int priority;
    char necessary_organ[20];
    struct user_data_donor *prox;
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
    struct patient *prox;
    TipoOrgao orgao_enum;
};

void receive_donor_data(struct user_data_donor **lista);//Recebe os dados do doador
void add_donor(struct user_data_donor **lista);// adiciona doador na lista
void delete_donor(struct user_data_donor **lista);// deleta o doador que voce quer
void save_donor_data(struct user_data_donor *lista);// salva os dados do doador
void show_search_patient(int ID);//Retorna o paciente buscado
int select_patient(); // Busca pelo ID as informcaoes do paciente ou doador
bool search_patient(int ID, struct patient *patient); // Verifica se o paciente esta cadastrado
bool search_donor(int ID, struct user_data_donor *donor); // verifica se o paciente esta cadastrado
void editar_cadastro_patient(struct patient *p);//Modificacao dos dados dos pacientes
void  salvar_alteracao_dados(struct patient *atualizado);// salva as alteracoes de cadastro realizadas
int select_donor();
void show_search_donor(int ID);
void salvar_alteracao_dados_donor(struct user_data_donor *atualizado);
void editar_cadastro_donor(struct user_data_donor *d);
void save_patient_data(struct patient *lista);
void receive_patient_data(struct patient **lista);
void add_patient(struct patient **lista);
void delete_patient(struct patient **lista);
bool search_donor(int ID, struct user_data_donor *donor);
#endif //TRABALHO_PA_USERS_FUNCTIONS_H