//
// Criado por uliss em 13/11/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "../headers/Funcao_filas.h"
#include "../headers/funcoes_usuarios.h"
//que Deus abençoe esse codigo
// DECLARAÇÃO DAS FILAS DE TRANSPLANTE DE CADA ORGÃO
// //Função para inicializar todas as filas do vetor como vazias (NULL)
void inicializar_filas(struct paciente *filas[]) {
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        filas[i] = NULL; // Cada posição do vetor começa sem nenhum paciente
    }
}
//Paciente *filas_de_transplante[TOTAL_ORGAOS]; -> Colocar na função main
// função salvamento
// Vetor de nomes legiveis indexado diretamente pelos valores de TipoOrgao (0 a 4)
static const char *NOMES_ORGAOS[TOTAL_ORGAOS] = {
    "CORACAO",
    "RIM",
    "FIGADO",
    "PULMAO",
    "CORNEA"
};
void carregar_filas(struct paciente *filas[]) {
    if (filas == NULL) return;
    FILE *arquivo = fopen("dados/dados_pacientes.txt", "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo de pacientes");
        return;
    }
    struct paciente dados = {0};
    int total = 0;
    int leitura;
    while ((leitura = fscanf(arquivo," ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
    &dados.id_paciente,
    dados.nome_paciente,
    &dados.idade_paciente,
    &dados.peso_paciente,
    &dados.altura_paciente,
    dados.tipo_sanguineo_paciente,
    &dados.prioridade_paciente,
    dados.orgao_necessario_paciente,
    dados.disponibilidade_paciente)) == 9){
        int tipo_orgao = -1;
        for (int i = 0; i < TOTAL_ORGAOS; i++) {
            if (comparar_sem_distinguir_maiusculas(dados.orgao_necessario_paciente, NOMES_ORGAOS[i]) == 0) {
                tipo_orgao = i;
                break;
            }
        }
        if (tipo_orgao == -1) {
            printf("Orgao invalido no paciente %d.\n", dados.id_paciente);
            continue;
        }
        struct paciente *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            printf("Erro de alocacao de memoria ao carregar paciente.\n");
            break;
        }
        *novo = dados;
        novo->tipo_orgao = (TipoOrgao)tipo_orgao;
        novo->prox = NULL;
        inserir_ordenado(filas, novo->tipo_orgao, novo);
        total++;
    }
    if (ferror(arquivo)) {
        perror("Erro ao ler pacientes");
    } else if (leitura != EOF && leitura != 9) {
        fprintf(stderr, "Registro de paciente invalido: leitura interrompida.\n");
    }
    fclose(arquivo);
    printf("Total de pacientes nas filas sao: %d\n", total);
}

void liberar_filas(struct paciente *filas[]) {
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        while (filas[i] != NULL) {
            struct paciente *atual = filas[i];
            filas[i] = atual->prox;
            free(atual);
        }
    }
}

void salvar_filas(struct paciente *filas[]) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    FILE *arquivo = fopen("dados/salvar_filas.txt", "w");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo para salvamento");
        return;
    }
    int erro = 0;
    for (int i = 0; i < TOTAL_ORGAOS && !erro; i++) {
        struct paciente *atual = filas[i];
        while (atual != NULL) {
            if (fprintf(arquivo, "%d,%s,%d,%d,%d,%s,%d,%s,%s, %d\n",
            atual->id_paciente,
            atual->nome_paciente,
            atual->idade_paciente,
            atual->peso_paciente,
            atual->altura_paciente,
            atual->tipo_sanguineo_paciente,
            atual->prioridade_paciente,
            atual->orgao_necessario_paciente,
            atual->disponibilidade_paciente,
            (int)atual->tipo_orgao) < 0) {
                erro = 1;
                break;
            }
            atual = atual->prox;
        }
    }
    if (fclose(arquivo) == EOF) erro = 1;
    if (erro) fprintf(stderr, "Erro ao salvar filas.\n");
    //else printf("Filas salvas com sucesso!\n");
}
//chamando a função salvamento na função main
//salvar_filas(filas_de_transplante);
void inserir_ordenado(struct paciente *filas[], TipoOrgao orgao, struct paciente *novo_paciente) {
    if (filas == NULL || novo_paciente == NULL || orgao < 0 || orgao >= TOTAL_ORGAOS) {
        return;
    }
    //1. Compara a urgencia do novo paciente com a do primeiro da fila e o inseri como primeiro se//
    //a sua urgencia for maior ou se o primeiro for nulo//
    novo_paciente->prox = NULL;
    struct paciente **inicio_fila = &filas[orgao]; // ATUALIZA A CABEÇA DA FILA
    if (*inicio_fila == NULL || novo_paciente->prioridade_paciente > (*inicio_fila)->prioridade_paciente) {
        novo_paciente->prox = *inicio_fila;
        *inicio_fila = novo_paciente;
        return;
     }
    struct paciente *atual = *inicio_fila;
    //WHILE para caminhar pela lista enquanto houver proximo e a urgencia do proximo for >= à do novo
    while (atual->prox != NULL && atual->prox->prioridade_paciente >= novo_paciente->prioridade_paciente) {
        atual = atual->prox; // O ponteiro avança pro prximo nó
    }
    novo_paciente-> prox = atual->prox; // O novo ponteiro apopnta para quem o antigo atual apontava
    atual->prox= novo_paciente; // O ponteiro atual aponta para o novo paciente
    salvar_filas(filas);
}
void pesquisar_posicao(struct paciente *filas[],int id_usuario) {
    // Verifica se o vetor de filas e valido antes de tentar acessar suas posicoes
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    // Laco externo: percorre cada fila de orgao (de 0 ate TOTAL_ORGAOS - 1)
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        // Aponta para o primeiro paciente da fila do orgao atual
        struct paciente *atual = filas[i];

        // Reinicia o contador de posicao em 1 para cada nova fila de orgao
        int posicao = 1;

        // Laco interno: caminha no por no dentro da fila do orgao 'i' ate o fim (NULL)
        while (atual != NULL) {
            // Compara o ID do paciente atual com o ID que o usuario digitou
            if (atual->id_paciente == id_usuario) {
                printf("\n--- Paciente Encontrado ---\n");
                printf("ID: %d\n", atual->id_paciente);
                printf("Nome: %s\n", atual->nome_paciente);
                printf("Orgao: %s (codigo %d)\n", atual->orgao_necessario_paciente, (int)atual->tipo_orgao);
                printf("Prioridade: %d\n", atual->prioridade_paciente);
                printf("Posicao na fila do orgao: %d\n", posicao);

                // Encerra a funcao imediatamente, pois os IDs sao unicos no sistema
                return;
            }

            // Avanca para o proximo paciente da fila e incrementa a posicao
            atual = atual->prox;
            posicao++;
        }
    }

    // Se saiu dos dois lacos sem dar 'return', o ID nao existe em nenhuma das filas
    printf("Paciente com ID %d nao encontrado em nenhuma fila.\n", id_usuario);
}

// Percorre todas as filas de orgaos e imprime todos os pacientes cadastrados
void imprimir_todos_pacientes(struct paciente *filas[]) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    int total_geral = 0;
    FILE *arquivo = fopen("dados/salvar_filas.txt", "w");
    printf("\n==================== FILAS DE PACIENTES ====================\n");
    // Percorre cada fila de orgao (de CORACAO ate CORNEA)
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        const char *nome_orgao;
        // Valida se o indice 'i' esta dentro do vetor NOMES_ORGAOS
        if (i >= 0 && i < TOTAL_ORGAOS) {
            nome_orgao = NOMES_ORGAOS[i];
        } else {
            nome_orgao = "DESCONHECIDO";
        }
        printf("\n--- Orgao: %s (codigo %d) ---\n", nome_orgao, i);
        struct paciente *atual = filas[i];

        // Se a fila desse orgao estiver vazia, avisa e passa para o proximo
        if (atual == NULL) {
            printf("  Nenhum paciente na fila.\n");
            continue;
        }
        int posicao = 1;
        // Caminha no por no na fila ordenada daquele orgao
        while (atual != NULL) {
            const char *orgao_no;
            // Traduz o enum do paciente com seguranca; se estiver fora da faixa, usa o texto salvo
            if (atual->tipo_orgao >= 0 && atual->tipo_orgao < TOTAL_ORGAOS) {
                orgao_no = NOMES_ORGAOS[atual->tipo_orgao];
            } else {
                orgao_no = atual->orgao_necessario_paciente;
            }
            printf("  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
                   "Sangue: %s | Prioridade: %d | Orgao: %s | Disponibilidade: %s\n",
                   posicao,
                   atual->id_paciente,
                   atual->nome_paciente,
                   atual->idade_paciente,
                   atual->peso_paciente,
                   atual->altura_paciente,
                   atual->tipo_sanguineo_paciente,
                   atual->prioridade_paciente,
                   orgao_no,
                   atual->disponibilidade_paciente);
            if (arquivo != NULL) {
                fprintf(arquivo, "  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
                   "Sangue: %s | Prioridade: %d | Orgao: %s | Disponibilidade: %s\n",
                   posicao,
                   atual->id_paciente,
                   atual->nome_paciente,
                   atual->idade_paciente,
                   atual->peso_paciente,
                   atual->altura_paciente,
                   atual->tipo_sanguineo_paciente,
                   atual->prioridade_paciente,
                   orgao_no,
                   atual->disponibilidade_paciente);
            }
            atual = atual->prox;
            posicao++;
            total_geral++;
        }
    }
    printf("\nTotal geral de pacientes nas filas: %d\n", total_geral);
    printf("==============================================================\n");
}
void imprimir_fila_por_orgao(struct paciente *filas[], TipoOrgao orgao) {
    if (filas == NULL) {
        printf("Filas nao inicializadas.\n");
        return;
    }
    if (orgao < 0 || orgao >= TOTAL_ORGAOS) {
        printf("Orgao invalido.\n");
        return;
    }
    const char *nome_orgao = NOMES_ORGAOS[orgao];
    struct paciente *atual = filas[orgao];
    printf("\n--- Fila de Pacientes: %s (codigo %d) ---\n", nome_orgao, (int)orgao);
    if (atual == NULL) {
        printf("  Nenhum paciente na fila de %s.\n", nome_orgao);
        return;
    }
    int posicao = 1;
    // Percorre a fila ja ordenada por prioridade (e ordem de chegada entre prioridades iguais)
    while (atual != NULL) {
        printf("  %d. ID: %d | Nome: %s | Idade: %d | Peso: %dkg | Altura: %dcm | "
               "Sangue: %s | Prioridade: %d\n",
               posicao,
               atual->id_paciente,
               atual->nome_paciente,
               atual->idade_paciente,
               atual->peso_paciente,
               atual->altura_paciente,
               atual->tipo_sanguineo_paciente,
               atual->prioridade_paciente);
        atual = atual->prox;
        posicao++;
    }
}
void listar_usuarios_ordem_alfabetica() {
    FILE *arquivo = fopen("dados/dados_pacientes.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    struct paciente lista[100];
    int total = 0;
    while (total < 100 &&
           fscanf(arquivo, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
                  &lista[total].id_paciente,
                  lista[total].nome_paciente,
                  &lista[total].idade_paciente,
                  &lista[total].peso_paciente,
                  &lista[total].altura_paciente,
                  lista[total].tipo_sanguineo_paciente,
                  &lista[total].prioridade_paciente,
                  lista[total].orgao_necessario_paciente,
                  lista[total].disponibilidade_paciente) == 9) {
        total++;
    }
    fclose(arquivo);
    if (total == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (comparar_sem_distinguir_maiusculas(lista[j].nome_paciente, lista[j + 1].nome_paciente) > 0) {
                struct paciente aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    printf("\n=== PACIENTES EM ORDEM ALFABETICA ===\n");
    for (int i = 0; i < total; i++) {
        printf("%d. Nome: %s | ID: %d | Idade: %d | Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
               i + 1,
               lista[i].nome_paciente,
               lista[i].id_paciente,
               lista[i].idade_paciente,
               lista[i].tipo_sanguineo_paciente,
               lista[i].prioridade_paciente,
               lista[i].orgao_necessario_paciente,
               lista[i].disponibilidade_paciente);
    }
}
void listar_usuarios_por_codigo() {
    FILE *arquivo = fopen("dados/dados_pacientes.txt", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de pacientes.\n");
        return;
    }
    struct paciente lista[100];
    int total = 0;
    while (total < 100 &&
           fscanf(arquivo, " ID: %d %49[^\n] %d %d %d %9s %d %19s %19s",
                  &lista[total].id_paciente,
                  lista[total].nome_paciente,
                  &lista[total].idade_paciente,
                  &lista[total].peso_paciente,
                  &lista[total].altura_paciente,
                  lista[total].tipo_sanguineo_paciente,
                  &lista[total].prioridade_paciente,
                  lista[total].orgao_necessario_paciente,
                  lista[total].disponibilidade_paciente) == 9) {
        total++;
    }
    fclose(arquivo);
    if (total == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (lista[j].id_paciente > lista[j + 1].id_paciente) {
                struct paciente aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    printf("\n=== PACIENTES POR CODIGO (ID) ===\n");
    for (int i = 0; i < total; i++) {
        printf("ID: %d | Nome: %s | Idade: %d | Sangue: %s | Prioridade: %d | Orgao: %s | Situação: %s\n",
               lista[i].id_paciente,
               lista[i].nome_paciente,
               lista[i].idade_paciente,
               lista[i].tipo_sanguineo_paciente,
               lista[i].prioridade_paciente,
               lista[i].orgao_necessario_paciente,
               lista[i].disponibilidade_paciente);
    }
}
