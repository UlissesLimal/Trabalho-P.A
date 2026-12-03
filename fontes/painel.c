#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../headers/funcoes_acesso.h"
#include "../headers/painel.h"
#include "../headers/funcoes_usuarios.h"
#include "../headers/relatorios.h"
#include "Funcao_filas.h"
#include "doacoes.h"
#include "fila_doacoes.h"
#include "filtros.h"
void limpar_tela(){//reconhece o sistema operacional e limpa a tela biblioteca stdlib.h padrao do c.
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
}

void painel_pacientes(){//painel pacientes
	printf("============ Pacientes ============\n");
	printf("\n");
	printf("[1] Minha posicao\n");
	printf("[2] Meus dados\n");
	printf("[3] Informacoes na fila\n");
	printf("[0] Encerrar sessão\n");
	printf("\n");
}
void op_pacientes(int *novo_acesso, int id_paciente_logado){//selecao das opcoes do painel pacientes
	//void pesquisar_posicao(struct paciente *filas[],int id_usuario)
	struct paciente *filas[TOTAL_ORGAOS] = {NULL};
	limpar_tela();
	int opcao,saida;
	saida = -1;
	while (saida != 0){//resolvido problema de recursao
		limpar_tela();
		painel_pacientes();
		opcao = ler_inteiro("Opcao: ");
		while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=0){
			opcao = ler_inteiro("Escolha um opcao valida: ");

		}
		switch (opcao) {
			// resolvido problema de recursao, agora o programa nao entra em laço infinito
			case 1:
				limpar_tela();
				printf("============ Pacientes ============\n");
				carregar_filas(filas);
				pesquisar_posicao(filas, id_paciente_logado);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");

				while (saida != 0 && saida != 1) {
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 2:// mostrar os dados dos pacientes
				limpar_tela();
				printf("============ Pacientes ============\n");
				limpar_tela();
				printf("Seus dados sao:\n");
				meus_dados_paciente(id_paciente_logado);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 3:
				struct paciente *filas_total_pacientes[TOTAL_ORGAOS] = {NULL};
				limpar_tela();
				printf("============ Pacientes ============\n");
				carregar_filas(filas_total_pacientes);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida:");
				}
				break;
			case 4:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida:");
				}
				break;
			case 5:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida:");
				}
				break;
			case 0:
				saida = 0;
				*novo_acesso = 1;
				break;
		}
	}
}
void painel_administradores(){//painel administradores
	printf("============ Administradores ============");
	printf("\n");
	printf("[1]  Cadastrar paciente\n");
	printf("[2]  Painel busca\n");// funcionando
	printf("[3]  Adicionar doador\n");// funcionando
	printf("[4]  Adicionar paciente\n"); // funcionando
	printf("[5]  Remover paciente\n");// funcionando +-
	printf("[6]  Remover doador\n");// funcionando +-
	printf("[7]  Editar dados paciente\n");
	printf("[8]  Editar dados doador\n");// funcionando
	printf("[9]  Painel Doações\n");
	printf("[10] Painel Lista\n");
	printf("[11] Painel Relatorios\n");
	printf("[0]  Encerrar sessão\n");
	printf("\n");
}
void op_administradores(int *novo_acesso) {
	// selecao das opcaoes painel administradores
	struct paciente *p;
	struct dados_doador d;
	limpar_tela();
	int opcao,saida;
	saida = -1;
	while (saida != 0){// nao entra em laço infinito, agora o programa so sai quando o usuario digitar 0
		limpar_tela();
		painel_administradores();
		opcao = ler_inteiro("Opcao: ");
		while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=5 && opcao !=6 && opcao !=7 && opcao != 8 && opcao != 9 && opcao != 10 && opcao != 11 && opcao != 0){
			opcao = ler_inteiro("Escolha um opcao valida: ");
		}
		switch (opcao) {
			case 1:
				limpar_tela();
				printf("============ Administradores ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida:");
				}
				break;
			case 2: // Buscar paciente cadastrado
				limpar_tela();
				int busca;
				printf("============ Administradores ============\n");
				printf(" ------------ Painel Busca --------------- \n");
				printf("Filtros de Busca:\n");
				printf("[1] Id\n");
				printf("[2] Tipo sanguineo\n");
				printf("[3] Nome\n");
				printf("[4] Disponibilidade(Disponivel ou Indisponivel)\n");
				busca = ler_inteiro("Opcao: ");
				while (busca != 1 && busca != 2 && busca != 3 && busca != 4){
					busca = ler_inteiro("Escolha uma opcao valida: ");
				}
				switch (busca) {
					case 1:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("  ----------- Painel Busca ------------ \n");
						selecionar_paciente();
						break;
					case 2:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("  ----------- Painel Busca ------------ \n");
						filtrar_por_tipo_sanguineo();
						break;
					case 3:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("  ----------- Painel Busca ------------ \n");
						buscar_paciente_por_nome();
						break;
					case 4:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("  ----------- Painel Busca ------------ \n");
						filtrar_por_situacao();
						break;
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 3:
				limpar_tela();
				printf("============ Administradores ============\n");
				adicionar_doador();
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 4: // Editar dados do paciente
				limpar_tela();
				printf("============ Administradores ============\n");
				adicionar_paciente();
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 5:
				limpar_tela();
				printf("============ Administradores ============\n");
				// struct paciente *p;
				excluir_paciente(&p);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 6:
				limpar_tela();
				printf("============ Administradores ============\n");
				struct dados_doador *ponteiro;
				excluir_doador(&ponteiro);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 7: // Editar dados do paciente
				limpar_tela();
				printf("============ Administradores ============\n");
				int id_selecionado = selecionar_paciente();
				int escolha;
				printf("Deseja alterar algum dado do paciente cadastrado? \n");
				printf("[1] Sim\n");
				printf("[2] Nao(voltar)\n");
				escolha = ler_inteiro("Opcao: ");
				while (escolha != 1 && escolha != 2){
					escolha = ler_inteiro("Escolha uma opcao valida:");
				}
				if (escolha == 1) {
					struct paciente p;
					if (buscar_paciente(id_selecionado, &p)) {
						editar_cadastro_paciente(&p);
					}else {
						printf("Pacinete nao encontrado. \n");
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 8:
				limpar_tela();
				printf("============ Administradores ============\n");
				id_selecionado = selecionar_doador();
				int escolha_doador;
				printf("Deseja alterar algum dado do paciente cadastrado? \n");
				printf("[1] Sim\n");
				printf("[2] Nao(voltar)\n");
				escolha_doador = ler_inteiro("Opcao: ");
				while (escolha_doador != 1 && escolha_doador != 2){
					escolha_doador = ler_inteiro("Escolha uma opcao valida: ");
				}
				if (escolha_doador == 1) {
					if (buscar_doador(id_selecionado, &d)) {
						editar_cadastro_doador();
					}else {
						printf("Pacinete nao encontrado. \n");
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 9:
				// entrada no painel de doaceos
				limpar_tela();
				int opcao_doacao;
				printf("\n============ Administradores ============\n");
				printf("************ Painel Doações  ************\n");
				printf("[1] Efetuar doação\n");
				printf("[2] Histórico de doações\n");
				printf("[3] Consultar compatibilidade\n");
				opcao_doacao = ler_inteiro("Opcao: ");
				while (opcao_doacao != 0 && opcao_doacao != 1 && opcao_doacao != 2 && opcao_doacao != 3) {
					opcao_doacao = ler_inteiro("Escolha uma opcao valida:");
				}
				switch (opcao_doacao) {
					case 1: {
						printf("\n============ Efetuar doacoes ============\n");
						struct dados_doador doador = {0};
						struct paciente paciente = {0};
						int id_doador = selecionar_doador();
						if (!buscar_doador(id_doador, &doador)) {
							printf("Doador não encontrado!\n");
							break;
						}
						int id_paciente = selecionar_paciente();
						if (!buscar_paciente(id_paciente, &paciente)) {
							printf("Paciente não encontrado!\n");
							break;
						}
						ResultadoDoacao resultado = realizar_doacao(&paciente, &doador);
						exibir_resultado_doacao(resultado);
						break;
					}
					case 2:{
						struct doacao *historico_doacoes = NULL;
						int i = carregar_historico_doacoes(&historico_doacoes);
						if (i == -1) {
							printf("Erro ao carregar histórico de doações!\n");
							break;
						}
						if (i == 0) {
							printf("Nenhuma ação registrada!\n");
							break;
						}
						printf("\n========== Historico de doacoes ==========\n");
						for (int n = 0; n < i; n++) {
							printf("\n---------------------------------\n");
							printf("ID da doacao: %d\n", historico_doacoes[n].id_doacao);
							printf("ID do doador: %d\n", historico_doacoes[n].id_doador);
							printf("ID do paciente: %d\n", historico_doacoes[n].id_paciente);
							printf("Orgao doado: %s\n", historico_doacoes[n].orgao_doado);
							struct tm *data_atual = localtime(&historico_doacoes[n].data_doacao);
							if (data_atual != NULL) {
								printf("Data: %02d/%02d/%04d - %02d:%02d\n",
									data_atual->tm_mday,
									data_atual->tm_mon + 1,
									data_atual->tm_year + 1900,
									data_atual->tm_hour,
									data_atual->tm_min);
							}
						}
						free(historico_doacoes);
						break;
					}
					case 3: {
						printf("\n========== Consulta de compatibilidade ==========\n");
						struct dados_doador doador = {0};
						struct paciente paciente = {0};
						int id_doador = selecionar_doador();
						if (!buscar_doador(id_doador, &doador)) {
							printf("Doador não encontrado!\n");
							break;
						}
						int id_paciente = selecionar_paciente();
						if (!buscar_paciente(id_paciente, &paciente)) {
							printf("Paciente não encontrado!\n");
							break;
						}
						consultar_compatibilidade(&paciente, &doador);
						break;
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			case 10: {
				limpar_tela();
				struct paciente *filas[TOTAL_ORGAOS];
				inicializar_filas(filas);
				carregar_filas(filas);
				salvar_filas(filas);
				printf("============ Administradores ============\n");
				printf("************ Painel Listas ************\n");
				printf("[0] Ver lista por orgao\n");
				printf("[1] Ver lista completa\n");
				printf("[2] Ver posicao do paciente por ID\n");
				int opcao_lista = ler_inteiro("Opcao: ");
				while (opcao_lista < 0 || opcao_lista > 2) {
					opcao_lista = ler_inteiro("Escolha uma opcao valida: ");
				}
				switch (opcao_lista) {
					case 0: {
						printf("[0] CORACAO\n");
						printf("[1] RIM\n");
						printf("[2] FIGADO\n");
						printf("[3] PULMAO\n");
						printf("[4] CORNEA\n");
						int orgao = ler_inteiro("Escolha o orgao: ");
						while (orgao < 0 || orgao >= TOTAL_ORGAOS) {
							orgao = ler_inteiro("Orgao invalido: ");
						}
						imprimir_fila_por_orgao(filas, (TipoOrgao)orgao);
						break;
					}
					case 1:
						imprimir_todos_pacientes(filas);
						break;
					case 2: {
						int id = ler_inteiro("Digite o ID do paciente: ");

						pesquisar_posicao(filas, id);
						break;
					}
				}
				// Libera a memoria alocada durante o carregamento
				for (int i = 0; i < TOTAL_ORGAOS; i++) {
					while (filas[i] != NULL) {
						struct paciente *atual = filas[i];
						filas[i] = atual->prox;
						free(atual);
					}
				}
				printf("\n[0] Sair\n");
				printf("[1] Voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1) {
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			}
			case 11: {
				limpar_tela();
				int opcao_relatorio;
				printf("============ Administradores ============\n");
				printf("*********** Painel Relatorios ***********\n");
				printf("[1] Gerar todos os relatorios\n");
				printf("[2] Calcular medias Pacientes (idade, peso e altura)\n");
				printf("[3] Total de doadores por orgao\n");
				printf("[4] Tabela de receptores por orgao\n");
				printf("[5] Orgao mais aguardado pelos receptores.\n");
				printf("[6] Total de doacoes realizadas.\n");
				printf("[7] Total de receptores aguardando.\n");
				opcao_relatorio = ler_inteiro("Opcao: ");
				while (opcao_relatorio != 1 && opcao_relatorio != 2 && opcao_relatorio != 3 &&
					opcao_relatorio != 4 && opcao_relatorio != 5 && opcao_relatorio != 6 && opcao_relatorio !=7) {
					opcao_relatorio = ler_inteiro("Escolha uma opcao valida: ");
					}
				switch (opcao_relatorio) {
					case 1:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						gerar_relatorios();
						break;
					case 2:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						calcular_media();
						break;
					case 3:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						doadores_por_orgao();
						break;
					case 4:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						tabela_receptores();
						break;
					case 5:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						orgao_mais_aguardado();
						break;
					case 6:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						total_doacoes_realizadas();
						break;
					case 7:
						limpar_tela();
						printf("============ Administradores ============\n");
						printf("*********** Painel Relatorios ***********\n");
						total_receptores_aguardando();
						break;
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				saida = ler_inteiro("Opcao: ");
				while (saida != 0 && saida != 1){
					saida = ler_inteiro("Escolha uma opcao valida: ");
				}
				break;
			}
			case 0:
				saida = 0;
				*novo_acesso = 1;

				break;

		}
	}
}
void painel_de_acesso(){
	int id_paciente;
	int novo_acesso = 0;
	int opcao;
	printf("============ Acesso ============\n");
	printf("[1] Administrador\n");
	printf("[2] Paciente\n");
	printf("[3] sair\n");
	opcao = ler_inteiro("Opcao: ");
	while (opcao != 1 && opcao != 2 && opcao != 3) {
		opcao = ler_inteiro("Escolha uma opcao valida: ");
	}
	switch (opcao) {
		case 1:
			limpar_tela();
			entrar_como_administrador();
			op_administradores(&novo_acesso);
			while (novo_acesso == 1) {
				limpar_tela();
				entrar_como_administrador();
				limpar_tela();
				op_administradores(&novo_acesso);
			}
			break;
		case 2:
			limpar_tela();
			id_paciente = entrar_como_paciente();
			limpar_tela();
			op_pacientes(&novo_acesso, id_paciente);
			while (novo_acesso == 1) {
				limpar_tela();
				id_paciente = entrar_como_paciente();
				limpar_tela();
				op_pacientes(&novo_acesso, id_paciente);
			}
			break;
		case 3:
			break;
		}
}
