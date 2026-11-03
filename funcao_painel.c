#include <stdlib.h>
#include <stdio.h>
typedef struct Paciente{
    	int id;
    	char nome [100];
   	int idade;
    	char cpf [30];
    	char sangue [10];
    	char orgao [50];
    	//char prioridade [30];
	struct Paciente *proximo; 
}Paciente;
void cadastro(Paciente **){
	Paciente *novo = malloc(sizeof(Paciente));
	if (novo == NULL){
	printf("Erro ao abrir o arquivo!\n");
	return;
	}
}	
void armazenar_dados_pacientes(Paciente *p){

	FILE *arquivo;
	arquivo = fopen("pacientes.txt", "a"); // nome do arquivo seguido do tipo de abertura dele 
	
	if (arquivo == NULL){
	printf("Erro ao abrir o arquivo!\n");
	}
	
	fprintf(arquivo, "%d;%s;%d;%s;%s;%s;%s\n",P -> id, p -> nome, p -> idade, p -> cpf, p -> sangue, p -> orgao); //prioridade off
	fclose(arquivo);
}

