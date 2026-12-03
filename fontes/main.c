// Criado por uliss em 12/11/26.
//
#include <stdio.h>
#include "../headers/painel.h"
#include "../headers/Funcao_filas.h"
//que Deus abençoe esse codigo
int main(void) {
    struct paciente *filas_total[TOTAL_ORGAOS] = {NULL};
    carregar_filas(filas_total);
    liberar_filas(filas_total);
    painel_de_acesso();
    return 0;
}
