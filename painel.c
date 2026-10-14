#include <stdio.h>
#include <stdlib.h>
void limpar_tela(){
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
void op_pacientes(){//selecao das opcoes do painel
	limpar_tela();
	painel_pacientes();
	int opcao;
	scanf("%d",&opcao);
	while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=0){
		printf("Escolha um opcao valida: ");
		scanf("%d", &opcao);
	}
	switch (opcao){// terei problema de recursao but funciona
		case 1:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 2:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 3:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 4:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 5:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 6:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 7:
			limpar_tela();
			printf("============ Pacientes ============\n");
			printf("[1] sair\n");
			printf("[2] voltar\n");
			printf("Opcao: ");
			scanf("%d", &opcao); 
			while (opcao != 1 && opcao != 2){
				printf("Escolha uma opcao valida:");
				scanf("%d", &opcao); 
			}
			switch (opcao){
				case 1: 
					break;
				case 2:
					op_pacientes();
					break;
			}
			break;
		case 0:
			break;
		default: 
			op_pacientes();
			break;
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
void op_administradores(){
	int opcao;
	while (opcao !=1 && opcao !=2 && opcao !=3 && opcao !=4 && opcao !=5 && opcao !=6 && opcao !=7 && opcao != 0){
		printf("Escolha um opcao valida: ");
		scanf("%d", &opcao);
	}

}
int main(){
	int tipo,opcao; 
	printf("Tipo [1] → administrador / o-o / [2] → paciente: ");
	scanf("%d",&tipo);

	switch (tipo){
		case 2:
			op_pacientes();
			break;
		case 1:
			limpar_tela();
			painel_administradores();
			break;
	
	}
	return 0;
}
