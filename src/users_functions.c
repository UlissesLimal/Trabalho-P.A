//
// Created by uliss on 11/12/26.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../headers/users_functions.h"
#include "../headers/donations.h"
void limpar_buffer_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF){}
}
int ler_int(const char *msg) {
    int x;
    printf("%s", msg);
    while (scanf("%d", &x) != 1) {
        limpar_buffer_stdin();
        printf("%s", msg);
    }
    return x;
}
void add_donor() {
    // adiciona doador no arquivo
    struct user_data_donor novo;
    struct user_data_donor existente;
    printf("\n--- Novo Cadastro de Doador ---\n");
    printf("ID: ");
    scanf("%d", &novo.ID);
    if (search_donor(novo.ID, &existente)) {
        printf("Esse ID de doador ja existe!\n");
        return;
    }
    limpar_buffer_stdin();
    printf("Nome: ");
    if (fgets(novo.name, sizeof(novo.name), stdin)) {
        novo.name[strcspn(novo.name, "\r\n")] = '\0';
    }
    novo.age = ler_int("Idade: ");
    novo.weight = ler_int("Peso: ");
    novo.height = ler_int("Altura: ");
    printf("Tipo sanguineo do doador: ");
    scanf("%9s", novo.blood_type);
    novo.priority = ler_int("Prioridade: ");
    scanf("%19s", novo.necessary_organ);
    printf("Disponibilidade do doador: ");
    scanf("%19s", novo.donor_availability);
    FILE *file = fopen("data/donor_data.txt", "a");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    fprintf(file, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n", novo.ID, novo.name, novo.age, novo.weight, novo.height, novo.blood_type, novo.priority, novo.necessary_organ, novo.donor_availability);
    fclose(file);
    printf("Doador cadastrado com sucesso!\n");
}
void delete_donor() { //deleta doador do arquivo
    int busca_id;
    printf("Digite o ID que voce quer excluir: ");
    if (scanf("%d", &busca_id) != 1) {
        limpar_buffer_stdin();
        printf("ID invalido.\n");
        return;
    }

    struct donation *historico = NULL;
    int total_doacoes = load_Donation_history(&historico);
    if (total_doacoes < 0) {
        printf("Nao foi possivel verificar o historico de doacoes. Exclusao cancelada.\n");
        return;
    }
    for (int i = 0; i < total_doacoes; i++) {
        if (historico[i].donor_ID == busca_id) {
            free(historico);
            printf("Doador vinculado a uma doacao registrada. Exclusao cancelada.\n");
            return;
        }
    }
    free(historico);

    FILE *original = fopen("data/donor_data.txt", "r");
    if (original == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    FILE *temporario = fopen("data/temp_donor.txt", "w");
    if (temporario == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(original);
        return;
    }
    struct user_data_donor d;
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &d.ID) == 1) {
        fscanf(original, " %49[^\n]", d.name);
        fscanf(original, "%d", &d.age);
        fscanf(original, "%d", &d.weight);
        fscanf(original, "%d", &d.height);
        fscanf(original, "%9s", d.blood_type);
        fscanf(original, "%d", &d.priority);
        fscanf(original, "%19s", d.necessary_organ);
        fscanf(original, "%19s", d.donor_availability);
        if (d.ID == busca_id) {
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n", d.ID, d.name, d.age, d.weight, d.height, d.blood_type, d.priority, d.necessary_organ, d.donor_availability);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("data/donor_data.txt");
        rename("data/temp_donor.txt", "data/donor_data.txt");
        printf("Doador excluido com sucesso!\n");
    }else {
        remove("data/temp_donor.txt");
        printf("Doador nao encontrado.\n");
    }
}
int select_donor() { //recebe o id do doador buscado pelo usuario
    int ID_donor;
    printf("Digite o ID do doador: ");
    scanf("%d", &ID_donor);
    struct user_data_donor donor;
    if (search_donor(ID_donor, &donor)) {
        printf("Doador encontrado!!\n");
        show_search_donor(ID_donor);
    }else {
        printf("ID de doador nao encontrado!!\n");
    }
    return ID_donor;
}
void show_search_donor(int ID) { //mostra os dados do doador buscado
    struct user_data_donor donor;
    if (search_donor(ID, &donor)) {
        printf("Nome: %s\n", donor.name);
        printf("Idade: %d\n", donor.age);
        printf("Peso: %d\n", donor.weight);
        printf("Altura: %d\n", donor.height);
        printf("Tipo sanguineo: %s\n", donor.blood_type);
        printf("Prioridade: %d\n", donor.priority);
        printf("Orgao: %s\n", donor.necessary_organ);
        printf("Disponibilidade: %s\n", donor.donor_availability);
    }
}
bool search_donor(int ID, struct user_data_donor *donor) { //busca o doador desejado
    FILE *file = fopen("data/donor_data.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }
    int ID_user_donor;
    while ((fscanf(file, " ID: %d", &ID_user_donor)) == 1) {
        if (ID_user_donor == ID) {
            donor->ID = ID;
            fscanf(file, " %49[^\n]", donor->name);
            fscanf(file, "%d", &donor->age);
            fscanf(file, "%d", &donor->weight);
            fscanf(file, "%d", &donor->height);
            fscanf(file, "%9s", donor->blood_type);
            fscanf(file, "%d", &donor->priority);
            fscanf(file, "%19s", donor->necessary_organ);
            fscanf(file, "%19s", donor->donor_availability);
            fclose(file);
            return true;
        }else {
            fscanf(file, " %*49[^\n] %*d %*d %*d %*9s %*d %*19s %*19s");
        }
    }
    fclose(file);
    return false;
}
void editar_cadastro_donor() {
    //edita os dados do doador buscado
    int busca_id;
    printf("Digite o ID do doador para editar: ");
    scanf("%d", &busca_id);
    struct user_data_donor d;
    if (!search_donor(busca_id, &d)) {
        printf("Doador nao encontrado.\n");
        return;
    }
    int escolha_modificacao;
    printf("Qual dado deseja modificar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Altura\n");
    printf("[5] Tipo sanguineo\n");
    printf("[6] Orgao necessario\n");
    printf("[7] Prioridade\n");
    printf("[8] Disponibilidade\n");
    printf("[0] Cancelar/Voltar\n");
    escolha_modificacao = ler_int("opcao: ");
    while (escolha_modificacao != 1 && escolha_modificacao != 2 && escolha_modificacao != 3 &&
    escolha_modificacao != 4 && escolha_modificacao != 5 && escolha_modificacao != 6 && escolha_modificacao !=7 && escolha_modificacao !=8 && escolha_modificacao != 0) {
        escolha_modificacao = ler_int("Opcao invalida! Digite novamente: ");
    }
    if (escolha_modificacao == 0) {
        printf("Edicao cancelada.\n");
        return;
    }
    switch (escolha_modificacao) {
        case 1: {
            limpar_buffer_stdin();
            printf("Nome(Alteracao): ");
            if (fgets(d.name, sizeof(d.name), stdin)) {
                d.name[strcspn(d.name, "\r\n")] = '\0';
            }
            break;
        }
        case 2:
            d.age = ler_int("Idade(Alteracao): ");
            break;
        case 3:
            d.weight = ler_int("Peso(Alteracao): ");
            break;
        case 4:
            d.height = ler_int("Altura(Alteracao): ");
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%9s", d.blood_type);
            break;
        case 6:
            printf("Orgao Necessario(Alteracao): ");
            scanf("%19s", d.necessary_organ);
            break;
        case 7:
            d.priority = ler_int("Prioridade(Alteracao): ");
            break;

        case 8:
            printf("Disponibilidade(Alteracao): ");
            scanf("%19s", d.donor_availability);
            break;
    }
    salvar_alteracao_dados_donor(&d);
    printf("Alteracao de cadastro concluida com sucesso\n");
}
void salvar_alteracao_dados_donor(struct user_data_donor *atualizado) { //salva a alteracao de dados do doador
    struct user_data_donor doador;
    FILE *original = fopen("data/donor_data.txt", "r");
    FILE *temporario = fopen("data/donor_data.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &doador.ID) == 1) {
        fscanf(original, " %49[^\n]", doador.name);
        fscanf(original, "%d", &doador.age);
        fscanf(original, "%d", &doador.weight);
        fscanf(original, "%d", &doador.height);
        fscanf(original, "%9s", doador.blood_type);
        fscanf(original, "%d", &doador.priority);
        fscanf(original, "%19s", doador.necessary_organ);
        fscanf(original, "%19s", doador.donor_availability);
        if (doador.ID == atualizado->ID) {
            fprintf(temporario, "ID: %d\n", atualizado->ID);
            fprintf(temporario, "%s\n", atualizado->name);
            fprintf(temporario, "%d\n", atualizado->age);
            fprintf(temporario, "%d\n", atualizado->weight);
            fprintf(temporario, "%d\n", atualizado->height);
            fprintf(temporario, "%s\n", atualizado->blood_type);
            fprintf(temporario, "%d\n", atualizado->priority);
            fprintf(temporario, "%s\n", atualizado->necessary_organ);
            fprintf(temporario, "%s\n", atualizado->donor_availability);
            encontrou = 1;
        }else{
            fprintf(temporario, "ID: %d\n", doador.ID);
            fprintf(temporario, "%s\n", doador.name);
            fprintf(temporario, "%d\n", doador.age);
            fprintf(temporario, "%d\n", doador.weight);
            fprintf(temporario, "%d\n", doador.height);
            fprintf(temporario, "%s\n", doador.blood_type);
            fprintf(temporario, "%d\n", doador.priority);
            fprintf(temporario, "%s\n", doador.necessary_organ);
            fprintf(temporario, "%s\n", doador.donor_availability);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("data/donor_data.txt");
        rename("data/donor_data.tmp", "data/donor_data.txt");
        printf("Alteracao de cadastro concluida com sucesso!\n");
    }else {
        remove("data/donor_data.tmp");
        printf("Doador nao encontrado no arquivo.\n");
    }
}
//------PACIENTES-------
void add_patient() { //adiciona paciente no arquivo
    struct patient novo;
    struct patient existente;
    printf("\n--- Novo Cadastro de Paciente ---\n");
    printf("ID: ");
    scanf("%d", &novo.ID_patient_search);
    if (search_patient(novo.ID_patient_search, &existente)) {
        printf("Esse ID de paciente ja existe!\n");
        return;
    }
    limpar_buffer_stdin();
    printf("Nome: ");
    if (fgets(novo.name_patient, sizeof(novo.name_patient), stdin)) {
        novo.name_patient[strcspn(novo.name_patient, "\r\n")] = '\0';
    }
    novo.age_patient = ler_int("Idade: ");
    novo.weight_patient = ler_int("Peso: ");
    novo.height_patient = ler_int("Altura: ");
    printf("Tipo sanguineo: ");
    scanf("%9s", novo.blood_type_patient);
    novo.priority_patient = ler_int("Prioridade: ");
    printf("Orgao necessario: ");
    scanf("%19s", novo.necessary_organ_patient);
    printf("Disponibilidade do paciente: ");
    scanf("%19s", novo.patient_availability);
    FILE *file = fopen("data/patient_data.txt", "a");
    FILE *login = fopen("data/users_login.txt", "a");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return;
    }
    fprintf(file, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n",
        novo.ID_patient_search, novo.name_patient, novo.age_patient, novo.weight_patient,
        novo.height_patient, novo.blood_type_patient, novo.priority_patient,
        novo.necessary_organ_patient, novo.patient_availability);
    fclose(file);
    fprintf(login, "ID: %d\n SENHA: %d", novo.ID_patient_search, novo.age_patient);
    fclose(login);
    printf("Paciente cadastrado com sucesso\n");
}
void delete_patient() { //deleta o paciente do arquivo
    int busca_id;
    printf("Digite o ID do paciente que voce quer excluir.\n");
    if (scanf("%d", &busca_id) != 1) {
        limpar_buffer_stdin();
        printf("ID invalido.\n");
        return;
    }

    struct donation *historico = NULL;
    int total_doacoes = load_Donation_history(&historico);
    if (total_doacoes < 0) {
        printf("Nao foi possivel verificar o historico de doacoes. Exclusao cancelada.\n");
        return;
    }
    for (int i = 0; i < total_doacoes; i++) {
        if (historico[i].patient_ID == busca_id) {
            free(historico);
            printf("Paciente vinculado a uma doacao registrada. Exclusao cancelada.\n");
            return;
        }
    }
    free(historico);
    FILE *original = fopen("data/patient_data.txt", "r");
    if (original == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    FILE *temporario = fopen("data/temp_patient.txt", "w");
    if (temporario == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(original);
        return;
    }
    struct patient p;
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &p.ID_patient_search) == 1) {
        fscanf(original, " %49[^\n]", p.name_patient);
        fscanf(original, "%d", &p.age_patient);
        fscanf(original, "%d", &p.weight_patient);
        fscanf(original, "%d", &p.height_patient);
        fscanf(original, "%9s", p.blood_type_patient);
        fscanf(original, "%d", &p.priority_patient);
        fscanf(original, "%19s", p.necessary_organ_patient);
        fscanf(original, "%19s", p.patient_availability);
        if (p.ID_patient_search == busca_id) {
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n",
                p.ID_patient_search, p.name_patient, p.age_patient, p.weight_patient,
                p.height_patient, p.blood_type_patient, p.priority_patient,
                p.necessary_organ_patient, p.patient_availability);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("data/patient_data.txt");
        rename("data/temp_patient.txt", "data/patient_data.txt");
        printf("Paciente excluido com sucesso.\n");
    }else {
        remove("data/temp_patient.txt");
        printf("Paciente nao encontrado.\n");
    }
}
int select_patient() { // Recebe o ID do paciente para busca
    int ID_patient = ler_int("Digite o ID do paciente: \n");
    if (ID_patient <= 0) {
        printf("ID invalido! Digite um numero positivo.\n");
        return -1;
    }
    struct patient patient;
    if (search_patient(ID_patient, &patient)) {
        printf("Paciente encontrado!!\n");
        show_search_patient(ID_patient);
    }else {
        printf("ID de paciente nao encontrado!!!\n");
    }
    return ID_patient;
}

void show_search_patient(int ID) { //Se o paciente existir ele armazena os dados no struct paciente e salva
    struct patient patient;
    if (search_patient(ID, &patient)) {
        printf("Nome: %s\n", patient.name_patient);
        printf("Idade: %d\n", patient.age_patient);
        printf("Peso: %d\n", patient.weight_patient);
        printf("Altura: %d\n", patient.height_patient);
        printf("Tipo sanguineo: %s\n", patient.blood_type_patient);
        printf("Prioridade: %d\n", patient.priority_patient);
        printf("Orgao: %s\n", patient.necessary_organ_patient);
        printf("Disponibilidade: %s\n", patient.patient_availability);
    }
}
bool search_patient(int ID, struct patient *patient) { // Procura o ID do paciente no arquivo e verifica se ele existe
    FILE *file= fopen("data/patient_data.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }

    int ID_user_patient;

    while ((fscanf(file, " ID: %d", &ID_user_patient)) == 1 ) {
        if (ID_user_patient == ID) {
            patient->ID_patient_search = ID;
            fscanf(file, " %49[^\n]", patient->name_patient);
            fscanf(file, "%d", &patient->age_patient);
            fscanf(file, "%d", &patient->weight_patient);
            fscanf(file, "%d", &patient->height_patient);
            fscanf(file, "%9s", patient->blood_type_patient);
            fscanf(file, "%d", &patient->priority_patient);
            fscanf(file, "%19s", patient->necessary_organ_patient);
            fscanf(file, "%19s", patient->patient_availability);
            fclose(file);
            return true;
        }else {
            fscanf(file, " %*49[^\n] %*d %*d %*d %*9s %*d %*19s %*19s");
        }
    }
    fclose(file);
    return false;
}
void editar_cadastro_patient() { // modifica cadastro paciente
    int busca_id;
    printf("Digite o ID do paciente para editar: ");
    scanf("%d", &busca_id);
    struct patient p;
    if (!search_patient(busca_id, &p)) {
        printf("Paciente nao encontrado.\n");
        return;
    }
    int escolha_modificacao;
    printf("Qual dado deseja modificar?\n");
    printf("[1] Nome\n");
    printf("[2] Idade\n");
    printf("[3] Peso\n");
    printf("[4] Altura\n");
    printf("[5] Tipo sanguineo\n");
    printf("[6] Orgao necessario\n");
    printf("[7] Prioridade\n");
    printf("[8] Disponibilidade\n");
    printf("[0] Cancelar/Voltar\n");
    escolha_modificacao = ler_int("opcao: ");
    while (escolha_modificacao !=1 && escolha_modificacao !=2 && escolha_modificacao !=3 && escolha_modificacao !=4 && escolha_modificacao !=5 && escolha_modificacao !=6 && escolha_modificacao !=7 && escolha_modificacao != 8 && escolha_modificacao != 0) {
        escolha_modificacao = ler_int("Escolha uma opcao valida");
    }
    if (escolha_modificacao == 0) {
        printf("Edicao cancelada.\n");
        return;
    }

    switch (escolha_modificacao) {
        case 1: {
            limpar_buffer_stdin();
            printf("Nome(Alteracao): ");
            if (fgets(p.name_patient, sizeof(p.name_patient), stdin)){
                p.name_patient[strcspn(p.name_patient, "\r\n")] = '\0';
            }
            break;
        }
        case 2:
            p.age_patient = ler_int("Idade(Alteracao): ");
            break;
        case 3:
            p.weight_patient = ler_int("Peso(Alteracao): ");
            break;
        case 4:
            p.height_patient = ler_int("Altura(Alteracao): ");
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%9s", p.blood_type_patient);
            break;
        case 6:
            printf("Orgao necessario (alteracao): ");
            scanf("%19s", p.necessary_organ_patient);
            break;
        case 7:
            p.priority_patient = ler_int("Prioridade(Alteracao): ");
            break;
        case 8:
            printf("Disponibilidade(Alteracao): ");
            scanf("%19s", p.patient_availability);
            break;
    }
    salvar_alteracao_patient(&p);
    printf("Alteracao de cadastro concluida com sucesso\n");
}
void salvar_alteracao_patient(struct patient *atualizado) {
    // salva as alteracoes de dados realizados
    struct patient paciente;
    FILE *original = fopen("data/patient_data.txt","r");
    FILE *temporario = fopen("data/patient_data.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, " ID: %d",  &paciente.ID_patient_search) == 1) {
        fscanf(original, " %49[^\n]", paciente.name_patient);
        fscanf(original, "%d", &paciente.age_patient);
        fscanf(original, "%d", &paciente.weight_patient);
        fscanf(original, "%d", &paciente.height_patient);
        fscanf(original, "%9s", paciente.blood_type_patient);
        fscanf(original, "%d", &paciente.priority_patient);
        fscanf(original, "%19s", paciente.necessary_organ_patient);
        fscanf(original, "%19s", paciente.patient_availability);
        if (paciente.ID_patient_search == atualizado->ID_patient_search) {
            fprintf(temporario, "ID: %d\n", atualizado->ID_patient_search);
            fprintf(temporario, "%s\n", atualizado->name_patient);
            fprintf(temporario, "%d\n", atualizado->age_patient);
            fprintf(temporario, "%d\n", atualizado->weight_patient);
            fprintf(temporario, "%d\n", atualizado->height_patient);
            fprintf(temporario, "%s\n", atualizado->blood_type_patient);
            fprintf(temporario, "%d\n", atualizado->priority_patient);
            fprintf(temporario, "%s\n", atualizado->necessary_organ_patient);
            fprintf(temporario, "%s\n", atualizado->patient_availability);
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n", paciente.ID_patient_search);
            fprintf(temporario, "%s\n", paciente.name_patient);
            fprintf(temporario, "%d\n", paciente.age_patient);
            fprintf(temporario, "%d\n", paciente.weight_patient);
            fprintf(temporario, "%d\n", paciente.height_patient);
            fprintf(temporario, "%s\n", paciente.blood_type_patient);
            fprintf(temporario, "%d\n", paciente.priority_patient);
            fprintf(temporario, "%s\n", paciente.necessary_organ_patient);
            fprintf(temporario, "%s\n", paciente.patient_availability);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("data/patient_data.txt");
        rename("data/patient_data.tmp", "data/patient_data.txt");
        printf("Alteracao de cadastro concluida com sucesso!\n");
    }else{
        remove("data/patient_data.tmp");
        printf("Paciente nao encontrado.\n");
    }
}
void buscar_paciente_por_nome() {
    FILE *arquivo = fopen("data/patient_data.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    char nome_busca[50];
    printf("Digite o nome do paciente: ");
    scanf(" %49[^\n]", nome_busca);
    struct patient p;
    int encontrou = 0;
    printf("\n=== BUSCA POR NOME ===\n");
    while (fscanf(arquivo, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s",
        &p.ID_patient_search, p.name_patient, &p.age_patient, &p.weight_patient,
        &p.height_patient, p.blood_type_patient, &p.priority_patient, p.necessary_organ_patient,
        p.patient_availability) == 9) {
        if (strstr(p.name_patient, nome_busca) != NULL) {
            printf("ID: %d | Nome: %s | Idade: %d |  Sangue: %s | Prioridade: %d | Orgao: %s | Status: %s\n",
            p.ID_patient_search, p.name_patient, p.age_patient, p.blood_type_patient, p.priority_patient, p.necessary_organ_patient,
            p.patient_availability);
            encontrou++;
        }
    }
    fclose(arquivo);
    if (encontrou == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
}
void meus_dados_paciente(int meu_id) { // recebe o id inserido no login do usuario e realiza coleta de dados para reconhecer qual usuario logador e mostrar os dados
    struct patient patient;
    search_patient(meu_id, &patient);
    show_search_patient(meu_id);
}