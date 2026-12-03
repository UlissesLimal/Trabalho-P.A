//
// Criado por uliss em 12/11/26.
//
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "../headers/funcoes_usuarios.h"
#include "../headers/doacoes.h"
static void copiar_em_minusculas(const char *original, char *copia) {
    size_t i;
    for (i = 0; original[i] != '\0'; i++) {
        unsigned char letra = (unsigned char)original[i];

        // Para as letras sem acento, a conversão é feita com tolower().
        if (letra < 0x80) {
            copia[i] = (char)tolower(letra);
        } else if (i > 0 && (unsigned char)original[i - 1] == 0xC3 &&
                   letra >= 0x80 && letra <= 0x9E && letra != 0x97) {
            // No bloco latino do UTF-8, só o segundo byte das maiúsculas muda.
            // O valor 0x97 faz parte do sinal de multiplicação.
            copia[i] = (char)(letra + 0x20);
        } else {
            copia[i] = original[i];
        }
    }
    copia[i] = '\0';
}
int comparar_sem_distinguir_maiusculas(const char *primeiro, const char *segundo) {
    // Reserva espaço para as duas cópias, incluindo o terminador '\0'.
    char primeiro_minusculo[strlen(primeiro) + 1];
    char segundo_minusculo[strlen(segundo) + 1];

    // Converte as cópias para manter a escrita original dos cadastros.
    copiar_em_minusculas(primeiro, primeiro_minusculo);
    copiar_em_minusculas(segundo, segundo_minusculo);

    // Com os dois textos em minúsculas, strcmp() compara as palavras completas.
    return strcmp(primeiro_minusculo, segundo_minusculo);
}

bool contem_nome(const char *nome, const char *trecho) {
    char nome_minusculo[strlen(nome) + 1];
    char trecho_minusculo[strlen(trecho) + 1];

    // Na busca por nome, converte as cópias e usa strstr() para encontrar trechos.
    copiar_em_minusculas(nome, nome_minusculo);
    copiar_em_minusculas(trecho, trecho_minusculo);
    return strstr(nome_minusculo, trecho_minusculo) != NULL;
}

void limpar_entrada_padrao() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF){}
}
int ler_inteiro(const char *mensagem) {
    int x;
    printf("%s", mensagem);
    while (scanf("%d", &x) != 1) {
        limpar_entrada_padrao();
        printf("%s", mensagem);
    }
    return x;
}
void adicionar_doador() {
    // adiciona doador no arquivo
    struct dados_doador novo;
    struct dados_doador existente;
    printf("\n--- Novo Cadastro de Doador ---\n");
    printf("ID: ");
    scanf("%d", &novo.ID);
    if (buscar_doador(novo.ID, &existente)) {
        printf("Esse ID de doador ja existe!\n");
        return;
    }
    limpar_entrada_padrao();
    printf("Nome: ");
    if (fgets(novo.nome, sizeof(novo.nome), stdin)) {
        novo.nome[strcspn(novo.nome, "\r\n")] = '\0';
    }
    novo.idade = ler_inteiro("Idade: ");
    novo.peso = ler_inteiro("Peso: ");
    novo.altura = ler_inteiro("Altura: ");
    printf("Tipo sanguineo do doador: ");
    scanf("%9s", novo.tipo_sanguineo);
    novo.prioridade = ler_inteiro("Prioridade: ");
    scanf("%19s", novo.orgao_necessario);
    printf("Disponibilidade do doador: ");
    scanf("%19s", novo.disponibilidade_doador);
    FILE *arquivo = fopen("dados/dados_doadores.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    fprintf(arquivo, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n", novo.ID, novo.nome, novo.idade, novo.peso, novo.altura, novo.tipo_sanguineo, novo.prioridade, novo.orgao_necessario, novo.disponibilidade_doador);
    fclose(arquivo);
    printf("Doador cadastrado com sucesso!\n");
}
void excluir_doador() { //deleta doador do arquivo
    int busca_id;
    printf("Digite o ID que voce quer excluir: ");
    if (scanf("%d", &busca_id) != 1) {
        limpar_entrada_padrao();
        printf("ID invalido.\n");
        return;
    }

    struct doacao *historico = NULL;
    int total_doacoes = carregar_historico_doacoes(&historico);
    if (total_doacoes < 0) {
        printf("Nao foi possivel verificar o historico de doacoes. Exclusao cancelada.\n");
        return;
    }
    for (int i = 0; i < total_doacoes; i++) {
        if (historico[i].id_doador == busca_id) {
            free(historico);
            printf("Doador vinculado a uma doacao registrada. Exclusao cancelada.\n");
            return;
        }
    }
    free(historico);

    FILE *original = fopen("dados/dados_doadores.txt", "r");
    if (original == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    FILE *temporario = fopen("dados/temporario_doador.txt", "w");
    if (temporario == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(original);
        return;
    }
    struct dados_doador d;
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &d.ID) == 1) {
        fscanf(original, " %49[^\n]", d.nome);
        fscanf(original, "%d", &d.idade);
        fscanf(original, "%d", &d.peso);
        fscanf(original, "%d", &d.altura);
        fscanf(original, "%9s", d.tipo_sanguineo);
        fscanf(original, "%d", &d.prioridade);
        fscanf(original, "%19s", d.orgao_necessario);
        fscanf(original, "%19s", d.disponibilidade_doador);
        if (d.ID == busca_id) {
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n", d.ID, d.nome, d.idade, d.peso, d.altura, d.tipo_sanguineo, d.prioridade, d.orgao_necessario, d.disponibilidade_doador);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("dados/dados_doadores.txt");
        rename("dados/temporario_doador.txt", "dados/dados_doadores.txt");
        printf("Doador excluido com sucesso!\n");
    }else {
        remove("dados/temporario_doador.txt");
        printf("Doador nao encontrado.\n");
    }
}
int selecionar_doador() { //recebe o id do doador buscado pelo usuario
    int id_doador;
    printf("Digite o ID do doador: ");
    scanf("%d", &id_doador);
    struct dados_doador doador;
    if (buscar_doador(id_doador, &doador)) {
        printf("Doador encontrado!!\n");
        exibir_dados_doador(id_doador);
    }else {
        printf("ID de doador nao encontrado!!\n");
    }
    return id_doador;
}
void exibir_dados_doador(int ID) { //mostra os dados do doador buscado
    struct dados_doador doador;
    if (buscar_doador(ID, &doador)) {
        printf("Nome: %s\n", doador.nome);
        printf("Idade: %d\n", doador.idade);
        printf("Peso: %d\n", doador.peso);
        printf("Altura: %d\n", doador.altura);
        printf("Tipo sanguineo: %s\n", doador.tipo_sanguineo);
        printf("Prioridade: %d\n", doador.prioridade);
        printf("Orgao: %s\n", doador.orgao_necessario);
        printf("Disponibilidade: %s\n", doador.disponibilidade_doador);
    }
}
bool buscar_doador(int ID, struct dados_doador *doador) { //busca o doador desejado
    FILE *arquivo = fopen("dados/dados_doadores.txt", "r");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }
    int id_usuario_doador;
    while ((fscanf(arquivo, " ID: %d", &id_usuario_doador)) == 1) {
        if (id_usuario_doador == ID) {
            doador->ID = ID;
            fscanf(arquivo, " %49[^\n]", doador->nome);
            fscanf(arquivo, "%d", &doador->idade);
            fscanf(arquivo, "%d", &doador->peso);
            fscanf(arquivo, "%d", &doador->altura);
            fscanf(arquivo, "%9s", doador->tipo_sanguineo);
            fscanf(arquivo, "%d", &doador->prioridade);
            fscanf(arquivo, "%19s", doador->orgao_necessario);
            fscanf(arquivo, "%19s", doador->disponibilidade_doador);
            fclose(arquivo);
            return true;
        }else {
            fscanf(arquivo, " %*49[^\n] %*d %*d %*d %*9s %*d %*19s %*19s");
        }
    }
    fclose(arquivo);
    return false;
}
void editar_cadastro_doador() {
    //edita os dados do doador buscado
    int busca_id;
    printf("Digite o ID do doador para editar: ");
    scanf("%d", &busca_id);
    struct dados_doador d;
    if (!buscar_doador(busca_id, &d)) {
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
    escolha_modificacao = ler_inteiro("opcao: ");
    while (escolha_modificacao != 1 && escolha_modificacao != 2 && escolha_modificacao != 3 &&
    escolha_modificacao != 4 && escolha_modificacao != 5 && escolha_modificacao != 6 && escolha_modificacao !=7 && escolha_modificacao !=8 && escolha_modificacao != 0) {
        escolha_modificacao = ler_inteiro("Opcao invalida! Digite novamente: ");
    }
    if (escolha_modificacao == 0) {
        printf("Edicao cancelada.\n");
        return;
    }
    switch (escolha_modificacao) {
        case 1: {
            limpar_entrada_padrao();
            printf("Nome(Alteracao): ");
            if (fgets(d.nome, sizeof(d.nome), stdin)) {
                d.nome[strcspn(d.nome, "\r\n")] = '\0';
            }
            break;
        }
        case 2:
            d.idade = ler_inteiro("Idade(Alteracao): ");
            break;
        case 3:
            d.peso = ler_inteiro("Peso(Alteracao): ");
            break;
        case 4:
            d.altura = ler_inteiro("Altura(Alteracao): ");
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%9s", d.tipo_sanguineo);
            break;
        case 6:
            printf("Orgao Necessario(Alteracao): ");
            scanf("%19s", d.orgao_necessario);
            break;
        case 7:
            d.prioridade = ler_inteiro("Prioridade(Alteracao): ");
            break;

        case 8:
            printf("Disponibilidade(Alteracao): ");
            scanf("%19s", d.disponibilidade_doador);
            break;
    }
    salvar_alteracao_dados_doador(&d);
    printf("Alteracao de cadastro concluida com sucesso\n");
}
void salvar_alteracao_dados_doador(struct dados_doador *atualizado) { //salva a alteracao de dados do doador
    struct dados_doador doador;
    FILE *original = fopen("dados/dados_doadores.txt", "r");
    FILE *temporario = fopen("dados/dados_doadores.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &doador.ID) == 1) {
        fscanf(original, " %49[^\n]", doador.nome);
        fscanf(original, "%d", &doador.idade);
        fscanf(original, "%d", &doador.peso);
        fscanf(original, "%d", &doador.altura);
        fscanf(original, "%9s", doador.tipo_sanguineo);
        fscanf(original, "%d", &doador.prioridade);
        fscanf(original, "%19s", doador.orgao_necessario);
        fscanf(original, "%19s", doador.disponibilidade_doador);
        if (doador.ID == atualizado->ID) {
            fprintf(temporario, "ID: %d\n", atualizado->ID);
            fprintf(temporario, "%s\n", atualizado->nome);
            fprintf(temporario, "%d\n", atualizado->idade);
            fprintf(temporario, "%d\n", atualizado->peso);
            fprintf(temporario, "%d\n", atualizado->altura);
            fprintf(temporario, "%s\n", atualizado->tipo_sanguineo);
            fprintf(temporario, "%d\n", atualizado->prioridade);
            fprintf(temporario, "%s\n", atualizado->orgao_necessario);
            fprintf(temporario, "%s\n", atualizado->disponibilidade_doador);
            encontrou = 1;
        }else{
            fprintf(temporario, "ID: %d\n", doador.ID);
            fprintf(temporario, "%s\n", doador.nome);
            fprintf(temporario, "%d\n", doador.idade);
            fprintf(temporario, "%d\n", doador.peso);
            fprintf(temporario, "%d\n", doador.altura);
            fprintf(temporario, "%s\n", doador.tipo_sanguineo);
            fprintf(temporario, "%d\n", doador.prioridade);
            fprintf(temporario, "%s\n", doador.orgao_necessario);
            fprintf(temporario, "%s\n", doador.disponibilidade_doador);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("dados/dados_doadores.txt");
        rename("dados/dados_doadores.tmp", "dados/dados_doadores.txt");
        printf("Alteracao de cadastro concluida com sucesso!\n");
    }else {
        remove("dados/dados_doadores.tmp");
        printf("Doador nao encontrado no arquivo.\n");
    }
}
//------PACIENTES-------
void adicionar_paciente() { //adiciona paciente no arquivo
    struct paciente novo;
    struct paciente existente;
    printf("\n--- Novo Cadastro de Paciente ---\n");
    printf("ID: ");
    scanf("%d", &novo.id_paciente);
    if (buscar_paciente(novo.id_paciente, &existente)) {
        printf("Esse ID de paciente ja existe!\n");
        return;
    }
    limpar_entrada_padrao();
    printf("Nome: ");
    if (fgets(novo.nome_paciente, sizeof(novo.nome_paciente), stdin)) {
        novo.nome_paciente[strcspn(novo.nome_paciente, "\r\n")] = '\0';
    }
    novo.idade_paciente = ler_inteiro("Idade: ");
    novo.peso_paciente = ler_inteiro("Peso: ");
    novo.altura_paciente = ler_inteiro("Altura: ");
    printf("Tipo sanguineo: ");
    scanf("%9s", novo.tipo_sanguineo_paciente);
    novo.prioridade_paciente = ler_inteiro("Prioridade: ");
    printf("Orgao necessario: ");
    scanf("%19s", novo.orgao_necessario_paciente);
    printf("Disponibilidade do paciente: ");
    scanf("%19s", novo.disponibilidade_paciente);
    FILE *arquivo = fopen("dados/dados_pacientes.txt", "a");
    FILE *arquivo_acesso = fopen("dados/acesso_usuarios.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo\n");
        return;
    }
    fprintf(arquivo, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n",
        novo.id_paciente, novo.nome_paciente, novo.idade_paciente, novo.peso_paciente,
        novo.altura_paciente, novo.tipo_sanguineo_paciente, novo.prioridade_paciente,
        novo.orgao_necessario_paciente, novo.disponibilidade_paciente);
    fclose(arquivo);
    fprintf(arquivo_acesso, "ID: %d\n SENHA: %d", novo.id_paciente, novo.idade_paciente);
    fclose(arquivo_acesso);
    printf("Paciente cadastrado com sucesso\n");
}
void excluir_paciente() { //deleta o paciente do arquivo
    int busca_id;
    printf("Digite o ID do paciente que voce quer excluir.\n");
    if (scanf("%d", &busca_id) != 1) {
        limpar_entrada_padrao();
        printf("ID invalido.\n");
        return;
    }

    struct doacao *historico = NULL;
    int total_doacoes = carregar_historico_doacoes(&historico);
    if (total_doacoes < 0) {
        printf("Nao foi possivel verificar o historico de doacoes. Exclusao cancelada.\n");
        return;
    }
    for (int i = 0; i < total_doacoes; i++) {
        if (historico[i].id_paciente == busca_id) {
            free(historico);
            printf("Paciente vinculado a uma doacao registrada. Exclusao cancelada.\n");
            return;
        }
    }
    free(historico);
    FILE *original = fopen("dados/dados_pacientes.txt", "r");
    if (original == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    FILE *temporario = fopen("dados/temporario_paciente.txt", "w");
    if (temporario == NULL) {
        printf("Erro ao criar arquivo temporario.\n");
        fclose(original);
        return;
    }
    struct paciente p;
    int encontrou = 0;
    while (fscanf(original, " ID: %d", &p.id_paciente) == 1) {
        fscanf(original, " %49[^\n]", p.nome_paciente);
        fscanf(original, "%d", &p.idade_paciente);
        fscanf(original, "%d", &p.peso_paciente);
        fscanf(original, "%d", &p.altura_paciente);
        fscanf(original, "%9s", p.tipo_sanguineo_paciente);
        fscanf(original, "%d", &p.prioridade_paciente);
        fscanf(original, "%19s", p.orgao_necessario_paciente);
        fscanf(original, "%19s", p.disponibilidade_paciente);
        if (p.id_paciente == busca_id) {
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n%s\n%d\n%d\n%d\n%s\n%d\n%s\n%s\n",
                p.id_paciente, p.nome_paciente, p.idade_paciente, p.peso_paciente,
                p.altura_paciente, p.tipo_sanguineo_paciente, p.prioridade_paciente,
                p.orgao_necessario_paciente, p.disponibilidade_paciente);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("dados/dados_pacientes.txt");
        rename("dados/temporario_paciente.txt", "dados/dados_pacientes.txt");
        printf("Paciente excluido com sucesso.\n");
    }else {
        remove("dados/temporario_paciente.txt");
        printf("Paciente nao encontrado.\n");
    }
}
int selecionar_paciente() { // Recebe o ID do paciente para busca
    int id_paciente = ler_inteiro("Digite o ID do paciente: \n");
    if (id_paciente <= 0) {
        printf("ID invalido! Digite um numero positivo.\n");
        return -1;
    }
    struct paciente paciente;
    if (buscar_paciente(id_paciente, &paciente)) {
        printf("Paciente encontrado!!\n");
        exibir_dados_paciente(id_paciente);
    }else {
        printf("ID de paciente nao encontrado!!!\n");
    }
    return id_paciente;
}

void exibir_dados_paciente(int ID) { //Se o paciente existir ele armazena os dados no struct paciente e salva
    struct paciente paciente;
    if (buscar_paciente(ID, &paciente)) {
        printf("Nome: %s\n", paciente.nome_paciente);
        printf("Idade: %d\n", paciente.idade_paciente);
        printf("Peso: %d\n", paciente.peso_paciente);
        printf("Altura: %d\n", paciente.altura_paciente);
        printf("Tipo sanguineo: %s\n", paciente.tipo_sanguineo_paciente);
        printf("Prioridade: %d\n", paciente.prioridade_paciente);
        printf("Orgao: %s\n", paciente.orgao_necessario_paciente);
        printf("Disponibilidade: %s\n", paciente.disponibilidade_paciente);
    }
}
bool buscar_paciente(int ID, struct paciente *paciente) { // Procura o ID do paciente no arquivo e verifica se ele existe
    FILE *arquivo= fopen("dados/dados_pacientes.txt", "r");

    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }

    int id_usuario_paciente;

    while ((fscanf(arquivo, " ID: %d", &id_usuario_paciente)) == 1 ) {
        if (id_usuario_paciente == ID) {
            paciente->id_paciente = ID;
            fscanf(arquivo, " %49[^\n]", paciente->nome_paciente);
            fscanf(arquivo, "%d", &paciente->idade_paciente);
            fscanf(arquivo, "%d", &paciente->peso_paciente);
            fscanf(arquivo, "%d", &paciente->altura_paciente);
            fscanf(arquivo, "%9s", paciente->tipo_sanguineo_paciente);
            fscanf(arquivo, "%d", &paciente->prioridade_paciente);
            fscanf(arquivo, "%19s", paciente->orgao_necessario_paciente);
            fscanf(arquivo, "%19s", paciente->disponibilidade_paciente);
            fclose(arquivo);
            return true;
        }else {
            fscanf(arquivo, " %*49[^\n] %*d %*d %*d %*9s %*d %*19s %*19s");
        }
    }
    fclose(arquivo);
    return false;
}
void editar_cadastro_paciente() { // modifica cadastro paciente
    int busca_id;
    printf("Digite o ID do paciente para editar: ");
    scanf("%d", &busca_id);
    struct paciente p;
    if (!buscar_paciente(busca_id, &p)) {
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
    escolha_modificacao = ler_inteiro("opcao: ");
    while (escolha_modificacao !=1 && escolha_modificacao !=2 && escolha_modificacao !=3 && escolha_modificacao !=4 && escolha_modificacao !=5 && escolha_modificacao !=6 && escolha_modificacao !=7 && escolha_modificacao != 8 && escolha_modificacao != 0) {
        escolha_modificacao = ler_inteiro("Escolha uma opcao valida");
    }
    if (escolha_modificacao == 0) {
        printf("Edicao cancelada.\n");
        return;
    }

    switch (escolha_modificacao) {
        case 1: {
            limpar_entrada_padrao();
            printf("Nome(Alteracao): ");
            if (fgets(p.nome_paciente, sizeof(p.nome_paciente), stdin)){
                p.nome_paciente[strcspn(p.nome_paciente, "\r\n")] = '\0';
            }
            break;
        }
        case 2:
            p.idade_paciente = ler_inteiro("Idade(Alteracao): ");
            break;
        case 3:
            p.peso_paciente = ler_inteiro("Peso(Alteracao): ");
            break;
        case 4:
            p.altura_paciente = ler_inteiro("Altura(Alteracao): ");
            break;
        case 5:
            printf("Tipo Sanguineo(Alteracao): ");
            scanf("%9s", p.tipo_sanguineo_paciente);
            break;
        case 6:
            printf("Orgao necessario (alteracao): ");
            scanf("%19s", p.orgao_necessario_paciente);
            break;
        case 7:
            p.prioridade_paciente = ler_inteiro("Prioridade(Alteracao): ");
            break;
        case 8:
            printf("Disponibilidade(Alteracao): ");
            scanf("%19s", p.disponibilidade_paciente);
            break;
    }
    salvar_alteracao_paciente(&p);
    printf("Alteracao de cadastro concluida com sucesso\n");
}
void salvar_alteracao_paciente(struct paciente *atualizado) {
    // salva as alteracoes de dados realizados
    struct paciente paciente;
    FILE *original = fopen("dados/dados_pacientes.txt","r");
    FILE *temporario = fopen("dados/dados_pacientes.tmp", "w");
    if (original == NULL || temporario == NULL) {
        printf("Erro ao abrir os arquivos.\n");
        if (original != NULL) fclose(original);
        if (temporario != NULL) fclose(temporario);
        return;
    }
    int encontrou = 0;
    while (fscanf(original, " ID: %d",  &paciente.id_paciente) == 1) {
        fscanf(original, " %49[^\n]", paciente.nome_paciente);
        fscanf(original, "%d", &paciente.idade_paciente);
        fscanf(original, "%d", &paciente.peso_paciente);
        fscanf(original, "%d", &paciente.altura_paciente);
        fscanf(original, "%9s", paciente.tipo_sanguineo_paciente);
        fscanf(original, "%d", &paciente.prioridade_paciente);
        fscanf(original, "%19s", paciente.orgao_necessario_paciente);
        fscanf(original, "%19s", paciente.disponibilidade_paciente);
        if (paciente.id_paciente == atualizado->id_paciente) {
            fprintf(temporario, "ID: %d\n", atualizado->id_paciente);
            fprintf(temporario, "%s\n", atualizado->nome_paciente);
            fprintf(temporario, "%d\n", atualizado->idade_paciente);
            fprintf(temporario, "%d\n", atualizado->peso_paciente);
            fprintf(temporario, "%d\n", atualizado->altura_paciente);
            fprintf(temporario, "%s\n", atualizado->tipo_sanguineo_paciente);
            fprintf(temporario, "%d\n", atualizado->prioridade_paciente);
            fprintf(temporario, "%s\n", atualizado->orgao_necessario_paciente);
            fprintf(temporario, "%s\n", atualizado->disponibilidade_paciente);
            encontrou = 1;
        }else {
            fprintf(temporario, "ID: %d\n", paciente.id_paciente);
            fprintf(temporario, "%s\n", paciente.nome_paciente);
            fprintf(temporario, "%d\n", paciente.idade_paciente);
            fprintf(temporario, "%d\n", paciente.peso_paciente);
            fprintf(temporario, "%d\n", paciente.altura_paciente);
            fprintf(temporario, "%s\n", paciente.tipo_sanguineo_paciente);
            fprintf(temporario, "%d\n", paciente.prioridade_paciente);
            fprintf(temporario, "%s\n", paciente.orgao_necessario_paciente);
            fprintf(temporario, "%s\n", paciente.disponibilidade_paciente);
        }
    }
    fclose(original);
    fclose(temporario);
    if (encontrou) {
        remove("dados/dados_pacientes.txt");
        rename("dados/dados_pacientes.tmp", "dados/dados_pacientes.txt");
        printf("Alteracao de cadastro concluida com sucesso!\n");
    }else{
        remove("dados/dados_pacientes.tmp");
        printf("Paciente nao encontrado.\n");
    }
}
void buscar_paciente_por_nome() {
    FILE *arquivo = fopen("dados/dados_pacientes.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    char nome_busca[50];
    printf("Digite o nome do paciente: ");
    if (scanf(" %49[^\n]", nome_busca) != 1) {
        fclose(arquivo);
        return;
    }
    struct paciente p;
    int encontrou = 0;
    printf("\n=== BUSCA POR NOME ===\n");
    while (fscanf(arquivo, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s",
        &p.id_paciente, p.nome_paciente, &p.idade_paciente, &p.peso_paciente,
        &p.altura_paciente, p.tipo_sanguineo_paciente, &p.prioridade_paciente, p.orgao_necessario_paciente,
        p.disponibilidade_paciente) == 9) {
        if (contem_nome(p.nome_paciente, nome_busca)) {
            printf("ID: %d | Nome: %s | Idade: %d |  Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
            p.id_paciente, p.nome_paciente, p.idade_paciente, p.tipo_sanguineo_paciente, p.prioridade_paciente, p.orgao_necessario_paciente,
            p.disponibilidade_paciente);
            encontrou++;
        }
    }
    fclose(arquivo);
    if (encontrou == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
}
void meus_dados_paciente(int meu_id) { // recebe o id inserido no acesso do usuario e realiza coleta de dados para reconhecer qual usuario logador e mostrar os dados
    struct paciente paciente;
    buscar_paciente(meu_id, &paciente);
    exibir_dados_paciente(meu_id);
}
