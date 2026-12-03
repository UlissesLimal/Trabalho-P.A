cmake_minimum_required(VERSION 3.20)
project(Trabalho_PA C)

set(CMAKE_C_STANDARD 11)

# Indica ao compilador onde procurar pelos arquivos .h (dentro da pasta headers)
include_directories(headers)

# Adiciona todos os arquivos fonte e cabeçalhos do projeto
add_executable(Trabalho_PA
        fontes/principal.c
        fontes/painel.c
        fontes/funcoes_usuarios.c
        fontes/funcoes_acesso.c
        headers/Funcao_filas.h
        headers/funcoes_usuarios.h
        headers/funcoes_acesso.h
        headers/painel.h
        fontes/doacoes.c
        headers/doacoes.h
        fontes/Funcao_filas.c
        fontes/fila_doacoes.c
        headers/fila_doacoes.h
        fontes/relatorios.c
        headers/relatorios.h
        fontes/filtros.c
        headers/filtros.h
)