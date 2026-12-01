#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../headers/users_login_functions.h"
#include "../headers/painel.h"
#include "../headers/users_functions.h"
#include "../headers/relatorios.h"
#include "Funcao_filas.h"
#include "donations.h"
#include "fila_donations.h"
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
	printf("[4] Alterar senha\n");
	printf("[0] Logout\n");
	printf("Opcao: ");
	printf("\n");	
}
void op_pacientes(int *verify, int id_paciente_logado){//selecao das opcoes do painel pacientes
	limpar_tela();
	int opcao,saida;
	saida = -1; 
	while (saida != 0){//resolvido problema de recursao
		limpar_tela();
		painel_pacientes();
		scanf("%d",&opcao);
		while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=0){
			printf("Escolha um opcao valida: ");
			scanf("%d", &opcao);
		}
		switch (opcao){// resolvido problema de recursao, agora o programa nao entra em loop infinito

			case 1:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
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
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 3:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 4:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 5:
				limpar_tela();
				printf("============ Pacientes ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 0:
				saida = 0;
				*verify = 1;
				break;
		}
	}	
}
void painel_administradores(){//painel administradores
	printf("============ Administradores ============");
	printf("\n");
	printf("[1]  Cadastrar paciente\n");
	printf("[2]  Buscar paciente\n");// funcionando
	printf("[3]  Adicionar doador\n");// funcionando
	printf("[4]  Adicionar paciente\n"); // funcionando
	printf("[5]  Remover paciente\n");// funcionando +-
	printf("[6]  Remover doador\n");// funcionando +-
	printf("[7]  Editar dados paciente\n");
	printf("[8]  Editar dados doador\n");// funcionando
	printf("[9]  Painel Doações\n");
	printf("[10] Painel Lista\n");
	printf("[11] Painel Relatorios\n");
	printf("[0]  Logout\n");
	printf("Opcao: ");
	printf("\n");
}
void op_administradores(int *verify){// selecao das opcaoes painel administradores
	struct patient *p;
	struct user_data_donor d;
	limpar_tela();
	int opcao,saida;
	saida = -1;
	while (saida != 0){// nao entra em loop infinito, agora o programa so sai quando o usuario digitar 0
		limpar_tela();	
		painel_administradores();
		scanf("%d",&opcao);
		while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=5 && opcao !=6 && opcao !=7 && opcao != 8 && opcao != 9 && opcao != 10 && opcao != 11 && opcao != 0){
		printf("Escolha um opcao valida: ");
		scanf("%d", &opcao);
		}
		switch (opcao) {
			case 1:
				limpar_tela();
				printf("============ Administradores ============\n");
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 2: // Buscar paciente cadastrado
				limpar_tela();
				printf("============ Administradores ============\n");
				select_patient();
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 3:
				limpar_tela();
				printf("============ Administradores ============\n");
				add_donor();
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 4: // Editar dados do paciente
				limpar_tela();
				printf("============ Administradores ============\n");
				add_patient();
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida);
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
				}
				break;
			case 5:
				limpar_tela();
				printf("============ Administradores ============\n");
				// struct patient *p;
				delete_patient(&p);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 6:
				limpar_tela();
				printf("============ Administradores ============\n");
				struct user_data_donor *pointer;
				delete_donor(&pointer);
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break;
			case 7: // Editar dados do paciente
				limpar_tela();
				printf("============ Administradores ============\n");
				int id_selecionado = select_patient();
				int escolha;
				printf("Deseja alterar algum dado do paciente cadastrado? \n");
				printf("[1] Sim\n");
				printf("[2] Nao(voltar)\n");
				printf("Opcao: ");
				scanf("%d", &escolha);
				while (escolha != 1 && escolha != 2){
					printf("Escolha uma opcao valida:");
					scanf("%d", &escolha);
				}
				if (escolha == 1) {
					struct patient p;
					if (search_patient(id_selecionado, &p)) {
						editar_cadastro_patient(&p);
					}else {
						printf("Pacinete nao encontrado. \n");
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida);
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
				}
				break;
			case 8:
				limpar_tela();
				printf("============ Administradores ============\n");
				id_selecionado = select_donor();
				int escolha_doador;
				printf("Deseja alterar algum dado do paciente cadastrado? \n");
				printf("[1] Sim\n");
				printf("[2] Nao(voltar)\n");
				printf("Opcao: ");
				scanf("%d", &escolha_doador);
				while (escolha_doador != 1 && escolha_doador != 2){
					printf("Escolha uma opcao valida:");
					scanf("%d", &escolha_doador);
				}
				if (escolha_doador == 1) {
					if (search_donor(id_selecionado, &d)) {
						editar_cadastro_donor();
					}else {
						printf("Pacinete nao encontrado. \n");
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida);
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
				}
				break;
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
				printf("Opcao: ");
				scanf("%d", &opcao_doacao);
				while (opcao_doacao != 0 && opcao_doacao != 1 && opcao_doacao != 2 && opcao_doacao != 3) {
					printf("Escolha uma opcao valida:");
					scanf("%d", &opcao_doacao);
				}
				switch (opcao_doacao) {
					case 1: {
						printf("\n============ Efetuar doacoes ============\n");
						struct user_data_donor donor = {0};
						struct patient patient = {0};
						int id_donor = select_donor();
						if (!search_donor(id_donor, &donor)) {
							printf("Doador não encontrado!\n");
							break;
						}
						int id_patient = select_patient();
						if (!search_patient(id_patient, &patient)) {
							printf("Paciente não encontrado!\n");
							break;
						}
						Result_Donation resultado = make_Donation(&patient, &donor);
						show_Result_Donation(resultado);
						break;
					}
					case 2:{
						struct donation *donation_history = NULL;
						int i = load_Donation_history(&donation_history);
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
							printf("ID da doacao: %d\n", donation_history[n].donation_ID);
							printf("ID do doador: %d\n", donation_history[n].donor_ID);
							printf("ID do paciente: %d\n", donation_history[n].patient_ID);
							printf("Orgao doado: %s\n", donation_history[n].donated_organ);
							struct tm *data_atual = localtime(&donation_history[n].donation_date);
							if (data_atual != NULL) {
								printf("Data: %02d/%02d/%04d - %02d:%02d\n",
									data_atual->tm_mday,
									data_atual->tm_mon + 1,
									data_atual->tm_year + 1900,
									data_atual->tm_hour,
									data_atual->tm_min);
							}
						}
						free(donation_history);
						break;
					}
					case 3: {
						printf("\n========== Consulta de compatibilidade ==========\n");
						struct user_data_donor donor = {0};
						struct patient patient = {0};
						int id_donor = select_donor();
						if (!search_donor(id_donor, &donor)) {
							printf("Doador não encontrado!\n");
							break;
						}
						int id_patient = select_patient();
						if (!search_patient(id_patient, &patient)) {
							printf("Paciente não encontrado!\n");
							break;
						}
						consult_Compatibility(&patient, &donor);
						break;
					}
				}
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida);
				while (saida != 0 && saida != 1 ){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
				}
				break;
				break;
			case 10: {
				limpar_tela();
				struct patient *filas[TOTAL_ORGAOS];
				inicializar_filas(filas);
				carregar_filas(filas);
				printf("============ Administradores ============\n");
				printf("************ Painel Listas ************\n");
				printf("[0] Ver lista por orgao\n");
				printf("[1] Ver lista completa\n");
				printf("[2] Ver posicao do paciente por ID\n");
				int opcao_lista = ler_int("Opcao: ");
				while (opcao_lista < 0 || opcao_lista > 2) {
					opcao_lista = ler_int("Escolha uma opcao valida: ");
				}
				switch (opcao_lista) {
					case 0: {
						printf("[0] CORACAO\n");
						printf("[1] RIM\n");
						printf("[2] FIGADO\n");
						printf("[3] PULMAO\n");
						printf("[4] CORNEA\n");
						int orgao = ler_int("Escolha o orgao: ");
						while (orgao < 0 || orgao >= TOTAL_ORGAOS) {
							orgao = ler_int("Orgao invalido: ");
						}
						imprimir_fila_por_orgao(filas, (TipoOrgao)orgao);
						break;
					}
					case 1:
						imprimir_todos_pacientes(filas);
						break;
					case 2: {
						int id = ler_int("Digite o ID do paciente: ");

						pesquisar_posicao(filas, id);
						break;
					}
				}
				// Libera a memoria alocada durante o carregamento
				for (int i = 0; i < TOTAL_ORGAOS; i++) {
					while (filas[i] != NULL) {
						struct patient *atual = filas[i];
						filas[i] = atual->prox;
						free(atual);
					}
				}
				printf("\n[0] Sair\n");
				printf("[1] Voltar\n");
				saida = ler_int("Opcao: ");
				while (saida != 0 && saida != 1) {
					saida = ler_int("Escolha uma opcao valida: ");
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
				printf("Opcao: ");
				scanf("%d", &opcao_relatorio);
				while (opcao_relatorio != 1 && opcao_relatorio != 2 && opcao_relatorio != 3 &&
					opcao_relatorio != 4 && opcao_relatorio != 5 && opcao_relatorio != 6 && opcao_relatorio !=7) {
					printf("Escolha uma opcao valida: ");
					scanf("%d", &opcao_relatorio);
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
				printf("Opcao: ");
				scanf("%d", &saida);
				while (saida != 0 && saida != 1 ){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida);
				}
				break;
			}
			case 0:
				saida = 0;
				*verify = 1;

				break;
			}
		}
	}

void painel_login() {
	int id_pacient;
	int logout = 0;
	int opcao;
	printf("============ Login ============\n");
	printf("[1] Administrador\n");
	printf("[2] Paciente\n");
	printf("[3] Logout\n");
	printf("Opcao: ");
	scanf("%d", &opcao);
	while (opcao != 1 && opcao != 2 && opcao != 3) {
		printf("Escolha uma opcao valida: ");
		scanf("%d", &opcao);
	}
	switch (opcao) {
		case 1:
			limpar_tela();
			login_functions_administrator();
			op_administradores(&logout);
			while (logout == 1) {
				limpar_tela();
				login_functions_administrator();
				limpar_tela();
				op_administradores(&logout);
			}
			break;
		case 2:
			limpar_tela();
			id_pacient = login_functions_users();
			limpar_tela();
			op_pacientes(&logout, id_pacient);
			while (logout == 1) {
				limpar_tela();
				id_pacient = login_functions_users();
				limpar_tela();
				op_pacientes(&logout, id_pacient);
			}
			break;
		case 3:
			break;
	}
}