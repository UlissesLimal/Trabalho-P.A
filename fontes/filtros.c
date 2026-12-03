//
// Criado por Enzo em 01/12/26.
//
#include <stdio.h>
#include "../headers/funcoes_usuarios.h"
#include "../headers/filtros.h"

#include "doacoes.h"

void filtrar_por_tipo_sanguineo() {
    char sangue_busca[10];
    printf("Digite o tipo sanguineo: \n");
   if (scanf(" %9s", sangue_busca) !=1) {
       printf("Erro ao ler tipo sanguineo!\n");
       return;
   }
    if (!validar_tipo_sanguineo(sangue_busca)) {
        printf("Tipo sanguineo nao valido!\n");
        return;
    }
    //------RECEPTORES------
    FILE *arq_pac = fopen("dados/dados_pacientes.txt", "r");
    struct paciente p;
    int achou_pac = 0;
    printf("\n=== RECEPTORES (%s) ===\n", sangue_busca);
    if (arq_pac != NULL) {
        while (fscanf(arq_pac, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s",
            &p.id_paciente, p.nome_paciente, &p.idade_paciente, &p.peso_paciente,
            &p.altura_paciente, p.tipo_sanguineo_paciente, &p.prioridade_paciente, p.orgao_necessario_paciente,
            p.disponibilidade_paciente) == 9) {
            if (comparar_sem_distinguir_maiusculas(p.tipo_sanguineo_paciente, sangue_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
                    p.id_paciente, p.nome_paciente, p.tipo_sanguineo_paciente, p.prioridade_paciente, p.orgao_necessario_paciente,
                    p.disponibilidade_paciente);
                achou_pac++;
            }
            }
        fclose(arq_pac);
    }
    if (achou_pac == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
    //--------DOADORES---------
    FILE *arq_don = fopen("dados/dados_doadores.txt", "r");
    int id_d, idade_d, peso_d, altura_d, prioridade_d;
    char nome_d[50], sangue_d[10], orgao_d[20], situacao_d[20];
    int achou_don = 0;
    printf("\n=== DOADORES (%s) ===\n", sangue_busca);
    if (arq_don != NULL) {
        while (fscanf(arq_don, " ID: %d\n%49[^\n]\n%d\n%d\n%d\n%9s\n%d\n%19s\n%19s", &id_d,
            nome_d, &idade_d, &peso_d, &altura_d, sangue_d, &prioridade_d, orgao_d, situacao_d) == 9) {
            if (comparar_sem_distinguir_maiusculas(sangue_d, sangue_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Orgao: %s | Situação: %s\n", id_d, nome_d, sangue_d, orgao_d, situacao_d);
                achou_don++;
            }
            }
        fclose(arq_don);
    }
    if (achou_don == 0) {
        printf("Nenhum doador encontrado.\n");
    }
}
void filtrar_por_situacao() {
    char situacao_busca[20];
    printf("Digite a situação (Disponivel/Indisponivel): \n");
    if (scanf(" %19s", situacao_busca) != 1) {
        printf("Erro ao ler a situação!\n");
        return;
    }
    if (comparar_sem_distinguir_maiusculas(situacao_busca, "Disponivel") != 0 &&
        comparar_sem_distinguir_maiusculas(situacao_busca, "Indisponivel") != 0 ) {
        printf("Situação inválida! Digite Disponivel ou Indisponivel\n");
        return;
    }
    //RECEPTORES
    FILE *arq_pac = fopen("dados/dados_pacientes.txt", "r");
    struct paciente p;
    int achou_pac = 0;
    printf("\n=== RECEPTORES COM SITUAÇÃO (%s) ===\n", situacao_busca);
    if (arq_pac != NULL) {
        while (fscanf(arq_pac, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
            &p.id_paciente, p.nome_paciente, &p.idade_paciente, &p.peso_paciente,
            &p.altura_paciente, p.tipo_sanguineo_paciente, &p.prioridade_paciente, p.orgao_necessario_paciente,
            p.disponibilidade_paciente) == 9) {
            if (comparar_sem_distinguir_maiusculas(p.disponibilidade_paciente, situacao_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
                    p.id_paciente, p.nome_paciente, p.tipo_sanguineo_paciente, p.prioridade_paciente, p.orgao_necessario_paciente,
                    p.disponibilidade_paciente);
                achou_pac++;
            }
        }
        fclose(arq_pac);
    }
    if (achou_pac == 0) {
        printf("Nenhum receptor encontrado.\n");
    }
    FILE *arq_don = fopen("dados/dados_doadores.txt", "r");
    int id_d, idade_d, peso_d, altura_d, prioridade_d;
    char nome_d[50], sangue_d[10], orgao_d[20], situacao_d[20];
    int achou_don = 0;
    printf("\n=== DOADORES COM SITUAÇÃO (%s) ===\n", situacao_busca);
    if (arq_don != NULL) {
        while (fscanf(arq_don, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s", &id_d,
            nome_d, &idade_d, &peso_d, &altura_d, sangue_d, &prioridade_d, orgao_d, situacao_d) == 9) {
            if (comparar_sem_distinguir_maiusculas(situacao_d, situacao_busca) == 0) {
                printf("ID: %d | Nome: %s | Sangue: %s | Orgao: %s | Situação: %s\n", id_d, nome_d, sangue_d, orgao_d, situacao_d);
                achou_don++;
            }
        }
        fclose(arq_don);
    }
    if (achou_don == 0) {
        printf("Nenhum doador encontrado.\n");
    }
}

