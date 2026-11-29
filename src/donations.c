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
    if (compatible == 1) {
        return 1;
    }else {
        return 0;
    }
}
//consertar a bosta aqui embaixo( ex.:patient -> patient_status)
int verify_Availability(char Donor_Availability[], char Patient_Availability[]) {//verificar a disponibilidade
    if (Donor_Availability == NULL || Patient_Availability == NULL) {
        return -1;
    }
    if (strcmp(Donor_Availability, "DISPONIVEL") == 0 && strcmp(Patient_Availability,"DISPONIVEL") == 0){
        return 1;
    }
    if (strcmp(Donor_Availability, "INDISPONIVEL") == 0 || strcmp(Patient_Availability, "INDISPONIVEL") == 0) {
        return 0;
    }
}/* preciso achar um meio que eu consiga voltar resultados diferentes alem de 1 e 0
para os varios casos, não se faz necessario botar o printf em nehuma das funções
de verificação, apenas quando eu for fazer a função de consulta eu devo chamar os valores
e fazer um if para cada caso, apos isso, faço o printf
*/
int consultCompatibility(struct patient *patient, struct user_data_donor *donor) {
    if (donor == NULL || patient == NULL) {
        printf("Erro: pacinete ou doador não encontrados/nulos!\n");
        return compatible;
    }
    int compatibility = verify_Donation(patient -> blood_type_patient, donor -> blood_type);
    if (status == -1) {
        printf("Erro: tipo sanguíneo do paciente ou do doador não encontrados/nulos!\n");
    }else if (status == 0) {
        printf("Incompatível: o tipo sanguíneo do paciente é incompatível com o tipo sanguíneo do doador!\n");
    }else {
        printf("Os tipos sanguíneos são compatíveis, uma doação pode acontecer!\n");
    }
    return status;
}

int show_Priority(struct patient *patient) {
    if (patient == NULL) {
        return -1;
    }
    int priority_status = verify_Priority(patient -> priority_patient);
    if (patient == 1) {

    }
    if (patient == 2) {

    }
    if (patient == 3) {

    }
    if (patient == 4) {

    }
}
ResultadoDoacao make_Donation(struct patient *patient, struct user_data_donor) {
    if (patient == NULL || donor ==NULL) {
        return DOACAO_ERRO_ARGUMENTOS;
    }
    int availability = verify_Availability(donor -> donor_status, patient -> donor_status);
    if (availability == 0) {
        return DOACAO_INDISPONIVEL;
    }
    if (availability !== 1) {
        return DOACAO_STATUS_INVALIDO;
    }
    int compatibility = verify_Donation(patient, donor);
    if (compatibility == 0) {
        return DOACAO_SANGUE_INCOMPATIVEL;
    }
    if (compatibility !== 1) {
        return DOACAO_ERRO_TIPO_SANGUINEO;
    }
    int organ = verify_Organ(patient, donor);
    if (organ == 0) {
        return DOACAO_ORGAO_INCOMPATIVEL;
    }
    if (organ != 1) {
        return DOACAO_ERRO_ORGAO;
    }
    if (register_Donation(patient, donor) != 1) {
        return DOACAO_ERRO_REGISTRO;
    }
    return DOACAO_SUCESSO;
}
/*ResultadoDoacao resultado = make_Donation(&p, &d);

switch (resultado) {
    case DOACAO_SUCESSO:
        printf("Doacao registrada com sucesso!\n");
        break;

    case DOACAO_INDISPONIVEL:
        printf("O doador, o paciente ou ambos estao indisponiveis.\n");
        break;

    case DOACAO_SANGUE_INCOMPATIVEL:
        printf("Os tipos sanguineos sao incompativeis.\n");
        break;

    case DOACAO_ORGAO_INCOMPATIVEL:
        printf("O orgao nao atende a solicitacao do paciente.\n");
        break;

    case DOACAO_ERRO_REGISTRO:
        printf("Nao foi possivel concluir o registro da doacao.\n");
        break;

    default:
        printf("Doacao nao realizada: dados invalidos. Codigo: %d\n",
               resultado);
        break;
}
*/
