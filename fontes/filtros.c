//
// Criado por Enzo em 01/12/26.
//
#include <stdio.h>
#include "doacoes.h"
#include "filtros.h"
#include "funcoes_usuarios.h"
//que Deus abençoe esse codigo
typedef enum {
    NOME,
    TIPO_SANGUINEO,
    SITUACAO
} CriterioBusca;
static void filtrar_cadastros(bool doadores, CriterioBusca criterio, const char *busca) {
    const char *caminho = doadores ? "dados/dados_doadores.txt" : "dados/dados_pacientes.txt";
    const char *grupo = doadores ? "Doadores" : "Pacientes";
    FILE *arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de %s.\n", grupo);
        return;
    }

    int id, idade, prioridade;
    char nome[50], sangue[10], orgao[20], situacao[20];
    const char *campo = nome;
    if (criterio == TIPO_SANGUINEO) {
        campo = sangue;
    } else if (criterio == SITUACAO) {
        campo = situacao;
    }

    bool encontrou = false;
    printf("\n=== %s (%s) ===\n", grupo, busca);
    while (fscanf(arquivo, " ID: %d %49[^\n] %d %*d %*d %9s %d %19s %19s",
                  &id, nome, &idade, sangue, &prioridade, orgao, situacao) == 7) {
        bool corresponde = criterio == NOME
            ? contem_nome(campo, busca)
            : comparar_sem_distinguir_maiusculas(campo, busca) == 0;

        if (corresponde) {
            printf("ID: %d | Nome: %s | Idade: %d | Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
                   id, nome, idade, sangue, prioridade, orgao, situacao);
            encontrou = true;
        }
    }
    fclose(arquivo);

    if (!encontrou) {
        printf("Nenhum %s encontrado.\n", doadores ? "doador" : "paciente");
    }
}

void buscar_por_nome(bool doadores) {
    char nome_busca[50];
    printf("Digite o nome %s: ", doadores ? "do doador" : "do paciente");
    if (scanf(" %49[^\n]", nome_busca) != 1) {
        return;
    }
    limpar_entrada_padrao();
    filtrar_cadastros(doadores, NOME, nome_busca);
}

void filtrar_por_tipo_sanguineo(bool doadores) {
    char sangue_busca[10];
    printf("Digite o tipo sanguineo: ");
    if (scanf(" %9s", sangue_busca) != 1) {
        printf("Erro ao ler tipo sanguineo!\n");
        return;
    }
    limpar_entrada_padrao();
    if (!validar_tipo_sanguineo(sangue_busca)) {
        printf("Tipo sanguineo nao valido!\n");
        return;
    }
    filtrar_cadastros(doadores, TIPO_SANGUINEO, sangue_busca);
}

void filtrar_por_situacao(bool doadores) {
    char situacao_busca[20];
    printf("Digite a situação (Disponivel/Indisponivel): ");
    if (scanf(" %19s", situacao_busca) != 1) {
        printf("Erro ao ler a situação!\n");
        return;
    }
    limpar_entrada_padrao();
    if (comparar_sem_distinguir_maiusculas(situacao_busca, "Disponivel") != 0 &&
        comparar_sem_distinguir_maiusculas(situacao_busca, "Indisponivel") != 0) {
        printf("Situação inválida! Digite Disponivel ou Indisponivel\n");
        return;
    }
    filtrar_cadastros(doadores, SITUACAO, situacao_busca);
}
