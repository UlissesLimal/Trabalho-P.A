//
// Criado por vini em 14/11/2026.
//
#include <locale.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h> //verificacao de estouro
#include "fila_doacoes.h"
#include "Funcao_filas.h"
#include "../headers/doacoes.h"//que Deus abençoe esse codigo
#include "../headers/funcoes_usuarios.h"
int validar_tipo_sanguineo(const char *tipo) {
    if (tipo == NULL) {
        return 0;
    }
    int pos = 1;
    int grupo = toupper((unsigned char)tipo[0]);
    if (grupo == 'A' && toupper((unsigned char)tipo[1]) == 'B') {
        pos = 2;
    }
    else if (grupo != 'A' && grupo != 'B' && grupo != 'O') {
        return 0;
    }
    return (tipo[pos] == '+' || tipo[pos] == '-') && tipo[pos + 1] == '\0';
}
int verificar_compatibilidade(struct paciente *paciente,struct dados_doador *doador) {
    if (paciente == NULL || doador == NULL) {
        return -1;
    }
    const char *sangue_doador = doador->tipo_sanguineo;
    const char *sangue_paciente = paciente->tipo_sanguineo_paciente;
    // Verifica se ambos os tipos sanguineos sao validos
    if (!validar_tipo_sanguineo(sangue_doador) ||
        !validar_tipo_sanguineo(sangue_paciente)) {
        return -1;
        }
    // Identifica o grupo AB
    int grupo_doador = toupper((unsigned char)sangue_doador[0]);
    int grupo_paciente = toupper((unsigned char)sangue_paciente[0]);
    int doador_AB = grupo_doador == 'A' && toupper((unsigned char)sangue_doador[1]) == 'B';
    int paciente_AB = grupo_paciente == 'A' && toupper((unsigned char)sangue_paciente[1]) == 'B';
    // Verifica compatibilidade ABO
    int abo_compativel = grupo_doador == 'O' || paciente_AB || (!doador_AB && grupo_doador == grupo_paciente);
    // Verifica compatibilidade Rh
    int rh_compativel = strchr(sangue_doador, '-') != NULL || strchr(sangue_paciente, '+') != NULL;
    return abo_compativel && rh_compativel;
}
//
//
//verificar
int verificar_doacao(struct paciente *paciente,struct dados_doador *doador) {//verificar a compatibilidade
    if (doador == NULL || paciente == NULL) {
        return -1;
    }
    return verificar_compatibilidade(paciente, doador);
}
int verificar_disponibilidade(struct paciente *paciente, struct dados_doador *doador) {//verificar a disponibilidade
    if (paciente == NULL || doador == NULL) {
        return -1;
    }
    if (comparar_sem_distinguir_maiusculas(doador -> disponibilidade_doador, "Disponivel") == 0 &&
        comparar_sem_distinguir_maiusculas(paciente -> disponibilidade_paciente, "Disponivel") == 0) {
        return 1;
    }
    if (comparar_sem_distinguir_maiusculas(doador -> disponibilidade_doador, "Indisponivel") != 0 &&
        comparar_sem_distinguir_maiusculas(paciente -> disponibilidade_paciente, "Disponivel") != 0) {
        return -1;
        }
    if (comparar_sem_distinguir_maiusculas(doador -> disponibilidade_doador, "Disponivel") == 0 &&
        comparar_sem_distinguir_maiusculas(paciente -> disponibilidade_paciente, "Indisponivel") != 0) {
        return 1;
    }
    return 0;
}
int consultar_compatibilidade(struct paciente *paciente, struct dados_doador *doador) {
    if (doador == NULL || paciente == NULL) {
        printf("Erro: pacinete ou doador não encontrados/nulos!\n");
        return -1;
    }
    int compatibilidade = verificar_doacao(paciente, doador);
    if (compatibilidade == -1) {
        printf("Erro: tipo sanguíneo do paciente ou do doador não encontrados/nulos!\n");
    }else if (compatibilidade == 0) {
        printf("Incompatível: o tipo sanguíneo do paciente é incompatível com o tipo sanguíneo do doador!\n");
    }else {
        printf("Os tipos sanguíneos são compatíveis, uma doação pode acontecer!\n");
    }
        return compatibilidade;
}
int verificar_orgao(struct paciente *paciente, struct dados_doador *doador) { // ver oq isso aq faz
    if (paciente == NULL || doador == NULL) {
        return -1;
    }

    if (comparar_sem_distinguir_maiusculas(paciente->orgao_necessario_paciente,
               doador->orgao_necessario) == 0) {
        return 1;
               }
    return 0;
}
int gerar_id_doacao() {//gerar um id para a doação
    FILE *arquivo = fopen("./dados/doacoes.txt", "r");
    if (arquivo == NULL) {
        return 1;
    }
    int id;
    int maior_id = 0;
    char linha[256];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d;", &id) == 1) {
            if (id > maior_id) {
                maior_id = id;
            }
        }
    }

    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    if (erro_leitura || erro_fechamento == EOF || maior_id == INT_MAX) {
        return -1;
        }
    return maior_id + 1;
}
int salvar_doacao(struct doacao *doacao) {
    if (doacao == NULL) {
        return 0;
    }
    FILE *arquivo = fopen("./dados/doacoes.txt", "a");
    if (arquivo == NULL) {
        return 0;
    }
    int resultado = fprintf(
        arquivo,
        "%d;%d;%d;%s;%lld\n",
        doacao->id_doacao,
        doacao->id_doador,
        doacao->id_paciente,
        doacao->orgao_doado,
        (long long)doacao->data_doacao
    );
    int fechou = fclose(arquivo);
    if (resultado < 0 || fechou == EOF) {
        return 0;
    }
    return 1;
}

int registrar_doacao(struct paciente *paciente, struct dados_doador * doador) {
    if (paciente == NULL || doador == NULL) {
        return -1;
    }
    struct doacao nova_doacao = {0}; // {0} -> inicializa todos os campos da struct com valores 0
    nova_doacao.id_doacao = gerar_id_doacao();
    if (nova_doacao.id_doacao <= 0) {
        return 0;
    }
    nova_doacao.id_paciente = paciente -> id_paciente;
    nova_doacao.id_doador = doador -> ID;
    if (strlen(doador -> orgao_necessario) >= sizeof(nova_doacao.orgao_doado)) {
        return 0;
    }
    strcpy(nova_doacao.orgao_doado, doador -> orgao_necessario);
    nova_doacao.data_doacao = time(NULL);
    if (nova_doacao.data_doacao == (time_t)-1) {
        return 0;
    }
    if (salvar_doacao(&nova_doacao) != 1) {
        return 0;
    }
    return 1;
}
ResultadoDoacao realizar_doacao(struct paciente *paciente, struct dados_doador *doador) {//dar retorno correspondente aos problemas apresentados
    if (paciente == NULL || doador ==NULL) {
        return DOACAO_ERRO_ARGUMENTOS;
    }
    int disponibilidade = verificar_disponibilidade(paciente, doador);
    if (disponibilidade == 0) {
        return DOACAO_INDISPONIVEL;
    }
    if (disponibilidade != 1) {
        return DOACAO_SITUACAO_INVALIDA;
    }
    int compatibilidade = verificar_doacao(paciente, doador);
    if (compatibilidade == 0) {
        return DOACAO_SANGUE_INCOMPATIVEL;
    }
    if (compatibilidade != 1) {
        return DOACAO_ERRO_TIPO_SANGUINEO;
    }
    int orgao = verificar_orgao(paciente, doador);
    if (orgao == 0) {
        return DOACAO_ORGAO_INCOMPATIVEL;
    }
    if (orgao != 1) {
        return DOACAO_ERRO_ORGAO;
    }
    int duplicada = doacao_ja_registrada(doador);//impedir que aconteçam mais de uma doação igual
    if (duplicada == 1) {
        return DOACAO_JA_REGISTRADA;
    }
    if (duplicada == -1) {
        return DOACAO_ERRO_REGISTRO;
    }
    if (registrar_doacao(paciente, doador) != 1) {
        return DOACAO_ERRO_REGISTRO;
    }
    strcpy(doador -> disponibilidade_doador, "Indisponivel");
    strcpy(paciente -> disponibilidade_paciente, "Indisponivel");
    salvar_alteracao_dados_doador(doador);
    salvar_alteracao_paciente(paciente);
    return DOACAO_SUCESSO;
}
void exibir_resultado_doacao(ResultadoDoacao resultado) {//diversos casos para o resdoaçâoção feita e os casos para possiveis problemas na doação e eo caapenas um printf para cadsa caso definido na função de cima
    switch (resultado) {
        case DOACAO_SUCESSO:
            printf("Doação realizada com sucesso!\n");
            break;
        case DOACAO_ERRO_ARGUMENTOS:
            printf("Paciente ou Doador inválidos\n");
            break;
        case DOACAO_SITUACAO_INVALIDA:
            printf("Situação de disponibilidade inválido!\n");
            break;
        case DOACAO_INDISPONIVEL:
            printf("Doação indisponível!\n");
            break;
        case DOACAO_ERRO_TIPO_SANGUINEO:
            printf("Tipo sanguíneo inválido!\n");
            break;
        case DOACAO_SANGUE_INCOMPATIVEL:
            printf("Tipo sanguíneo incompatível!\n");
            break;
        case DOACAO_ERRO_ORGAO:
            printf("Órgão inválido!\n");
            break;
        case DOACAO_ORGAO_INCOMPATIVEL:
            printf("Órgão incompátivel!\n");
            break;
        case DOACAO_ERRO_REGISTRO:
            printf("Registro inválido!\n");
            break;
        case DOACAO_JA_REGISTRADA:
            printf("Doação já registrada!\n");
            break;
        default:
            printf("Erro desocnhecido!\n");
            break;
    }
}
int carregar_historico_doacoes(struct doacao **historico_doacoes) {
    *historico_doacoes = NULL;
    FILE *arquivo;
    arquivo = fopen("./dados/doacoes.txt", "r");
    if (arquivo == NULL) {
        printf("Histórico vazio ou não encontrado!\n");
        return -1;
    }
    int i = 0;//contador
    int id_doacao;
    int id_doador;
    int id_paciente;
    char orgao[20];
    long long data;
    int campos_lidos;
    while ((campos_lidos = fscanf(arquivo, "%d;%d;%d;%19[^;];%lld",
                                  &id_doacao, &id_doador, &id_paciente, orgao, &data)) == 5) {
        struct doacao *temporario = realloc(*historico_doacoes, (i+1) * sizeof(struct doacao));//possibilita o registro de multiplos registoros
        if (temporario == NULL) {
            printf("Erro ao alocar memória!\n");
            free(*historico_doacoes);
            *historico_doacoes = NULL;
            fclose(arquivo);
            return -1;
        }
        *historico_doacoes = temporario;
        (*historico_doacoes)[i] = (struct doacao){0};//limpar e preencher a struct
        (*historico_doacoes)[i].id_doacao = id_doacao;
        (*historico_doacoes)[i].id_doador = id_doador;
        (*historico_doacoes)[i].id_paciente = id_paciente;
        snprintf((*historico_doacoes)[i].orgao_doado, sizeof((*historico_doacoes)[i].orgao_doado), "%s", orgao);
        (*historico_doacoes)[i].data_doacao = (time_t)data;
        i++;
    }
    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    if (campos_lidos != EOF || erro_leitura || erro_fechamento == EOF) {
        free(*historico_doacoes);
        *historico_doacoes = NULL;
        return -1;
    }
    if (i == 0) {
        printf("Nenhuma doação registrada!\n");
        return 0;
    }
    return i;
}
int encontrar_paciente_compativel(struct dados_doador *doador, struct paciente *paciente) {
    if (doador == NULL || paciente == NULL || comparar_sem_distinguir_maiusculas(doador -> disponibilidade_doador, "Disponivel") !=0) {
        return -1;
    }
    struct paciente *filas[TOTAL_ORGAOS] ={0};
    carregar_filas(filas);
    int encontrou = 0;
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        while (filas[i] != NULL) {
            struct paciente *atual =filas[i];
            filas[i] = atual->prox;
            if (!encontrou &&
                comparar_sem_distinguir_maiusculas(atual->disponibilidade_paciente, "Disponivel") == 0 &&
                verificar_orgao(atual, doador) == 1 &&
                verificar_doacao(atual, doador) == 1) {
                *paciente = *atual;
                paciente->prox = NULL;
                encontrou = 1;
                }
            free(atual);
        }
    }
    return encontrou;
}
int doacao_ja_registrada(struct dados_doador *doador) {
    FILE *arquivo;
    arquivo = fopen("./dados/doacoes.txt", "r");
    if (arquivo == NULL) {
        return -1;
    }
    char linha[256];
    char orgao[20];
    int id_doador;
    long long data_doacao;
    int resultado = 0;
    while (fgets(linha,sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha,"%*d;%d;%*d;%19[^;];%lld", &id_doador,orgao, &data_doacao) != 3) {
            resultado = -1;
            break;
        }
        if (id_doador == doador->ID && comparar_sem_distinguir_maiusculas(orgao, doador->orgao_necessario) == 0) {
            resultado = 1;
            break;
        }
    }
    if (ferror(arquivo)) {
        resultado = -1;
    }
    if (fclose(arquivo) == EOF) {
        resultado = -1;
    }
    return resultado;
}