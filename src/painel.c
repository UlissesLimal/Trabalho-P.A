#include <stdio.h>
#include <stdlib.h>
#include "../headers/users_login_functions.h"
#include "../headers/painel.h"
#include "../headers/users_functions.h"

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
	printf("[1] Cadastrar paciente\n");
	printf("[2] Buscar paciente\n");
	printf("[3] Adicionar doador\n");
	printf("[4] Editar dados do paciente\n");
	printf("[5] Remover paciente\n");            
	printf("[6] Remover doador\n");
	printf("[0] Logout\n");
	printf("Opcao: ");
	printf("\n");
}
void op_administradores(int *verify){// selecao das opcaoes painel administradores
	limpar_tela();
	int opcao,saida;
	saida = -1;
	while (saida != 0){// nao entra em loop infinito, agora o programa so sai quando o usuario digitar 0
		limpar_tela();	
		painel_administradores();
		scanf("%d",&opcao);
		while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=5 && opcao !=6 && opcao !=7 && opcao != 0){
		printf("Escolha um opcao valida: ");
		scanf("%d", &opcao);
		}
		switch (opcao){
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
				int id_selecionado = select_patient();
				int escolha;
				printf("Deseja alterar algum dado do paciente cadastrado? \n");
				printf("[1] Sim\n");
				printf("[2] Nao(voltar)\n");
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
				break;
			case 5:
				limpar_tela();
				printf("============ Administradores ============\n");
				struct patient *p;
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

			case 0:
				saida = 0;
				*verify = 1;

				break;
		}
	}
	
}
void painel_login() {
	int id_pacient;
	int logout;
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
			break;
		case 3:
			break;
	}
}
