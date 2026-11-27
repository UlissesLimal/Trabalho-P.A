//
// Created by vini on 14/11/2026.
//
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <stdio.h>
#include "../headers/donations.h"//que Deus abençoe esse codigo
#include "../headers/users_functions.h"
int portugues() {
    setlocale(LC_ALL, "Portuguese");
    return 0;
}
int verifyDonation(struct patient *patient,struct user_data_donor *donor) {
    if (donor == NULL || patient == NULL) {
        return 0;
    }
    int compatible = verify_Compatibility(
        donor -> blood_type,
        patient -> blood_type_patient);
    if (compatible == 1) {
        printf("O doador e o paciente são compatíveis!\n");
        return 1;
    }
    printf("O doador e o paciente não são compatíveis!\n");
    return 0;
}
int verifyAvailability(char Donor_Availability[], char Patient_Availability[]) {
    if (Donor_Availability == NULL || Patient_Availability == NULL) {
        printf("Disponibilidade não informada!\n");
        return 0;
    }
    if (Donor_Availability == 'DISPONIVEL' && Patient_Availability == 'DISPONIVEL') {
        printf("O doador e o paciente estão disponíveis!\n");
        printf("A doação pode acontecer!\n");
        return 1;
    }else if (Donor_Availability == 'INDISPONIVEL') {
        printf("O doador está indisponível!\n");
        printf("A doação não pode acontecer!");
        return 0;
    }else if (Patient_Availability == 'INDISPONIVEL') {
        printf("O paciente está indisponível!\n");
        printf("A doação não pode acontecer!");
        return 0;
    }
}
/*fazer função para usar a verificação de compatibilidade
aaaaaaa
aaaaaaaaaaaa
aaaaa
*/