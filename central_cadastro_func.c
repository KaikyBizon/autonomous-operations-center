#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define LEN_OP 50
#define LEN_EQ 150

typedef struct {
    int id_operador;
    char nome_operador[72];
    char setor_operador[6];
    int nivel_operacional;
    int status_operador;
    int operacoes_realizadas;
    int equips;
    int registrado;
} cadastro_operador;

typedef struct {
    char id_equipamento[5];
    int tipo_equipamento;
    int estado_equipamento;
    int nivel_prioridade_equipamento;
    int idx_op;
    char setor_associado[6];
    int registrado;
} cadastro_equipamento;

void minusculo(char str[]);
void maiusculo(char str[]);
void limparBuffer();
void esperar();
void receber_opcao(int *opt, int min, int max);
int excedeu(char str[]);
int id_invalido(char str[], int len, int alpha);
void verificar_busca_id(char str_verificado[], char formato[], char busca[], int len, int alpha);
void print_tipo_equip(int tipo);
void print_status_op(int status);
void print_estado_equip(int estado);
void print_prioridade_equip(int prioridade);
int verificar_disponibilidade(cadastro_operador cad_op[], int id, cadastro_equipamento *equip, int v_mesmo, int v_setor);
int mudar_operador(cadastro_operador cad_op[], cadastro_equipamento *equip, int v_mesmo, int v_setor);
void atualizar_op_equips(cadastro_operador *op, int val);
void listar_eq_do_op(cadastro_operador cad_op[], cadastro_equipamento cad_equip[], int idx);
int maior_nome(cadastro_operador cad_op[]);
void print_chars(char c, int n);

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores);
void listar_operadores_por_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]);
void listar_equipamentos_por_setor(cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]);
void relatorio_geral_setor(cadastro_operador cad_op[], int total_ops, cadastro_equipamento cad_eq[], int total_eq, char setorBusca[]);
void operador_mais_ativo_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]);

int main(){
    setlocale(LC_ALL, "portuguese");

    // cadastro_operador cad_op[LEN_OP];
    // cadastro_equipamento cad_equip[LEN_EQ];
    int opcao_selecionada;
    int erro, flag, final = 0;
    int id_op;
    int cont_op = 0, cont_equip = 0;
    char buffer_id[6];
    char busca_consultar[72];
    int idx;
    char alternativa;

    //comentar este for quando for testar
    // for (int i = 0; i < LEN_OP; i++) {
    //     cad_op[i].id_operador = 1000 + i;
    //     cad_op[i].registrado = 0;
    // }
    cont_op = 50;
    cadastro_operador cad_op[50] = {
    {1000, "Ana Silva", "TI01", 1, 1, 0, 1, 1},
    {1001, "Bruno Santos", "RH02", 2, 1, 1, 1, 1},
    {1002, "Carlos Oliveira", "RH02", 2, 1, 1, 1, 1},
    {1003, "Diana Souza", "QC04", 1, 4, 3, 1, 1},
    {1004, "Eduardo Rodrigues", "LO05", 2, 1, 4, 2, 1},
    {1005, "Fernanda Ferreira", "AD06", 3, 2, 5, 3, 1},
    {1006, "Gabriel Almeida", "TI07", 1, 3, 6, 1, 0},
    {1007, "Helena Silva", "RH08", 2, 4, 7, 2, 1},
    {1008, "Ana Santos", "PR09", 3, 1, 8, 3, 1},
    {1009, "Bruno Oliveira", "QC10", 1, 2, 9, 1, 1},
    {1010, "Carlos Souza", "LO11", 2, 3, 10, 2, 1},
    {1011, "Diana Rodrigues", "AD12", 3, 4, 0, 3, 1},
    {1012, "Eduardo Ferreira", "TI13", 1, 1, 1, 1, 1},
    {1013, "Fernanda Almeida", "RH14", 2, 2, 2, 2, 1},
    {1014, "Gabriel Silva", "PR15", 3, 3, 3, 3, 1},
    {1015, "Helena Santos", "QC16", 1, 4, 4, 1, 1},
    {1016, "Ana Oliveira", "LO17", 2, 1, 5, 2, 1},
    {1017, "Bruno Souza", "AD18", 3, 2, 6, 3, 1},
    {1018, "Carlos Rodrigues", "TI19", 1, 3, 7, 1, 1},
    {1019, "Diana Ferreira", "RH20", 2, 4, 8, 2, 1},
    {1020, "Eduardo Almeida", "PR21", 3, 1, 9, 3, 1},
    {1021, "Fernanda Silva", "QC22", 1, 2, 10, 1, 1},
    {1022, "Gabriel Santos", "LO23", 2, 3, 0, 2, 1},
    {1023, "Helena Oliveira", "AD24", 3, 4, 1, 3, 1},
    {1024, "Ana Souza", "TI25", 1, 1, 2, 1, 1},
    {1025, "Bruno Rodrigues", "RH26", 2, 2, 3, 2, 1},
    {1026, "Carlos Ferreira", "PR27", 3, 3, 4, 3, 1},
    {1027, "Diana Almeida", "QC28", 1, 4, 5, 1, 1},
    {1028, "Eduardo Silva", "LO29", 2, 1, 6, 2, 1},
    {1029, "Fernanda Santos", "AD30", 3, 2, 7, 3, 1},
    {1030, "Gabriel Oliveira", "TI31", 1, 3, 8, 1, 1},
    {1031, "Helena Souza", "RH32", 2, 4, 9, 2, 1},
    {1032, "Ana Rodrigues", "PR33", 3, 1, 10, 3, 1},
    {1033, "Bruno Ferreira", "QC34", 1, 2, 0, 1, 1},
    {1034, "Carlos Almeida", "LO35", 2, 3, 1, 2, 1},
    {1035, "Diana Silva", "AD36", 3, 4, 2, 3, 1},
    {1036, "Eduardo Santos", "TI37", 1, 1, 3, 1, 1},
    {1037, "Fernanda Oliveira", "RH38", 2, 2, 4, 2, 1},
    {1038, "Gabriel Souza", "PR39", 3, 3, 5, 3, 1},
    {1039, "Helena Rodrigues", "QC40", 1, 4, 6, 1, 1},
    {1040, "Ana Ferreira", "LO41", 2, 1, 7, 2, 1},
    {1041, "Bruno Almeida", "AD42", 3, 2, 8, 3, 1},
    {1042, "Carlos Silva", "TI43", 1, 3, 9, 1, 1},
    {1043, "Diana Santos", "RH44", 2, 4, 10, 2, 1},
    {1044, "Eduardo Oliveira", "PR45", 3, 1, 0, 3, 1},
    {1045, "Fernanda Souza", "QC46", 1, 2, 1, 1, 1},
    {1046, "Gabriel Rodrigues", "LO47", 2, 3, 2, 2, 1},
    {1047, "Helena Ferreira", "AD48", 3, 4, 3, 3, 1},
    {1048, "Ana Almeida", "TI49", 1, 1, 4, 1, 1},
    {1049, "Bruno Silva", "RH50", 2, 2, 5, 2, 1}
};

cont_equip = 130;
cadastro_equipamento cad_equip[150] = {
    {"A00",1,1,1,0 ,"AA00",1},
    {"B01",2,2,2,1 ,"AB01",1},
    {"C02",3,3,3,2 ,"AC02",1},
    {"D03",4,1,1,3 ,"AD03",1},
    {"E04",1,2,2,4 ,"AE04",1},
    {"F05",2,3,3,5 ,"AF05",1},
    {"G06",3,1,1,6 ,"AG06",1},
    {"H07",4,2,2,7 ,"AH07",1},
    {"I08",1,3,3,8 ,"AI08",1},
    {"J09",2,1,1,9 ,"AJ09",1},
    {"K10",3,2,2,10,"AK10",1},
    {"L11",4,3,3,11,"AL11",1},
    {"M12",1,1,1,12,"AM12",1},
    {"N13",2,2,2,13,"AN13",1},
    {"O14",3,3,3,14,"AO14",1},
    {"P15",4,1,1,15,"AP15",1},
    {"Q16",1,2,2,16,"AQ16",1},
    {"R17",2,3,3,17,"AR17",1},
    {"S18",3,1,1,18,"AS18",1},
    {"T19",4,2,2,19,"AT19",1},
    {"U20",1,3,3,20,"AU20",1},
    {"V21",2,1,1,21,"AV21",1},
    {"W22",3,2,2,22,"AW22",1},
    {"X23",4,3,3,23,"AX23",1},
    {"Y24",1,1,1,24,"AY24",1},
    {"Z25",2,2,2,25,"AZ25",1},

    {"A26",3,3,3,26,"BA26",1},
    {"B27",4,1,1,27,"BB27",1},
    {"C28",1,2,2,28,"BC28",1},
    {"D29",2,3,3,29,"BD29",1},
    {"E30",3,1,1,30,"BE30",1},
    {"F31",4,2,2,31,"BF31",1},
    {"G32",1,3,3,32,"BG32",1},
    {"H33",2,1,1,33,"BH33",1},
    {"I34",3,2,2,34,"BI34",1},
    {"J35",4,3,3,35,"BJ35",1},
    {"K36",1,1,1,36,"BK36",1},
    {"L37",2,2,2,37,"BL37",1},
    {"M38",3,3,3,38,"BM38",1},
    {"N39",4,1,1,39,"BN39",1},
    {"O40",1,2,2,40,"BO40",1},
    {"P41",2,3,3,41,"BP41",1},
    {"Q42",3,1,1,42,"BQ42",1},
    {"R43",4,2,2,43,"BR43",1},
    {"S44",1,3,3,44,"BS44",1},
    {"T45",2,1,1,45,"BT45",1},
    {"U46",3,2,2,46,"BU46",1},
    {"V47",4,3,3,47,"BV47",1},
    {"W48",1,1,1,48,"BW48",1},
    {"X49",2,2,2,49,"BX49",1},

    {"Y50",3,3,3,0 ,"BY50",1},
    {"Z51",4,1,1,1 ,"BZ51",1},
    {"A52",1,2,2,2 ,"CA52",1},
    {"B53",2,3,3,3 ,"CB53",1},
    {"C54",3,1,1,4 ,"CC54",1},
    {"D55",4,2,2,5 ,"CD55",1},
    {"E56",1,3,3,6 ,"CE56",1},
    {"F57",2,1,1,7 ,"CF57",1},
    {"G58",3,2,2,8 ,"CG58",1},
    {"H59",4,3,3,9 ,"CH59",1},
    {"I60",1,1,1,10,"CI60",1},
    {"J61",2,2,2,11,"CJ61",1},
    {"K62",3,3,3,12,"CK62",1},
    {"L63",4,1,1,13,"CL63",1},
    {"M64",1,2,2,14,"CM64",1},
    {"N65",2,3,3,15,"CN65",1},
    {"O66",3,1,1,16,"CO66",1},
    {"P67",4,2,2,17,"CP67",1},
    {"Q68",1,3,3,18,"CQ68",1},
    {"R69",2,1,1,19,"CR69",1},
    {"S70",3,2,2,20,"CS70",1},
    {"T71",4,3,3,21,"CT71",1},
    {"U72",1,1,1,22,"CU72",1},
    {"V73",2,2,2,23,"CV73",1},
    {"W74",3,3,3,24,"CW74",1},
    {"X75",4,1,1,25,"CX75",1},
    {"Y76",1,2,2,26,"CY76",1},
    {"Z77",2,3,3,27,"CZ77",1},

    {"A78",3,1,1,28,"DA78",1},
    {"B79",4,2,2,29,"DB79",1},
    {"C80",1,3,3,30,"DC80",1},
    {"D81",2,1,1,31,"DD81",1},
    {"E82",3,2,2,32,"DE82",1},
    {"F83",4,3,3,33,"DF83",1},
    {"G84",1,1,1,34,"DG84",1},
    {"H85",2,2,2,35,"DH85",1},
    {"I86",3,3,3,36,"DI86",1},
    {"J87",4,1,1,37,"DJ87",1},
    {"K88",1,2,2,38,"DK88",1},
    {"L89",2,3,3,39,"DL89",1},
    {"M90",3,1,1,40,"DM90",1},
    {"N91",4,2,2,41,"DN91",1},
    {"O92",1,3,3,42,"DO92",1},
    {"P93",2,1,1,43,"DP93",1},
    {"Q94",3,2,2,44,"DQ94",1},
    {"R95",4,3,3,45,"DR95",1},
    {"S96",1,1,1,46,"DS96",1},
    {"T97",2,2,2,47,"DT97",1},
    {"U98",3,3,3,48,"DU98",1},
    {"V99",4,1,1,49,"DV99",1},

    {"W00",1,2,2,0 ,"DW00",1},
    {"X01",2,3,3,1 ,"DX01",1},
    {"Y02",3,1,1,2 ,"DY02",1},
    {"Z03",4,2,2,3 ,"DZ03",1},
    {"A04",1,3,3,4 ,"EA04",1},
    {"B05",2,1,1,5 ,"EB05",1},
    {"C06",3,2,2,6 ,"EC06",1},
    {"D07",4,3,3,7 ,"ED07",1},
    {"E08",1,1,1,8 ,"EE08",1},
    {"F09",2,2,2,9 ,"EF09",1},
    {"G10",3,3,3,10,"EG10",1},
    {"H11",4,1,1,11,"EH11",1},
    {"I12",1,2,2,12,"EI12",1},
    {"J13",2,3,3,13,"EJ13",1},
    {"K14",3,1,1,14,"EK14",1},
    {"L15",4,2,2,15,"EL15",1},
    {"M16",1,3,3,16,"EM16",1},
    {"N17",2,1,1,17,"EN17",1},
    {"O18",3,2,2,18,"EO18",1},
    {"P19",4,3,3,19,"EP19",1},
    {"Q20",1,1,1,20,"EQ20",1},
    {"R21",2,2,2,21,"ER21",1},
    {"S22",3,3,3,22,"ES22",1},
    {"T23",4,1,1,23,"ET23",1},
    {"U24",1,2,2,24,"EU24",1},
    {"V25",2,3,3,25,"EV25",1},
    {"W26",3,1,1,26,"EW26",1},
    {"X27",4,2,2,27,"EX27",1},
    {"Y28",1,3,3,28,"EY28",1},
    {"Z29",2,1,1,29,"EZ29",1}
};

    // strcpy(cad_equip[0].id_equipamento, "A00");
    // cad_equip[0].registrado = 0;
    // cad_equip[0].idx_op = LEN_OP;
    //
    // for (int i = 1; i < LEN_EQ; i++) {
    //     cad_equip[i].registrado = 0;
    //     cad_equip[i].idx_op = LEN_OP;
    //     strcpy(cad_equip[i].id_equipamento, cad_equip[i - 1].id_equipamento);
    //
    //     for (int j = 2; j >= 0; j--) {
    //         if (j > 0) {
    //             if (cad_equip[i].id_equipamento[j] < '9') {
    //                 cad_equip[i].id_equipamento[j]++;
    //                 break;
    //             } else {
    //                 cad_equip[i].id_equipamento[j] = '0';
    //             }
    //         } else {
    //             if (cad_equip[i].id_equipamento[j] < 'Z') {
    //                 cad_equip[i].id_equipamento[j]++;
    //             } else {
    //                 cad_equip[i].id_equipamento[j] = 'A';
    //             }
    //         }
    //     }
    // }

    while (final == 0) {
        system("cls");

        printf(
            "Selecione uma opcao: \n"
            "1. Cadastrar operador\n"
            "2. Cadastrar equipamento\n"
            "3. Atualizar cadastro\n"
            "4. Consultar registro\n"
            "5. Gerar relatorio operacional\n"
            "6. Finalizar programa\n\n"
            );

        receber_opcao(&opcao_selecionada, 1, 6);

        switch (opcao_selecionada) {
            case 1:
                system("cls");
                if (cont_op >= LEN_OP) {
                    printf("Limite de operadores atingido!\n\n");
                    esperar();
                    break;
                }

                for (int i = 0; i < LEN_OP; i++) {
                    if (cad_op[i].registrado == 0) {
                        idx = i;
                        break;
                    }
                }
                cad_op[idx].equips = 0;

                system("cls");
                printf("-------------------------------------------CADASTRO DE OPERADOR-------------------------------------------");
                printf("\nID do operador: %d\n\n", cad_op[idx].id_operador);

                do {
                    printf("Digite o nome do operador: ");
                    fgets(cad_op[idx].nome_operador, 72, stdin);

                    erro = excedeu(cad_op[idx].nome_operador);

                    if (erro == 1 || strlen(cad_op[idx].nome_operador) < 3){
                        printf("Formato de nome invalido!\n\n");
                    }

                } while (erro == 1 || strlen(cad_op[idx].nome_operador) < 3);

                verificar_busca_id("setor do operador", "AA99", cad_op[idx].setor_operador, 4, 2);
                maiusculo(cad_op[idx].setor_operador);

                printf("Nivel operacional do operador:\n\n"
                        "1. Basico\n"
                        "2. Intermediario\n"
                        "3. Supervisor tecnico\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);
                cad_op[idx].nivel_operacional = opcao_selecionada;

                printf("\nStatus do operador:\n\n"
                        "1. Ativo\n"
                        "2. Ocupado\n"
                        "3. Inativo\n"
                        "4. Bloqueado\n\n");

                receber_opcao(&opcao_selecionada, 1, 4);
                cad_op[idx].status_operador = opcao_selecionada;

                do {
                    printf("\nDigite a quantidade de operacoes ja realizadas pelo operador: ");
                    flag = scanf("%d", &cad_op[idx].operacoes_realizadas);
                    limparBuffer();

                    if (flag == 0) {
                        printf("O valor deve ser numerico.\n");
                    } else if (cad_op[idx].operacoes_realizadas < 0) {
                        printf("O valor nao pode ser negativo.\n");
                    }
                } while (flag == 0 || cad_op[idx].operacoes_realizadas < 0);

                cad_op[idx].registrado = 1;
                cont_op++;

                printf("Operador registrado com sucesso!\n\n");
                esperar();
                break;

            case 2:
                system("cls");
                if (cont_equip >= LEN_EQ) {
                    printf("Limite de equipamentos atingido!\n\n");
                    esperar();
                    break;
                }

                for (int i = 0; i < LEN_EQ; i++) {
                    if (cad_equip[i].registrado == 0) {
                        idx = i;
                        break;
                    }
                }

                printf("-------------------------------------------CADASTRO DE EQUIPAMENTO-------------------------------------------\n\n");
                printf("ID do equipamento: %s\n\n", cad_equip[idx].id_equipamento);

                verificar_busca_id("setor do equipamento", "AA99", cad_equip[idx].setor_associado, 4, 2);

                printf("Selecione o estado operacional do equipamento:\n\n"
                        "1. Ativo\n"
                        "2. Inativo\n"
                        "3. Manutenção\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);
                cad_equip[idx].estado_equipamento = opcao_selecionada;

                if (opcao_selecionada == 1) {
                    erro = mudar_operador(cad_op, &cad_equip[idx], 0, 1);

                    if (erro != 0) {
                        break;
                    }
                } else {
                    cad_equip[idx].idx_op = LEN_OP;
                }

                printf("\nSelecione o tipo de equipamento: \n\n"
                        "1. Drone\n"
                        "2. Camera\n"
                        "3. Cancela de acesso\n"
                        "4. Catraca digital\n\n");

                receber_opcao(&opcao_selecionada, 1, 4);
                cad_equip[idx].tipo_equipamento = opcao_selecionada;

                printf("\nSelecione o nível de prioridade do equipamento:\n\n"
                        "1. Baixa\n"
                        "2. Media\n"
                        "3. Alta\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);
                cad_equip[idx].nivel_prioridade_equipamento = opcao_selecionada;

                cad_equip[idx].registrado = 1;
                cont_equip++;

                printf("\nEquipamento cadastrado com sucesso!\n\n");
                esperar();
                break;

            case 3:
                system("cls");
                printf("Atualizar:\n\n"
                        "1. Equipamento\n"
                        "2. Operador\n\n");

                receber_opcao(&opcao_selecionada, 1, 2);

                switch (opcao_selecionada) {
                    case 1:
                        system("cls");
                        if (cont_equip == 0) {
                            printf("Nenhum equipamento registrado!\n\n");
                            esperar();
                            break;
                        }

                        verificar_busca_id("ID do equipamento", "A99", buffer_id, 3, 1);
                        maiusculo(buffer_id);

                        erro = 1;
                        for (int i = 0; i < LEN_EQ; i++) {
                            if (cad_equip[i].registrado == 1 && strcmp(cad_equip[i].id_equipamento, buffer_id) == 0) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("Equipamento não encontrado.\n");
                            esperar();
                            break;
                        }

                        while (final == 0) {
                            system("cls");
                            printf("Equipamento %s - ", cad_equip[idx].id_equipamento);
                            print_tipo_equip(cad_equip[idx].tipo_equipamento);
                            printf("\n\n");

                            printf("Atualizar equipamento:\n\n"
                                    "1. Estado operacional\n"
                                    "2. Operador responsável\n"
                                    "3. Setor associado\n"
                                    "4. Nível de prioridade\n"
                                    "5. Desativar\n"
                                    "6. Voltar ao menu principal\n\n");

                            receber_opcao(&opcao_selecionada, 1, 6);

                            system("cls");
                            printf("Equipamento %s - ", cad_equip[idx].id_equipamento);
                            print_tipo_equip(cad_equip[idx].tipo_equipamento);

                            switch (opcao_selecionada) {
                                case 1:
                                    printf("\nEstado atual: ");
                                    print_estado_equip(cad_equip[idx].estado_equipamento);
                                    printf("\n\n");

                                    printf("Atualizar estado:\n"
                                            "1. Ativo\n"
                                            "2. Inativo\n"
                                            "3. Manutenção\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 3);

                                    if (cad_equip[idx].estado_equipamento == opcao_selecionada) {
                                        printf("O equipamento já está no estado ");
                                        print_estado_equip(opcao_selecionada);
                                        printf("!\n\n");
                                        esperar();
                                        break;
                                    }

                                    switch (opcao_selecionada) {
                                        case 1:
                                            erro = mudar_operador(cad_op, &cad_equip[idx], 0, 1);
                                            break;
                                        case 2:
                                        case 3:
                                            atualizar_op_equips(&cad_op[cad_equip[idx].idx_op], -1);
                                            cad_equip[idx].idx_op = LEN_OP;
                                            erro = 0;
                                            break;
                                    }

                                    if (erro == 0) {
                                        cad_equip[idx].estado_equipamento = opcao_selecionada;

                                        printf("\nEstado atualizado com sucesso!\n\n");
                                        esperar();
                                    }
                                    break;
                                case 2:
                                    printf("\nSetor: %s\n\n", cad_equip[idx].setor_associado);

                                    if (cad_equip[idx].idx_op == LEN_OP) {
                                        printf("Equipamento no estado ");
                                        print_estado_equip(cad_equip[idx].estado_equipamento);
                                        printf(". Altere-o para vincular um operador.\n\n");
                                        esperar();
                                        break;
                                    }

                                    printf("Operador atual: %d - %s\n\n",
                                            cad_op[cad_equip[idx].idx_op].id_operador,
                                            cad_op[cad_equip[idx].idx_op].nome_operador);

                                    erro = mudar_operador(cad_op, &cad_equip[idx], 1, 1);

                                    if (erro == 0) {
                                        printf("\nOperador atualizado com sucesso!\n\n");
                                        esperar();
                                    }
                                    break;
                                case 3:
                                    printf("\nSetor atual: %s\n\n", cad_equip[idx].setor_associado);

                                    strcpy(buffer_id, cad_equip[idx].setor_associado);
                                    verificar_busca_id("setor", "AA99", cad_equip[idx].setor_associado, 4, 2);

                                    if (strcmp(buffer_id, cad_equip[idx].setor_associado) == 0) {
                                        printf("O equipamento já pertence a esse setor!\n\n");
                                        break;
                                    }

                                    erro = mudar_operador(cad_op, &cad_equip[idx], 1, 1);

                                    if (erro == 0) {
                                        printf("\nSetor atualizado com sucesso!\n\n");
                                        esperar();
                                    } else {
                                        strcpy(cad_equip[idx].setor_associado, buffer_id);
                                    }

                                    break;
                                case 4:
                                    printf("\nPrioridade atual: ");
                                    print_prioridade_equip(cad_equip[idx].nivel_prioridade_equipamento);

                                    printf("Atualizar prioridade:\n"
                                            "1. Baixa\n"
                                            "2. Média\n"
                                            "3. Alta\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 3);
                                    cad_equip[idx].nivel_prioridade_equipamento = opcao_selecionada;
                                    printf("\nPrioridade atualizada com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 5:
                                    printf("\n\nEssa ação não pode ser desfeita. Deseja prosseguir? [y/N] ");
                                    alternativa = toupper(getchar());
                                    limparBuffer();

                                    if (alternativa == 'Y') {
                                        cad_equip[idx].registrado = 0;
                                        cont_equip--;
                                        atualizar_op_equips(&cad_op[cad_equip[idx].idx_op], -1);
                                        printf("\nEquipamento desativado do registro.\n\n");
                                        final = 1;
                                        esperar();
                                    }
                                    break;
                                case 6:
                                    final = 1;
                                    break;
                            }
                        }
                        break;
                    case 2:
                        system("cls");
                        if (cont_op == 0) {
                            printf("Nenhum operador registrado!");
                            esperar();
                            break;
                        }

                        do {
                            printf("Digite o ID do operador: ");
                            flag = scanf("%d", &id_op);
                            limparBuffer();

                            if (flag == 0) {
                                printf("O ID deve ser numerico!\n");
                            } else if (id_op < 1000 || id_op > 1049) {
                                printf("ID fora dos limites!\n");
                            }
                        } while (flag == 0 || id_op < 1000 || id_op > 1049);

                        erro = 1;
                        for (int i = 0; i < LEN_OP; i++) {
                            if (cad_op[i].registrado == 1 && cad_op[i].id_operador == id_op) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("\nOperador não encontrado.\n\n");
                            esperar();
                            break;
                        }

                        while (final == 0) {
                            system("cls");
                            printf("\nOperador %d - %s\n\n", cad_op[idx].id_operador, cad_op[idx].nome_operador);

                            printf("Atualizar operador:\n\n"
                                    "1. Setor associado\n"
                                    "2. Status\n"
                                    "3. Quantidade de operações realizadas\n"
                                    "4. Desativar\n"
                                    "5. Voltar ao menu principal\n\n");

                            receber_opcao(&opcao_selecionada, 1, 4);

                            system("cls");
                            switch (opcao_selecionada) {
                                case 1:
                                    if (cad_op[idx].equips > 0) {
                                        printf("\nO operador ainda está responsável por %d equipamentos no setor %s:\n\n",
                                                cad_op[idx].equips, cad_op[idx].setor_operador);

                                        listar_eq_do_op(cad_op, cad_equip, idx);

                                        printf("\nTransfira-os para continuar.\n\n");
                                        esperar();
                                        break;
                                    }

                                    printf("Setor atual: %s\n\n", cad_op[idx].setor_operador);
                                    verificar_busca_id("setor", "AA99", buffer_id, 4, 2);
                                    strcpy(cad_op[idx].setor_operador, buffer_id);

                                    printf("Setor atualizado com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 2:
                                    if (cad_op[idx].status_operador == 2 &&
                                            cad_op[idx].equips == cad_op[idx].nivel_operacional) {
                                        printf("O operador está no limite de equipamentos:\n\n");
                                        listar_eq_do_op(cad_op, cad_equip, idx);

                                        printf("\nLibere-o para continuar.\n\n");
                                        esperar();
                                        break;
                                    }
                                    printf("Status atual: ");
                                    print_status_op(cad_op[idx].status_operador);

                                    printf("Atualizar status:\n"
                                            "1. Ativo\n"
                                            "2. Ocupado\n"
                                            "3. Inativo\n"
                                            "4. Bloqueado\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 4);

                                    if (opcao_selecionada == cad_op[idx].status_operador) {
                                        printf("O operador já está ");
                                        print_status_op(cad_op[idx].status_operador);
                                        printf(".\n\n");

                                        esperar();
                                        break;
                                    }

                                    if (opcao_selecionada == 3 || opcao_selecionada == 4) {
                                        if (cad_op[idx].equips > 0) {
                                            printf("\nO operador ainda está responsável por %d equipamentos:\n\n",
                                                    cad_op[idx].equips);

                                            listar_eq_do_op(cad_op, cad_equip, idx);

                                            printf("\nTransfira-os para continuar.\n\n");
                                            esperar();
                                            break;
                                        }
                                    }

                                    cad_op[idx].status_operador = opcao_selecionada;

                                    printf("\nStatus atualizado com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 3:
                                    printf("Operações realizadas: %d\n\n", cad_op[idx].operacoes_realizadas);
                                    do {
                                        printf("Digite a quantidade de operações realizadas pelo operador: ");
                                        flag = scanf("%d", &cad_op[idx].operacoes_realizadas);
                                        limparBuffer();

                                        if (flag == 0 || cad_op[idx].operacoes_realizadas < 0) {
                                            printf("Quantidade fora dos limites.\n\n");
                                        }
                                    } while (flag == 0);

                                    printf("\nOperações atualizadas com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 4:
                                    if (cad_op[idx].equips > 0) {
                                        printf("\nO operador ainda está responsável por %d equipamentos:\n\n",
                                                cad_op[idx].equips);

                                        listar_eq_do_op(cad_op, cad_equip, idx);

                                        printf("\nTransfira-os para continuar.\n\n");
                                        break;
                                    }

                                    printf("\n\nEssa ação não pode ser desfeita. Deseja prosseguir? [y/N] ");
                                    alternativa = toupper(getchar());
                                    limparBuffer();

                                    if (alternativa == 'Y') {
                                        cad_op[idx].registrado = 0;
                                        cont_op--;

                                        printf("Operador desativado do registro.\n\n");
                                        esperar();
                                    }
                                    break;
                                case 5:
                                    final = 1;
                                    break;
                            }
                        }
                        break;
                }

                final = 0;
                break;

            case 4:
                system("cls");
                printf("Selecione a opção que deseja consultar:\n\n"
                       "1. Consultar status de operador\n\n"
                       "2. Consultar estado operacional de equipamento\n\n"
                       "3. Pesquisar operadores disponiveis para operar equipamento em determinado setor\n");

                receber_opcao(&opcao_selecionada, 1, 3);

                switch (opcao_selecionada) {
                    case 1:
                        {
                            int achou_user = 0;
                            do {
                                printf("Digite o nome ou ID de um operador: ");
                                fgets(busca_consultar, 72, stdin);
                                busca_consultar[strcspn(busca_consultar, "\n")] = '\0';

                                if (strlen(busca_consultar) == 0) {
                                    printf("Entrada vazia. Tente novamente!\n");
                                    continue;
                                }

                                int eh_id = 1;
                                for (int i = 0; busca_consultar[i] != '\0'; i++) {
                                    if (!isdigit(busca_consultar[i])) {
                                        eh_id = 0;
                                        break;
                                    }
                                }

                                int digitou_id = 0;
                                if (eh_id) {
                                    digitou_id = atoi(busca_consultar);
                                    if (digitou_id < 1000 || digitou_id > 1049) {
                                        printf("ID invalido (deve ser entre 1000 e 1049). Tente novamente!\n");
                                        continue;
                                    }
                                }

                                for (int i = 0; i < LEN_OP; i++) {
                                    if (eh_id) {
                                        if (digitou_id == cad_op[i].id_operador && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("O operador %s está ", cad_op[i].nome_operador);
                                            print_status_op(cad_op[i].status_operador);
                                            printf("\n");
                                            break;
                                        }
                                    } else {
                                        if (strcmp(busca_consultar, cad_op[i].nome_operador) == 0 && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("O operador %s está ", cad_op[i].nome_operador);
                                            print_status_op(cad_op[i].status_operador);
                                            printf("\n");
                                            break;
                                        }
                                    }
                                }

                                if (!achou_user) {
                                    printf("Nenhum usuario encontrado com esse %s. Tente novamente!\n", eh_id ? "ID" : "nome");
                                } else {
                                    printf("Usuario encontrado com sucesso!\n");
                                }

                            } while (achou_user == 0);
                            esperar();
                        }
                        break;
                    case 2:
                        verificar_busca_id("ID do equipamento", "A99", busca_consultar, 3, 1);
                        maiusculo(busca_consultar);
                        erro = 1;
                        for (int i = 0; i < LEN_EQ; i++){
                            if (cad_equip[i].registrado == 1 && !strcmp(busca_consultar, cad_equip[i].id_equipamento)){
                                printf("Atualmente este equipamento estï¿½ ");
                                print_estado_equip(cad_equip[i].estado_equipamento);
                                printf("\n");
                                erro = 0;
                            }
                        }
                        if (erro) printf("Equipamento não cadastrado.\n");
                        esperar();
                        break;
                    case 3:
                        verificar_busca_id("Setor para busca", "AA99", busca_consultar, 4, 2);
                        maiusculo(busca_consultar);
                        erro = 1;
                        for (int k = 0; k < LEN_OP; k++){
                            if (cad_op[k].registrado == 1 && !strcmp(busca_consultar, cad_op[k].setor_operador) && cad_op[k].status_operador == 1){
                                printf("O operador %s estï¿½ disponï¿½vel para operar neste setor!\n", cad_op[k].nome_operador);
                                erro = 0;
                            }
                        }
                        if (erro) printf("Nenhum operador disponível para este setor.\n");
                        esperar();
                        break;
                }
                break;

            case 5:
                system("cls");
                printf("Menu de Relatorios Operacionais \n\n"
                       "1. Listar todos os operadores e suas informacoes\n"
                       "2. Listar ID, nome e status dos operadores de um setor\n"
                       "3. Listar todos os equipamentos de um setor\n"
                       "4. Listar Operadores e Equipamentos de um determinado setor\n"
                       "5. Listar o operador mais ativo de um determinado setor\n\n");

                receber_opcao(&opcao_selecionada, 1, 5);

                switch(opcao_selecionada) {
                    case 1:
                        listar_todos_operadores(cad_op, LEN_OP);
                        break;
                    case 2:
                        verificar_busca_id("setor para busca", "AA99", buffer_id, 4, 2);
                        listar_operadores_por_setor(cad_op, LEN_OP, buffer_id);
                        break;
                    case 3:
                        verificar_busca_id("setor para busca", "AA99", buffer_id, 4, 2);
                        listar_equipamentos_por_setor(cad_equip, LEN_EQ, buffer_id);
                        break;
                    case 4:
                        verificar_busca_id("setor para busca", "AA99", buffer_id, 4, 2);
                        relatorio_geral_setor(cad_op, LEN_OP, cad_equip, LEN_EQ, buffer_id);
                        break;
                    case 5:
                        verificar_busca_id("setor para busca", "AA99", buffer_id, 4, 2);
                        operador_mais_ativo_setor(cad_op, LEN_OP, buffer_id);
                        break;
                }
                esperar();
                break;

            case 6:
                system("cls");
                printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\tCentral de Operacoes Autonomas (Setor VX27) - FINALIZANDO...\n\n\n\n\n\n\n\n\n\n\n\n\n");
                final = 1;
                break;
        }
    }

    return 0;
}

void receber_opcao(int *opt, int min, int max) {
    int flag;
    do {
        printf("Opcao: ");
        flag = scanf("%d", opt);
        limparBuffer();

        if (flag == 0 || *opt > max || *opt < min) {
            printf("Opcao fora dos limites. Tente novamente.\n");
        }
    } while (flag == 0 || *opt > max || *opt < min);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void esperar() {
    printf("\nPressione Enter para voltar ao menu...");
    getchar();
}

void maiusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) str[i] = toupper(str[i]);
}

int excedeu(char str[]) {
    if (str[strlen(str) - 1] != '\n') {
        limparBuffer();
        return 1;
    }
    str[strcspn(str, "\n")] = '\0';
    return 0;
}

int id_invalido(char str[], int len, int alpha) {
    int relativo = (len - alpha) % len;
    for (int i = 0; i < alpha; i++) {
        if (!isalpha(str[i])) return 1;
    }
    for (int i = relativo; i < len; i++) {
        if (!isdigit(str[i])) return 1;
    }
    return 0;
}

void verificar_busca_id(char str_verificado[], char formato[], char busca[], int len, int alpha) {
    int erro;
    do {
        printf("Digite o %s: ", str_verificado);
        fgets(busca, len + 2, stdin);
        erro = excedeu(busca);

        if (erro == 1 || strlen(busca) < len) {
            printf("\nO %s deve ter %d caracteres!\n\n", str_verificado, len);
            erro = 1;
        } else {
            erro = id_invalido(busca, len, alpha);
            if (erro == 1) {
                if (alpha == 0) {
                    printf("\nO %s deve conter %d digitos!\n\n", str_verificado, len);
                } else {
                    printf("\nO %s deve conter %d letra e %d digitos em sequencia (EX: %s)!\n\n",
                            str_verificado, alpha, len - alpha, formato);
                }
            }
        }
    } while (erro == 1);

    maiusculo(busca);
}

int verificar_disponibilidade(cadastro_operador cad_op[], int id, cadastro_equipamento *equip, int v_mesmo, int v_setor) {
    int i;
    for (i = 0; i < LEN_OP; i++) {
        if (cad_op[i].id_operador == id) {
            break;
        }
    }

    if (cad_op[i].registrado == 1) {
        if (cad_op[i].status_operador == 1) {
            if (v_mesmo == 1 && i == (*equip).idx_op) {
                printf("O operador já está vinculado a este equipamento!\n\n");
                return 3;
            }

            if (v_setor == 1 && strcmp(cad_op[i].setor_operador, (*equip).setor_associado) != 0) {
                printf("O operador pertence a outro setor!\n\n");
                return 4;
            }

            if ((*equip).idx_op != LEN_OP) {
                atualizar_op_equips(&cad_op[(*equip).idx_op], -1);
            }

            (*equip).idx_op = i;
            atualizar_op_equips(&cad_op[(*equip).idx_op], 1);
            return 0;
        }

        printf("O operador não está disponível.\n\n");
        return 2;
    }

    printf("O ID do operador não está registrado.\n\n");
    return 1;
}

int mudar_operador(cadastro_operador cad_op[], cadastro_equipamento *equip, int v_mesmo, int v_setor) {
    int erro, id_op, flag;
    erro = 1;
    for (int i = 0; i < LEN_OP; i++) {
        if (cad_op[i].registrado == 1 &&
            cad_op[i].status_operador == 1) {

            if ((v_mesmo == 1 && i == (*equip).idx_op) ||
                (v_setor == 1 && strcmp(cad_op[i].setor_operador, (*equip).setor_associado) != 0)) {
                continue;
            }

            if (erro == 1) {
                erro = 0;
                printf("Operadores disponiveis:\n\n");
            }

            printf("%d - %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
        }
    }

    printf("\n");

    if (erro == 1) {
        printf("Nenhum operador disponível para o equipamento.\n\n");
        esperar();
        return 5;
    }

    do {
        if (v_mesmo == 1) {
            printf("Digite o ID do novo operador: ");
        } else {
            printf("Digite o ID do operador responsável: ");
        }

        flag = scanf("%d", &id_op);
        limparBuffer();

        if (flag == 0) {
            printf("O ID e composto por 4 digitos.\n\n");
        } else if (id_op < 1000 || id_op > 1049) {
            printf("ID fora dos limites.\n\n");
        } else {
            erro = verificar_disponibilidade(cad_op, id_op, equip, v_mesmo, v_setor);
        }

    } while (flag == 0 || (erro != 0 && erro != 3) || id_op < 1000 || id_op > 1049);

    return erro;
}

void atualizar_op_equips(cadastro_operador *op, int val) {
    (*op).equips += val;

    if ((*op).equips == (*op).nivel_operacional) {
        (*op).status_operador = 2;
    } else {
        (*op).status_operador = 1;
    }
}

void listar_eq_do_op(cadastro_operador cad_op[], cadastro_equipamento cad_equip[], int idx) {
    for (int i = 0; i < LEN_EQ; i++) {
        if (cad_equip[i].registrado == 1 && cad_equip[i].idx_op == idx) {
            printf("%s - ", cad_equip[i].id_equipamento);
            print_tipo_equip(cad_equip[i].tipo_equipamento);
            printf("\n");
        }
    }
}

void print_tipo_equip(int tipo) {
    switch (tipo) {
        case 1:
            printf("%-17s", "Drone");
            break;
        case 2:
            printf("%-17s", "Camera");
            break;
        case 3:
            printf("%-17s", "Cancela de acesso");
            break;
        case 4:
            printf("%-17s", "Catraca digital");
            break;
    }
}

void print_estado_equip(int estado) {
    switch (estado) {
        case 1:
            printf("Ativo");
            break;
        case 2:
            printf("Inativo");
            break;
        case 3:
            printf("Manutenção");
            break;
    }
}

void print_prioridade_equip(int prioridade) {
    switch (prioridade) {
        case 1:
            printf("Baixa");
            break;
        case 2:
            printf("Média");
            break;
        case 3:
            printf("Alta");
            break;
    }
}

void print_status_op(int status) {
    switch (status) {
        case 1:
            printf("%-9s", "Ativo");
            break;
        case 2:
            printf("%-9s", "Ocupado");
            break;
        case 3:
            printf("%-9s", "Inativo");
            break;
        case 4:
            printf("%-9s", "Bloqueado");
            break;
    }
}

void print_nivel_op(int nivel) {
    switch (nivel) {
        case 1:
            printf("%-14s", "Básico");
            break;
        case 2:
            printf("%-14s", "Intermediário");
            break;
        case 3:
            printf("%-13s", "Supervisor");
            break;
    }
}

int maior_nome(cadastro_operador cad_op[]) {
    int n = 0, len;
    for (int i = 0; i < LEN_OP; i++) {
        len = strlen(cad_op[i].nome_operador);
        if (len > n) {
            n = len;
        }
    }

    return n;
}

void print_chars(char c, int n) {
    for (int i = 0; i < n; i++) {
        printf("%c", c);
    }
}

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores) {
    int encontrou = 0, len = maior_nome(cad_op);
    system("cls");

    for(int i = 0; i < total_operadores; i++) {
        if (cad_op[i].registrado == 1) {
            if (encontrou == 0) {
                printf("\n");
                print_chars('-', (len + 1) / 2);
                printf("---------------------RELATÓRIO - TODOS OS OPERADORES---------------------");
                print_chars('-', (len + 1) / 2);
                printf("\n\n");

                printf("+------+");
                print_chars('-', len + 2);
                printf("+-------+-----------+---------------+-----------+--------------+\n");
                
                printf("| %-4s | %-*s | %-5s | %-9s | %-14s | %9s | %12s |\n", "ID", len, "Nome", "Setor", "Status", "Nível", "Operacoes", "Equipamentos");

                printf("+------+");
                print_chars('-', len + 2);
                printf("+-------+-----------+---------------+-----------+--------------+\n");

                encontrou = 1;
            }

            printf("| %-d | %-*s | %-5s | ",
                   cad_op[i].id_operador, len, cad_op[i].nome_operador, cad_op[i].setor_operador);
            print_status_op(cad_op[i].status_operador);
            printf(" | ");
            print_nivel_op(cad_op[i].nivel_operacional);
            printf(" | %9d | %12d |\n", cad_op[i].operacoes_realizadas, cad_op[i].equips);
        }
    }

    if (!encontrou) {
        printf("Nenhum operador registrado ativo.\n\n");
    } else {
        printf("+------+");
        print_chars('-', len + 2);
        printf("+-------+-----------+---------------+-----------+--------------+\n");
    }
}

void listar_operadores_por_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]) {
    int encontrou = 0, len = maior_nome(cad_op);

    system("cls");
    for(int i = 0; i < total_operadores; i++) {
        if (cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            if (encontrou == 0) {
                printf("\n");
                print_chars('-', (len + 1) / 2 - 1);
                printf("OPERADORES DO SETOR %s", setorBusca);
                print_chars('-', (len + 1) / 2 - 1);
                printf("\n\n");

                printf("+------+");
                print_chars('-', len + 2);
                printf("+-----------+\n");

                printf("| %-4s | %-*s | %-9s |\n", "ID", len, "Nome", "Status");

                printf("+------+");
                print_chars('-', len + 2);
                printf("+-----------+\n");

                encontrou = 1;
            }

            printf("| %d | %-*s | ", cad_op[i].id_operador, len, cad_op[i].nome_operador);
            print_status_op(cad_op[i].status_operador);
            printf(" |\n");
        }
    }

    if (!encontrou) {
        printf("Nenhum operador encontrado neste setor.\n");
    } else {
        printf("+------+");
        print_chars('-', len + 2);
        printf("+-----------+\n");
    }
}

void listar_equipamentos_por_setor(cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]) {
    int encontrou = 0;

    system("cls");
    for(int i = 0; i < total_equipamentos; i++) {
        if(cad_equip[i].registrado == 1 && strcmp(cad_equip[i].setor_associado, setorBusca) == 0) {
            if (encontrou == 0) {
                printf("\n Equipamentos do Setor %s \n", setorBusca);
                printf("%-3s\t%-17s\t%s\n", "ID", "Tipo", "Estado Operacional");
                encontrou = 1;
            }
            printf("%s\t", cad_equip[i].id_equipamento);
            print_tipo_equip(cad_equip[i].tipo_equipamento);
            printf("\t");
            print_estado_equip(cad_equip[i].estado_equipamento);
            printf("\n");
        }
    }
    if(!encontrou) printf("Nenhum equipamento encontrado neste setor.\n");
}

void relatorio_geral_setor(cadastro_operador cad_op[], int total_ops, cadastro_equipamento cad_eq[], int total_eq, char setorBusca[]) {

    system("cls");

    printf("\n Relatorio Integrado do Setor %s \n", setorBusca);

    printf("\n Operadores no Setor\n");
    printf("%-4s\t%s\n", "ID", "Nome");
    for(int i = 0; i < total_ops; i++) {
        if (cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            printf("%d\t%s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
        }
    }

    printf("\n Equipamentos no Setor\n");
    printf("%-3s\t%s\n", "ID", "Tipo");
    for(int i = 0; i < total_eq; i++) {
        if(cad_eq[i].registrado == 1 && strcmp(cad_eq[i].setor_associado, setorBusca) == 0) {
            printf("%s\t", cad_eq[i].id_equipamento);
            print_tipo_equip(cad_eq[i].tipo_equipamento);
            printf("\n");
        }
    }
}

void operador_mais_ativo_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]) {
    int maiorQtd = -1;
    int indiceMaior = -1;

    for(int i = 0; i < total_operadores; i++) {
        if(cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            if(cad_op[i].operacoes_realizadas > maiorQtd) {
                maiorQtd = cad_op[i].operacoes_realizadas;
                indiceMaior = i;
            }
        }
    }

    if(indiceMaior != -1) {
        printf("\nMais ativo do setor %s: %s (ID: %d) com %d operacoes realizadas.\n",
               setorBusca, cad_op[indiceMaior].nome_operador, cad_op[indiceMaior].id_operador, maiorQtd);
    } else {
        printf("\nNenhum operador ativo encontrado no setor %s.\n", setorBusca);
    }
}
