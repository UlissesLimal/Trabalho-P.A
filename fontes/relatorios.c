//
// Criado por uliss em 30/11/26.
//
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../headers/funcoes_usuarios.h"
#include "../headers/relatorios.h"
#include "../headers/doacoes.h"
#include "../headers/Funcao_filas.h"
//que Deus abençoe esse codigo
void calcular_media(void) {
    FILE *arq_doadores = fopen("dados/dados_doadores.txt", "r");
    int total_doadores = 0;
    int soma_idade_d = 0, soma_peso_d = 0, soma_altura_d = 0;
    if (arq_doadores != NULL) {
        struct dados_doador d;
        while (fscanf(arq_doadores, " ID: %d", &d.ID) == 1) {
            fscanf(arq_doadores, " %49[^\n]", d.nome);
            fscanf(arq_doadores, "%d", &d.idade);
            fscanf(arq_doadores, "%d", &d.peso);
            fscanf(arq_doadores, "%d", &d.altura);
            fscanf(arq_doadores, "%9s", d.tipo_sanguineo);
            fscanf(arq_doadores, "%d", &d.prioridade);
            fscanf(arq_doadores, "%19s", d.orgao_necessario);
            fscanf(arq_doadores, "%19s", d.disponibilidade_doador);
            soma_idade_d = soma_idade_d + d.idade;
            soma_peso_d = soma_peso_d + d.peso;
            soma_altura_d = soma_altura_d + d.altura;
            total_doadores++;
        }
        fclose(arq_doadores);
    }
   FILE *arq_pacientes = fopen("dados/dados_pacientes.txt", "r");
   int total_pacientes = 0;
   int soma_idade_p = 0, soma_peso_p = 0, soma_altura_p = 0;
   if (arq_pacientes != NULL) {
       struct paciente p;
       while (fscanf(arq_pacientes, " ID: %d", &p.id_paciente) == 1) {
           fscanf(arq_pacientes, " %49[^\n]", p.nome_paciente);
           fscanf(arq_pacientes, "%d", &p.idade_paciente);
           fscanf(arq_pacientes, "%d", &p.peso_paciente);
           fscanf(arq_pacientes, "%d", &p.altura_paciente);
           fscanf(arq_pacientes, "%9s", p.tipo_sanguineo_paciente);
           fscanf(arq_pacientes, "%d", &p.prioridade_paciente);
           fscanf(arq_pacientes, "%19s", p.orgao_necessario_paciente);
           fscanf(arq_pacientes, "%19s", p.disponibilidade_paciente);
           soma_idade_p = soma_idade_p + p.idade_paciente;
           soma_peso_p = soma_peso_p + p.peso_paciente;
           soma_altura_p = soma_altura_p + p.altura_paciente;
           total_pacientes++;
       }
       fclose(arq_pacientes);
   }
   FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    float media_idade_d = 0;
    float media_peso_d = 0;
    float media_altura_d = 0;

    fprintf(relatorio, "\n=== RELATORIO DE MEDIAS ===\n\n");
    fprintf(relatorio, "--- Doadores (Total: %d) ---\n", total_doadores);
    if (total_doadores > 0) {
        media_idade_d = (float)soma_idade_d / total_doadores;
        media_peso_d = (float)soma_peso_d / total_doadores;
        media_altura_d = (float)soma_altura_d / total_doadores;
        printf("Media de idade dos doadores: %.2f\n", media_idade_d);
        printf("Media de peso dos doadores: %.2f\n", media_peso_d);
        printf("Media de altura dos doadores: %.2f\n", media_altura_d);
        fprintf(relatorio, "Media de idade: %.2f\n", media_idade_d);
        fprintf(relatorio, "Media de peso: %.2f\n", media_peso_d);
        fprintf(relatorio, "Media de altura: %.2f\n", media_altura_d);
    }else {
        fprintf(relatorio, "Nenhum doador cadastrado para calcular media.\n");
    }
    float media_idade_p = 0;
    float media_peso_p = 0;
    float media_altura_p = 0;
    fprintf(relatorio, "\n--- Pacientes (Total: %d) ---\n", total_pacientes);
    if (total_pacientes > 0) {
        media_idade_p = (float)soma_idade_p / total_pacientes;
        media_peso_p = (float)soma_peso_p / total_pacientes;
        media_altura_p = (float)soma_altura_p / total_pacientes;
        printf("Media de idade dos pacientes: %.2f\n", media_idade_p);
        printf("Media de peso dos pacientes: %.2f\n", media_peso_p);
        printf("Media de altura dos pacientes: %.2f\n", media_altura_p);
        fprintf(relatorio, "Media de idade: %.2f\n", media_idade_p);
        fprintf(relatorio, "Media de peso: %.2f\n", media_peso_p);
        fprintf(relatorio, "Media de altura: %.2f\n", media_altura_p);
    }else {
        fprintf(relatorio, "Nenhum paciente cadastrado para calcular media.\n");
    }
    fclose(relatorio);
    //printf("Medias adicionadas com sucesso!\n");
}
void doadores_por_orgao() {
    FILE *arq_doadores = fopen("dados/dados_doadores.txt", "r");
    FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        if (arq_doadores != NULL) {
            fclose(arq_doadores);
        }
        return;
    }
    fprintf(relatorio, "\n=== TOTAL DE DOADORES POR ORGAO ===\n\n");
    if (arq_doadores == NULL) {
        fprintf(relatorio, "Nenhum doador cadastrado.\n");
        fclose(relatorio);
        return;
    }
    char orgaos [100][20];
    int contagens[100] = {0};
    int qtd_orgaos = 0;
    int total_doadores = 0;
    struct dados_doador d;
    while (fscanf(arq_doadores, " ID: %d", &d.ID) == 1) {
        fscanf(arq_doadores, " %49[^\n]", d.nome);
        fscanf(arq_doadores, "%d", &d.idade);
        fscanf(arq_doadores, "%d", &d.peso);
        fscanf(arq_doadores, "%d", &d.altura);
        fscanf(arq_doadores, "%9s", d.tipo_sanguineo);
        fscanf(arq_doadores, "%d", &d.prioridade);
        fscanf(arq_doadores, "%19s", d.orgao_necessario);
        fscanf(arq_doadores, "%19s", d.disponibilidade_doador);
        int indice = -1;
        for (int i = 0; i<qtd_orgaos; i++) {
            if (comparar_sem_distinguir_maiusculas(orgaos[i], d.orgao_necessario) == 0) {
                indice = i;
                break;
            }
        }
        if (indice != -1) {
            contagens[indice]++;
        }else if (qtd_orgaos < 100) {
            strcpy(orgaos[qtd_orgaos], d.orgao_necessario);
            contagens[qtd_orgaos] = 1;
            qtd_orgaos++;
        }
        total_doadores++;
    }
    printf("A quatidade de orgaos e: %d\n", qtd_orgaos);
    printf("A quantidade total de doadores e: %d\n", total_doadores);
    fclose(arq_doadores);
    if (total_doadores > 0) {
        for (int i = 0; i<qtd_orgaos; i++) {
            fprintf(relatorio, "%s: %d\n", orgaos[i], contagens[i]);
            printf("%s: %d\n", orgaos[i], contagens[i]);
        }
        fprintf(relatorio, "\nTotal de doadores: %d\n", total_doadores);
    }else {
        fprintf(relatorio, "Nenhum doador cadastrado.\n");
    }
    fclose(relatorio);
    //printf("Relatorio por orgao gerado.\n");
}
void tabela_receptores() {
    FILE *arq_pacientes = fopen("dados/dados_pacientes.txt", "r");
    FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        if (arq_pacientes != NULL) {
            fclose(arq_pacientes);
            return;
        }
    }
    fprintf(relatorio, "\n=== TABELA DE RECEPTORES POR ORGAO E TIPO SANGUINEO ===\n\n");
    if (arq_pacientes == NULL) {
        printf("Nenhum receptor cadastrado.\n");
        fprintf(relatorio, "Nenhum receptor cadastrado.\n");
        fclose(relatorio);
        return;
    }
    char orgaos[100][20];
    char tipos[100][10];
    int contagens[100] = {0};
    int qtd_combinacoes = 0;
    int total_receptores = 0;
    struct paciente p;
    while (fscanf(arq_pacientes, " ID: %d", &p.id_paciente) == 1) {
        fscanf(arq_pacientes, " %49[^\n]", p.nome_paciente);
        fscanf(arq_pacientes, "%d", &p.idade_paciente);
        fscanf(arq_pacientes, "%d", &p.peso_paciente);
        fscanf(arq_pacientes, "%d", &p.altura_paciente);
        fscanf(arq_pacientes, "%9s", p.tipo_sanguineo_paciente);
        fscanf(arq_pacientes, "%d", &p.prioridade_paciente);
        fscanf(arq_pacientes, "%19s", p.orgao_necessario_paciente);
        fscanf(arq_pacientes, "%19s", p.disponibilidade_paciente);
        int indice = -1;
        for (int i = 0; i<qtd_combinacoes; i++) {
            if (comparar_sem_distinguir_maiusculas(orgaos[i], p.orgao_necessario_paciente) == 0 &&
                comparar_sem_distinguir_maiusculas(tipos[i], p.tipo_sanguineo_paciente) == 0) {
                indice = i;
                break;
            }
        }
        if (indice != -1) {
            contagens[indice]++;
        }else if (qtd_combinacoes < 100) {
            strcpy(orgaos[qtd_combinacoes], p.orgao_necessario_paciente);
            strcpy(tipos[qtd_combinacoes], p.tipo_sanguineo_paciente);
            contagens[qtd_combinacoes] = 1;
            qtd_combinacoes++;
        }
        total_receptores++;
}
    fclose(arq_pacientes);
    if (total_receptores > 0) {
        printf("%20s | %10s | %s\n", "Orgao", "Tipo Sanguineo", "Quantidade");
        printf("----------------------------------------------\n");
        fprintf(relatorio, "20s | %15s | %s\n", "Orgao", "Tipo Sanguineo", "Quantidade");
        fprintf(relatorio, "-----------------------------------------------\n");
        for (int i = 0; i<qtd_combinacoes; i++) {
            printf("%20s | %10s | %d\n", orgaos[i], tipos[i], contagens[i]);
            fprintf(relatorio, "%20s | %10s | %d\n", orgaos[i], tipos[i], contagens[i]);
        }
    }else {
            printf("Nenhum receptor cadastrado.\n");
            fprintf(relatorio, "Nenhum receptor cadastrado.\n");
        }
        fclose(relatorio);
       // printf("\nTabela de receptores salva com sucesso!\n");
    }
void orgao_mais_aguardado() {
    FILE *arq_pacientes = fopen("dados/dados_pacientes.txt", "r");
    FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        if (arq_pacientes != NULL) {
            fclose(arq_pacientes);
            return;
        }
    }
    printf("\n=== ORGAO MAIS AGUARDADO PELOS RECEPTORES ===\n\n");
    fprintf(relatorio, "\n=== ORGAO MAIS AGUARDADO PELOS RECEPTORES ===\n\n");
    if (arq_pacientes == NULL) {
        printf("Nenhum receptor cadastrado.\n");
        fprintf(relatorio, "Nenhum receptor cadastrado.\n");
        fclose(relatorio);
        return;
    }
    char orgaos[100][20];
    int contagens[100] = {0};
    int qtd_orgaos = 0;
    struct paciente p;
    while (fscanf(arq_pacientes, " ID: %d", &p.id_paciente) == 1) {
        fscanf(arq_pacientes, " %49[^\n]", p.nome_paciente);
        fscanf(arq_pacientes, "%d", &p.idade_paciente);
        fscanf(arq_pacientes, "%d", &p.peso_paciente);
        fscanf(arq_pacientes, "%d", &p.altura_paciente);
        fscanf(arq_pacientes, "%9s", p.tipo_sanguineo_paciente);
        fscanf(arq_pacientes, "%d", &p.prioridade_paciente);
        fscanf(arq_pacientes, "%19s", p.orgao_necessario_paciente);
        fscanf(arq_pacientes, "%19s", p.disponibilidade_paciente);
        int indice = -1;
        for (int i = 0; i<qtd_orgaos; i++) {
            if (comparar_sem_distinguir_maiusculas(orgaos[i], p.orgao_necessario_paciente) == 0) {
                indice = i;
                break;
            }
        }
        if (indice != -1) {
            contagens[indice]++;
        }else if (qtd_orgaos < 100) {
            strcpy(orgaos[qtd_orgaos], p.orgao_necessario_paciente);
            contagens[qtd_orgaos] = 1;
            qtd_orgaos++;
        }
    }
    fclose(arq_pacientes);
    if (qtd_orgaos > 0) {
        int maior_indice = 0;
        for (int i = 1; i<qtd_orgaos; i++) {
            if (contagens[i] > contagens[maior_indice]){
                maior_indice = i;
            }
        }
        printf("Orgao mais aguardado: %s (%d receptores)\n", orgaos[maior_indice],
            contagens[maior_indice]);
        fprintf(relatorio, "Orgao mais aguardado: %s (%d receptores)\n", orgaos[maior_indice],
            contagens[maior_indice]);
    }else {
        printf("Nenhum receptor cadastrado.\n");
        fprintf(relatorio, "Nenhum receptor cadastrado.\n");
    }
    fclose(relatorio);
    //printf("Relatorio de orgao mais aguardado salvo.\n");
}
void total_doacoes_realizadas() {
    FILE *arq_doacoes = fopen("dados/doacoes.txt", "r");
    FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        if (arq_doacoes != NULL) {
            fclose(arq_doacoes);
            return;
        }
    }
    printf("\n=== NUMERO TOTAL DE DOACOES REALIZADAS ===\n\n");
    fprintf(relatorio, "\n=== NUMERO TOTAL DE DOACOES REALIZADAS ===\n\n");
    if (arq_doacoes == NULL) {
        printf("Nenhuma doacao registrada.\n");
        fprintf(relatorio, "Nenhuma doacao registrada.\n");
        fclose(relatorio);
        return;
    }
    char linha[256];
    int total_doacoes = 0;
    while (fgets(linha, sizeof(linha), arq_doacoes) != NULL) {
        linha[strcspn(linha, "\r\n")] = '\0';
        int tem_conteudo = 0;
        for (size_t i = 0; linha[i] != '\0'; i++) {
            if (linha[i] != ' ' && linha[i] != '\t') {
                tem_conteudo = 1;
                break;
            }
        }
        if (tem_conteudo) {
            total_doacoes++;
        }
    }
    fclose(arq_doacoes);
    printf("Total de doacoes realizadas: %d\n", total_doacoes);
    fprintf(relatorio, "Total de doacoes realizadas: %d\n", total_doacoes);
    fclose(relatorio);
    //printf("Total de doacoes salvo com sucesso!\n");
}
void total_receptores_aguardando() {
    FILE *relatorio = fopen("dados/relatorios.txt", "a");
    if (relatorio == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    printf("\n=== NUMERO DE RECEPTORES AGUARDANDO ===\n\n");
    fprintf(relatorio, "\n=== NUMERO DE RECEPTORES AGUARDANDO ===\n\n");
    FILE *arq_pacientes = fopen("dados/dados_pacientes.txt", "r");
    int aguardando = 0;
    if (arq_pacientes != NULL) {
        struct paciente p;
        while (fscanf(arq_pacientes, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
                      &p.id_paciente, p.nome_paciente, &p.idade_paciente, &p.peso_paciente,
                      &p.altura_paciente, p.tipo_sanguineo_paciente, &p.prioridade_paciente,
                      p.orgao_necessario_paciente, p.disponibilidade_paciente) == 9) {
            if (comparar_sem_distinguir_maiusculas(p.disponibilidade_paciente, "Disponivel") == 0) {
                aguardando++;
            }
        }
        fclose(arq_pacientes);
    }

    printf("Receptores aguardando: %d\n", aguardando);
    fprintf(relatorio, "Receptores aguardando: %d\n", aguardando);
    fclose(relatorio);
    //printf("Total de receptores aguardando salvo com sucesso!\n");
}

void gerar_relatorios() {
    calcular_media();
    doadores_por_orgao();
    tabela_receptores();
    orgao_mais_aguardado();
    total_doacoes_realizadas();
    total_receptores_aguardando();
}
