//
// Created by vini on 14/11/2026.
//
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h> //verificacao de overflow
#include "fila_donations.h"
#include "Funcao_filas.h"
#include "../headers/donations.h"//que Deus abençoe esse codigo
#include "../headers/users_functions.h"
int portugues() {
    setlocale(LC_ALL, "Portugues");
    return 0;
}
int valid_Blood_Type(const char *type) {
    if (type == NULL) {
        return 0;
    }
    int pos = 1;
    if (type[0] == 'A' && type[1] == 'B') {
        pos = 2;
    }
    else if (type[0] != 'A' &&  type[0] != 'B' && type[0] != 'O') {
        return 0;
    }
    return (type[pos] == '+' || type[pos] == '-') && type[pos + 1] == '\0';
}
int verify_Compatibility(struct patient *patient,struct user_data_donor *donor) {
    if (patient == NULL || donor == NULL) {
        return -1;
    }
    const char *blood_donor = donor->blood_type;
    const char *blood_patient = patient->blood_type_patient;
    // Verifica se ambos os tipos sanguineos sao validos
    if (!valid_Blood_Type(blood_donor) ||
        !valid_Blood_Type(blood_patient)) {
        return -1;
        }
    // Identifica o grupo AB
    int donor_AB = blood_donor[0] == 'A' && blood_donor[1] == 'B';
    int patient_AB = blood_patient[0] == 'A' && blood_patient[1] == 'B';
    // Verifica compatibilidade ABO
    int abo_compatible = blood_donor[0] == 'O' || patient_AB || (!donor_AB && blood_donor[0] == blood_patient[0]);
    // Verifica compatibilidade Rh
    int rh_compatible = strchr(blood_donor, '-') != NULL || strchr(blood_patient, '+') != NULL;
    return abo_compatible && rh_compatible;
}
//
//
//verificar
int verify_Donation(struct patient *patient,struct user_data_donor *donor) {//verificar a compatibilidade
    if (donor == NULL || patient == NULL) {
        return -1;
    }
    return verify_Compatibility(patient, donor);
}
int verify_Availability(struct patient *patient, struct user_data_donor *donor) {//verificar a disponibilidade
    if (patient == NULL || donor == NULL) {
        return -1;
    }
    if (strcmp(donor -> donor_availability, "Disponivel") == 0 &&
        strcmp(patient -> patient_availability, "Disponivel") == 0) {
        return 1;
    }
    if (strcmp(donor -> donor_availability, "Indisponivel") != 0 &&
        strcmp(patient -> patient_availability, "Disponivel") != 0) {
        return -1;
        }
    if (strcmp(donor -> donor_availability, "Disponivel") == 0 &&
        strcmp(patient -> patient_availability, "Indisponivel") != 0) {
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
        return compatibility;
}
int verify_Organ(struct patient *patient, struct user_data_donor *donor) { // ver oq isso aq faz
    if (patient == NULL || donor == NULL) {
        return -1;
    }

    if (strcmp(patient->necessary_organ_patient,
               donor->necessary_organ) == 0) {
        return 1;
               }
    return 0;
}
int generate_Donation_ID() {//gerar um id opara a doaç
    FILE *arquivo = fopen("./data/donations.txt", "r");
    if (arquivo == NULL) {
        return 1;
    }
    int id;
    int maior_id = 0;
    char linha[256];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d;", &id) == 1) {
            if (id > maior_id) {
                maior_id = id;
            }
        }
    }

    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    if (erro_leitura || erro_fechamento == EOF || maior_id == INT_MAX) {
        return -1;
        }
    return maior_id + 1;
}
int save_Donation(struct donation *donation) {
    if (donation == NULL) {
        return 0;
    }
    FILE *arquivo = fopen("./data/donations.txt", "a");
    if (arquivo == NULL) {
        return 0;
    }
    int resultado = fprintf(
        arquivo,
        "%d;%d;%d;%s;%lld\n",
        donation->donation_ID,
        donation->donor_ID,
        donation->patient_ID,
        donation->donated_organ,
        (long long)donation->donation_date
    );
    int fechou = fclose(arquivo);
    if (resultado < 0 || fechou == EOF) {
        return 0;
    }
    return 1;
}

int register_Donation(struct patient *patient, struct user_data_donor * donor) {
    if (patient == NULL || donor == NULL) {
        return -1;
    }
    struct donation new_donation = {0}; // {0} -> inicializa todos os campos da struct com valores 0
    new_donation.donation_ID = generate_Donation_ID();
    if (new_donation.donation_ID <= 0) {
        return 0;
    }
    new_donation.patient_ID = patient -> ID_patient_search;
    new_donation.donor_ID = donor -> ID;
    if (strlen(donor -> necessary_organ) >= sizeof(new_donation.donated_organ)) {
        return 0;
    }
    strcpy(new_donation.donated_organ, donor -> necessary_organ);
    new_donation.donation_date = time(NULL);
    if (new_donation.donation_date == (time_t)-1) {
        return 0;
    }
    if (save_Donation(&new_donation) != 1) {
        return 0;
    }
    return 1;
}
Result_Donation make_Donation(struct patient *patient, struct user_data_donor *donor) {//dar retorno correspondente aos problemas apresentados
    if (patient == NULL || donor ==NULL) {
        return DONATION_ERROR_ARGUMENTS;
    }
    int availability = verify_Availability(patient, donor);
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
    int duplicate = donation_already_registered(donor);//impedir que aconteçam mais de uma doação igual
    if (duplicate == 1) {
        return DONATION_ALREADY_REGISTERED;
    }
    if (duplicate == -1) {
        return DONATION_ERROR_REGISTRATION;
    }
    if (register_Donation(patient, donor) != 1) {
        return DONATION_ERROR_REGISTRATION;
    }
    strcpy(donor -> donor_availability, "Indisponivel");
    strcpy(patient -> patient_availability, "Indisponivel");
    salvar_alteracao_dados_donor(donor);
    salvar_alteracao_patient(patient);
    return DONATION_SUCCESS;
}
void show_Result_Donation(Result_Donation result) {//diversos casos para o resdoaçâoção feita e os casos para possiveis problemas na doação e eo caapenas um printf para cadsa caso definido na função de cima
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
        case DONATION_ALREADY_REGISTERED:
            printf("Doação já registrada!\n");
            break;
        default:
            printf("Erro desocnhecido!\n");
            break;
    }
}
int load_Donation_history(struct donation **donation_history) {
    *donation_history = NULL;
    FILE *arquivo;
    arquivo = fopen("./data/donations.txt", "r");
    if (arquivo == NULL) {
        printf("Histórico vazio ou não encontrado!\n");
        return -1;
    }
    int i = 0;//contador
    int id_donation;
    int id_donor;
    int id_patient;
    char organ[20];
    long long data;
    int campos_lidos;
    while ((campos_lidos = fscanf(arquivo, "%d;%d;%d;%19[^;];%lld",
                                  &id_donation, &id_donor, &id_patient, organ, &data)) == 5) {
        struct donation *temp = realloc(*donation_history, (i+1) * sizeof(struct donation));//possibilita o registro de multiplos registoros
        if (temp == NULL) {
            printf("Erro ao alocar memória!\n");
            free(*donation_history);
            *donation_history = NULL;
            fclose(arquivo);
            return -1;
        }
        *donation_history = temp;
        (*donation_history)[i] = (struct donation){0};//limpar e preencher a struct
        (*donation_history)[i].donation_ID = id_donation;
        (*donation_history)[i].donor_ID = id_donor;
        (*donation_history)[i].patient_ID = id_patient;
        snprintf((*donation_history)[i].donated_organ, sizeof((*donation_history)[i].donated_organ), "%s", organ);
        (*donation_history)[i].donation_date = (time_t)data;
        i++;
    }
    int erro_leitura = ferror(arquivo);
    int erro_fechamento = fclose(arquivo);
    if (campos_lidos != EOF || erro_leitura || erro_fechamento == EOF) {
        free(*donation_history);
        *donation_history = NULL;
        return -1;
    }
    if (i == 0) {
        printf("Nenhuma doação registrada!\n");
        return 0;
    }
    return i;
}
int find_Compatible_Patient(struct user_data_donor *donor, struct patient *patient) {
    if (donor == NULL || patient == NULL || strcmp(donor -> donor_availability, "Disponivel") !=0) {
        return -1;
    }
    struct patient *queues[TOTAL_ORGAOS] ={0};
    carregar_filas(queues);
    int found = 0;
    for (int i = 0; i < TOTAL_ORGAOS; i++) {
        while (queues[i] != NULL) {
            struct patient *current =queues[i];
            queues[i] = current->prox;
            if (!found &&
                strcmp(current->patient_availability, "Disponivel") == 0 &&
                verify_Organ(current, donor) == 1 &&
                verify_Donation(current, donor) == 1) {
                *patient = *current;
                patient->prox = NULL;
                found = 1;
                }
            free(current);
        }
    }
    return found;
}
int donation_already_registered(struct user_data_donor *donor) {
    FILE *arquivo;
    arquivo = fopen("./data/donations.txt", "r");
    if (arquivo == NULL) {
        return -1;
    }
    char line[256];
    char organ[20];
    int donor_ID;
    long long donation_date;
    int result = 0;
    while (fgets(line,sizeof(line), arquivo) != NULL) {
        if (sscanf(line,"%*d;%d;%*d;%19[^;];%lld", &donor_ID,organ, &donation_date) != 3) {
            result = -1;
            break;
        }
        if (donor_ID == donor->ID && strcmp(organ, donor->necessary_organ) == 0) {
            result = 1;
            break;
        }
    }
    if (ferror(arquivo)) {
        result = -1;
    }
    if (fclose(arquivo) == EOF) {
        result = -1;
    }
    return result;
}