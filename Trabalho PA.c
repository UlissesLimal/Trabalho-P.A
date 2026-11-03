#include <stdio.h>
//ponteiro, alocacao em arquivo
struct Paciente {
    int id;
    char nome [100];
    int idade;
    char cpf [30];
    char sangue [10];
    char orgao [50];
    char prioridade [30];
} ;
int main(){
    int n, id, opcao, posicao;
    scanf("%d", &n);
    struct Paciente p[n];
    for(int i = 0; i<n; i++){
        printf("Qual o ID do paciente? ");
        scanf("%d", &p[i].id);
        printf("Qual o nome do paciente? ");
        scanf(" %99[^\n]", p[i].nome);
        printf("Qual a idade do paciente? ");
        scanf("%d", &p[i].idade);
        printf("Qual o CPF do paciente? ");
        scanf("%s", p[i].cpf);
        printf("Qual o tipo sanguineo do paciente? ");
        scanf("%s", p[i].sangue);
        printf("Qual o orgão que deve ser transplantado? ");
        scanf("%s", p[i].orgao);
        printf("Qual a prioridade do paciente? ");
        scanf(" %99[^\n]", &p[i].prioridade);
    }
     do {
        printf("\n====== MENU PRINCIPAL ======\n");
        printf("1 - Buscar e editar paciente\n");
        printf("2 - Remover paciente\n");
        printf("3 - Listar pacientes\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        switch (opcao){
         case 1: {
             printf("Digite o ID do paciente que você busca: ");
             scanf("%d", &id);
             int encontrado = 0;
             for (int i = 0; i < n; i++) {
             if (p[i].id == id) {
             printf("Paciente encontrado!\n");
             printf("Posicao na lista: %d\n", i + 1);
             printf("Nome: %s\n", p[i].nome);
             encontrado = 1;
             printf("\n=== PACIENTE ENCONTRADO ===\n");
             printf("ID: %d\n", p[i].id);
             printf("Nome: %s\n", p[i].nome);
             printf("Idade: %d\n", p[i].idade);
             printf("CPF: %s\n", p[i].cpf);
             printf("Sangue: %s\n", p[i].sangue);
             printf("Orgao: %s\n", p[i].orgao);
             printf("Prioridade: %s\n", p[i].prioridade);
             printf("\n=== EDITAR PACIENTE ===\n");
             printf("1 - Alterar nome\n");
             printf("2 - Alterar idade\n");
             printf("3 - Alterar CPF\n");
             printf("4 - Alterar tipo sanguineo\n");
             printf("5 - Alterar orgao\n");
             printf("6 - Alterar prioridade\n");
             printf("0 - Cancelar\n");
             printf("Escolha uma opcao: ");
             scanf("%d", &opcao);
             switch (opcao) {
                case 1:
                    printf("Digite o novo nome: ");
                    scanf(" %99[^\n]", p[i].nome);
                    break;
                case 2:
                    printf("Digite a nova idade: ");
                    scanf("%d", &p[i].idade);
                    break;
                case 3:
                    printf("Digite o novo CPF: ");
                    scanf("%29s", p[i].cpf);
                    break;
                case 4:
                    printf("Digite o novo tipo sanguineo: ");
                    scanf("%9s", p[i].sangue);
                    break;
                case 5:
                    printf("Digite o novo orgao: ");
                    scanf(" %49[^\n]", p[i].orgao);
                    break;
                case 6:
                    printf("Digite a nova prioridade: ");
                    scanf(" %29[^\n]", p[i].prioridade);
                    break;
                case 0:
                    printf("Edicao cancelada.\n");
                    break;
                default:
                    printf("Opcao invalida!\n");
                    break;
        }
        if (opcao >= 1 && opcao <= 6) {
            printf("\n=== DADOS ATUALIZADOS ===\n");
            printf("ID: %d\n", p[i].id);
            printf("Nome: %s\n", p[i].nome);
            printf("Idade: %d\n", p[i].idade);
            printf("CPF: %s\n", p[i].cpf);
            printf("Sangue: %s\n", p[i].sangue);
            printf("Orgao: %s\n", p[i].orgao);
            printf("Prioridade: %s\n", p[i].prioridade);
            }
             break;
        }
    }
    if (encontrado == 0) {
        printf("Paciente nao encontrado.\n");
}
    break;
}   
    case 2: {
        int confirmar;
        if (n == 0) {
            printf("Nao ha pacientes cadastrados.\n");
            break;
                }
        printf("Digite o ID do paciente que deseja remover: ");
        scanf("%d", &id);
        posicao = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].id == id) {
            posicao = i;
            break;
                    }
                }
        if (posicao == -1) {
            printf("Paciente nao encontrado.\n");
        } else {
            printf("\nPaciente selec;ionado: %s\n", p[posicao].nome);
            printf("Confirmar remocao? (1 - Sim / 0 - Nao): ");
            scanf("%d", &confirmar);
            if (confirmar == 1) {
                for (int i = posicao; i < n - 1; i++) {
                    p[i] = p[i + 1];
                        }
         n--;
         printf("Paciente removido com sucesso!\n");
            } else {
                printf("Remocao cancelada.\n");
                    }
                }
        break;
            }
        case 3:
            if (n == 0) {
                printf("Nenhum paciente cadastrado.\n");
                } else {
                printf("\n=== LISTA DE PACIENTES ===\n");
            for (int i = 0; i < n; i++) {
                printf("\nPaciente %d\n", i + 1);
                printf("ID: %d\n", p[i].id);
                printf("Nome: %s\n", p[i].nome);
                printf("Idade: %d\n", p[i].idade);
                printf("CPF: %s\n", p[i].cpf);
                printf("Sangue: %s\n", p[i].sangue);
                printf("Orgao: %s\n", p[i].orgao);
                printf("Prioridade: %s\n", p[i].prioridade);
                    }
                }
          break;
         case 0:
                printf("Encerrando o programa...\n");
                break;
         default:
                printf("Opcao invalida!\n");
        }
        }while (opcao != 0);
           return 0;
}

