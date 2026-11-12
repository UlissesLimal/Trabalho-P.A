#include <stdio.h>
#include<stdlib.h>
#include "headers/users_functions.h"
struct user_data_donor() { //Lista de dados do doador
    int ID;
    char name[50];
    int age;
    int weight;
    int height;
    char blood_type[10];
    int priority;
    char necessary_organ[20];
}
static inline void receive_donor_data() {
    struct user_data_donor *donor_data = malloc(sizeof(struct struct user_data_donor));
    File *file = fopen("donor_data.txt","r");

    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo.\n");
        return 1;
    }
}

//
// Created by uliss on 11/12/26.
//