#include <stdio.h>
#include <stdlib.h>
#include "painel_pacientes_funcoes.c"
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
void op_pacientes(){//selecao das opcoes do painel pacientes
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
		switch (opcao){// resolvido problema de recursao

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
			case 2:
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
				liint main(){
	paciente* info_paciente = malloc(e * sizeof(paciente));
	

}

mpar_tela();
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
				break;
		}
	}	
}
void painel_administradores(){//painel administradores
	printf("============ Administradores ============");
	printf("\n");
	printf("[1] Cadastrar paciente\n");
	printf("[2] Buscar paciente\n");
	printf("[3] Alterar prioridade\n");
	printf("[4] Editar dados do paciente\n");
	printf("[5] Remover paciente\n");            
	printf("[6] Visualizar filas\n");
	printf("[0] Logout\n");
	printf("Opcao: ");
	printf("\n");
}
void op_administradores(){// selecao das opcaoes painel administradores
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
				printf("============ Administradores ============\n");//cadastro
				void
				printf("[0] sair\n");
				printf("[1] voltar\n");
				printf("Opcao: ");
				scanf("%d", &saida); 
				while (saida != 0 && saida != 1){
					printf("Escolha uma opcao valida:");
					scanf("%d", &saida); 
				}
				break; 
			case 2:
				limpar_tela();
				printf("============ Administradores ============\n");//buscar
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
			case 4:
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
			case 5:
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
			case 6:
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
			case 7:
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
			case 0:
				saida = 0; 
				break;
		}
	}
	
}
void info_
int main(void){
	Paciente *lista = NULL;
	int tipo,opcao; 
	printf("Tipo [1] → administrador / o-o / [2] → paciente: ");
	scanf("%d",&tipo);

	switch (tipo){
		case 2:
			op_pacientes();
			break;
		case 1:
			limpar_tela();
			op_administradores();
			break;
	
	}
	return 0;
}
