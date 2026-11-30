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
    setlocale(LC_ALL, "Portugues");
    return 0;
}
int verify_Donation(struct patient *patient,struct user_data_donor *donor) {//verificar a compatibilidade
    if (donor == NULL || patient == NULL) {
        return -1;
    }
    int compatible = verify_Compatibility(
        donor -> blood_type,
        patient -> blood_type_patient);
    return verify_Compatibility(
        donor -> blood_type,
        patient -> blood_type_patient);
}
int verify_Availability(struct patient *patient, struct user_data_donor *donor) {//verificar a disponibilidade
    if (patient == NULL || donor == NULL) {
        return -1;
    }
    if (strcmp(donor -> donor_availability, "DISPONIVEL") == 0 &&
        strcmp(patient -> patient_availability, "DISPONIVEL") == 0) {
        return 1;
    }
    if (strcmp(donor -> donor_availability, "INDISPONIVEL") != 0 &&
        strcmp(patient -> patient_availability, "DISPONIVEL") != 0) {
        return -1;
        }
    if (strcmp(donor -> donor_availability, "DISPONIVEL") == 0 &&
        strcmp(patient -> patient_availability, "INDISPONIVEL") != 0) {
        return 1;
        }
    return 0;
}
int consult_Compatibility(struct patient *patient, struct user_data_donor *donor) {
    if (donor == NULL || patient == NULL) {
        printf("Erro: pacinete ou doador não encontrados/nulos!\n");
        return -1;
    }
    int compatibility = verify_Donation(patient, donor);
    if (compatibility == -1) {
        printf("Erro: tipo sanguíneo do paciente ou do doador não encontrados/nulos!\n");
    }else if (compatibility == 0) {
        printf("Incompatível: o tipo sanguíneo do paciente é incompatível com o tipo sanguíneo do doador!\n");
    }else {
        printf("Os tipos sanguíneos são compatíveis, uma doação pode acontecer!\n");
    }
    if (compatibility == 1) {
        return compatibility;
    }
}
Result_Donation make_Donation(struct patient *patient, struct user_data_donor *donor) {
    if (patient == NULL || donor ==NULL) {
        return DONATION_ERROR_ARGUMENTS;
    }
    int availability = verify_Availability(donor, patient);
    if (availability == 0) {
        return DONATION_UNAVAILABLE;
    }
    if (availability != 1) {
        return DONATION_INVALID_STATUS;
    }
    int compatibility = verify_Donation(patient, donor);
    if (compatibility == 0) {
        return DONATION_INCOMPATIBLE_BLOOD;
    }
    if (compatibility != 1) {
        return DONATION_ERROR_BLOOD_TYPE;
    }
    int organ = verify_Organ(patient, donor);
    if (organ == 0) {
        return DONATION_INCOMPATIBLE_ORGAN;
    }
    if (organ != 1) {
        return DONATION_ERROR_ORGAN;
    }
    if (register_Donation(patient, donor) != 1) {
        return DONATION_ERROR_REGISTRATION;
    }
    return DONATION_SUCCESS;
}
void show_Result_Donation(Result_Donation result) {
    switch (result) {
        case DONATION_SUCCESS:
            printf("Doação realizada com sucesso!\n");
            break;
        case DONATION_ERROR_ARGUMENTS:
            printf("Paciente ou Doador inválidos\n");
            break;
        case DONATION_INVALID_STATUS:
            printf("Status de disponibilidade inválido!\n");
            break;
        case DONATION_UNAVAILABLE:
            printf("Doação indisponível!\n");
            break;
        case DONATION_ERROR_BLOOD_TYPE:
            printf("Tipo sanguíneo inválido!\n");
            break;
        case DONATION_INCOMPATIBLE_BLOOD:
            printf("Tipo sanguíneo incompatível!\n");
            break;
        case DONATION_ERROR_ORGAN:
            printf("Órgão inválido!\n");
            break;
        case DONATION_INCOMPATIBLE_ORGAN:
            printf("Órgão incompátivel!\n");
            break;
        case DONATION_ERROR_REGISTRATION:
            printf("Registro inválido!\n");
            break;
        default:
            printf("Erro desocnhecido!\n");
            break;
    }
}
