//
// Criado por uliss em 12/11/26.
//
#include "../headers/funcoes_acesso.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "funcoes_usuarios.h"
//que Deus abençoe esse codigo
bool autenticar_administrador(const char *caminho, int id, int senha) {
    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) { //se o arquivo nao abrir
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return false;
    }
    int id_arquivo;
    int senha_arquivo;

    while ((fscanf(arquivo, " ID: %d\nSENHA: %d", &id_arquivo, &senha_arquivo)) == 2) { //procura pelo id e senha correspondente inserida se existi
        if (id_arquivo == id && senha_arquivo == senha) {
            break;
        }
    }
    fclose(arquivo);
    return (id_arquivo == id && senha_arquivo == senha);
}
bool autenticar_paciente(const char *caminho_paciente, int id, int senha) {
    //autenticacao de acesso do paciente
    FILE *arquivo = fopen(caminho_paciente, "r");

    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo. \n");
        return false;
    }

    int id_paciente_arquivo;
    int senha_paciente_arquivo;

    while ((fscanf(arquivo, " ID: %d\n SENHA: %d", &id_paciente_arquivo, &senha_paciente_arquivo)) == 2) {
        if (id_paciente_arquivo == id && senha_paciente_arquivo == senha) {
            break;
        }
    }
    fclose(arquivo);
    return (id_paciente_arquivo == id && senha_paciente_arquivo == senha);
}
void entrar_como_administrador() { // autenticacao de acesso do administrador
    int id_administrador;
    int senha_administrador;
    int contador = 0;
    printf("============ Acesso ============\n");
    printf("        (ADMINISTRADOR)\n");
    id_administrador = ler_inteiro("ID: ");
    senha_administrador = ler_inteiro("SENHA(apenas numero): ");
    if (autenticar_administrador("dados/acesso_administradores.txt", id_administrador, senha_administrador)) {
        printf("Acesso realizado com sucesso\n");
    }else {
        printf("ID ou Senha incorreto!!!\n");
        contador = 1 + contador;
        while (contador != 0) {
            printf("Digite um ID e Senha Valido:\n");
            id_administrador = ler_inteiro("ID: ");
            senha_administrador = ler_inteiro("SENHA(apenas numero): ");
            if (autenticar_administrador("dados/acesso_administradores.txt", id_administrador, senha_administrador)) {
                //retorna se o acesso e verdadeiro portanto entra na pagina ou e falso
                printf("Acesso realizado com sucesso\n");
                contador = 0;
            } else {
                continue;
            }
        }
    }
}
int entrar_como_paciente() {
    int id_usuario_paciente;
    int senha_usuario_paciente;
    int contador = 0;
    printf("============ Acesso ============\n");
    printf("          (Paciente)\n");
    printf("Obs: ID -> Seu ID Senha -> Sua Idade\n");
    id_usuario_paciente = ler_inteiro("ID: ");
    senha_usuario_paciente = ler_inteiro("SENHA(apenas numero): ");
    if (autenticar_paciente("dados/acesso_usuarios.txt", id_usuario_paciente, senha_usuario_paciente)) {
        printf("Acesso realizado com sucesso\n");
        return id_usuario_paciente;
    } else {
        printf("ID ou senha incorreto!!\n");
        contador = 1 + contador;
        while (contador != 0) {
            printf("Digite um ID e Senha valido: ");
            id_usuario_paciente = ler_inteiro("ID: ");
            senha_usuario_paciente = ler_inteiro("SENHA(apenas numero): ");
            if (autenticar_paciente("dados/acesso_usuarios.txt", id_usuario_paciente, senha_usuario_paciente)) {
                printf("Acesso realizado com sucessor\n");
                return id_usuario_paciente;
                contador = 0;
            }else {
                continue;
            }
        }
    }
}
