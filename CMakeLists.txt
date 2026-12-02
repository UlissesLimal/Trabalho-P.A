cmake_minimum_required(VERSION 3.20)
project(Trabalho_PA C)

set(CMAKE_C_STANDARD 11)

# Indica ao compilador onde procurar pelos arquivos .h (dentro da pasta headers)
include_directories(headers)

# Adiciona todos os arquivos fonte e cabeçalhos do projeto
add_executable(Trabalho_PA
        src/main.c
        src/painel.c
        src/users_functions.c
        src/users_login_functions.c
        headers/Funcao_filas.h
        headers/users_functions.h
        headers/users_login_functions.h
        headers/painel.h
        src/donations.c
        headers/donations.h
        src/Funcao_filas.c
        src/fila_donations.c
        headers/fila_donations.h
        src/relatorios.c
        headers/relatorios.h
        src/filtros.c
        headers/filtros.h
)