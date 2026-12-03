//
// Criado por uliss em 10/11/26.
//

#ifndef TRABALHO_PA_FUNCOES_ACESSO_H
#define TRABALHO_PA_FUNCOES_ACESSO_H
#include <stdio.h>
#include <stdbool.h>
bool autenticar_administrador(const char *caminho, int id, int senha); // autenticacao de acesso do administrador
bool autenticar_paciente(const char *caminho_paciente, int id, int senha); // autenticacao de acesso do usuário
void entrar_como_administrador(); // painel e funcao de acesso do administrador
int entrar_como_paciente();// painel e funcao de acesso do usuario
#endif //TRABALHO_PA_FUNCOES_ACESSO_H