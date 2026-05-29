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
void receber_opcao(int *opt, int min, int max);
int excedeu(char str[]);
int id_invalido(char str[], int len, int alpha);
void verificar_busca_id(char str_verificado[], char formato[], char busca[], int len, int alpha);
void print_tipo_equip(int tipo);
void print_status(int status);
void print_estado_equip(int estado);
void print_prioridade_equip(int prioridade);
int verificar_disponibilidade(cadastro_operador cad_op[], cadastro_equipamento equip);

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores);
void listar_operadores_por_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]);
void listar_equipamentos_por_setor(cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]);
void relatorio_geral_setor(cadastro_operador cad_op[], int total_ops, cadastro_equipamento cad_eq[], int total_eq, char setorBusca[]);
void operador_mais_ativo_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]);

int main(){
    setlocale(LC_ALL, "portuguese");

    cadastro_operador cad_op[LEN_OP];
    cadastro_equipamento cad_equip[LEN_EQ];
    int opcao_selecionada;
    int erro, flag, final = 0;
    int id_op;
    int cont_op = 0, cont_equip = 0;
    char busca[6];
    char busca_consultar[72];
    int idx;
    char s_busca[6];

    //comentar este for quando for testar
    for (int i = 0; i < LEN_OP; i++) {
        cad_op[i].id_operador = 1000 + i;
        cad_op[i].registrado = 0;
    }

    strcpy(cad_equip[0].id_equipamento, "A00");
    for (int i = 1; i < LEN_EQ; i++) {
        cad_equip[i].registrado = 0;

        for (int j = 2; j >= 0; j--) {
            if (j > 0) {
                if (cad_equip[i].id_equipamento[j] < '9') {
                    cad_equip[i].id_equipamento[j]++;
                    break;
                } else {
                    cad_equip[i].id_equipamento[j] = '0';
                }
            } else {
                if (cad_equip[i].id_equipamento[j] < 'Z') {
                    cad_equip[i].id_equipamento[j]++;
                } else {
                    cad_equip[i].id_equipamento[j] = 'A';
                }
            }
        }
    }

    system("cls");
    while (final == 0) {

        printf(
            "Selecione uma op��o: \n"
            "1. Cadastrar operador\n"
            "2. Cadastrar equipamento\n"
            "3. Atualizar cadastro\n"
            "4. Consultar registro\n"
            "5. Gerar relat�rio operacional\n"
            "6. Finalizar programa\n\n"
            );

        receber_opcao(&opcao_selecionada, 1, 6);

        switch (opcao_selecionada) {
            case 1:
                if (cont_op >= LEN_OP) {
                    printf("Limite de operadores atingido!\n\n");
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
                        printf("Formato de nome inv�lido!\n\n");
                    }

                } while (erro == 1 || strlen(cad_op[idx].nome_operador) < 3);

                verificar_busca_id("setor do operador", "AA99", cad_op[idx].setor_operador, 4, 2);
                maiusculo(cad_op[idx].setor_operador);

                printf("N�vel operacional do operador:\n\n"
                        "1. B�sico\n"
                        "2. Intermedi�rio\n"
                        "3. Supervisor t�cnico\n\n");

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
                    printf("\nDigite a quantidade de opera��es j� realizadas pelo operador: ");
                    flag = scanf("%d", &cad_op[idx].operacoes_realizadas);
                    limparBuffer();

                    if (flag == 0) {
                        printf("O valor deve ser num�rico.\n");
                    } else if (cad_op[idx].operacoes_realizadas < 0) {
                        printf("O valor n�o pode ser negativo.\n");
                    }
                } while (flag == 0 || cad_op[idx].operacoes_realizadas < 0);

                cad_op[idx].registrado = 1;
                cont_op++;
                break;

            case 2:
                if (cont_equip >= LEN_EQ) {
                    printf("Limite de equipamentos atingido!\n\n");
                    break;
                }

                for (int i = 0; i < LEN_EQ; i++) {
                    if (cad_equip[i].registrado == 0) {
                        idx = i;
                        break;
                    }
                }

                system("cls");
                printf("-------------------------------------------CADASTRO DE EQUIPAMENTO-------------------------------------------\n\n");
                printf("Operadores dispon�veis:\n\n");
                erro = 1;
                for (int i = 0; i < LEN_OP; i++) {
                    if (cad_op[i].registrado == 1 &&
                        cad_op[i].status_operador == 1) {
                        erro = 0;
                        printf("%d - %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
                    }
                }

                if (erro == 1) {
                    printf("Nenhum operador dispon�vel.\n\n");
                    break;
                }

                do {
                    printf("\nDigite o ID do operador respons�vel: ");
                    flag = scanf("%d", &id_op);
                    limparBuffer();

                    if (flag == 0) {
                        printf("O ID � composto por 4 d�gitos.\n\n");
                    } else if (id_op < 1000 || id_op > 1049) {
                        printf("ID fora dos limites.\n\n");
                    } else {
                        erro = 1;
                        for (int i = 0; i < LEN_OP; i++) {
                            if (cad_op[i].registrado == 1 &&
                                cad_op[i].id_operador == id_op &&
                                cad_op[i].status_operador == 1) {
                                erro = 0;
                                cad_equip[idx].idx_op = i;
                            }
                        }
                    }
                } while (flag == 0 || erro != 0 || id_op < 1000 || id_op > 1049);

                cad_op[cad_equip[idx].idx_op].equips++;
                strcpy(cad_equip[idx].setor_associado, cad_op[cad_equip[idx].idx_op].setor_operador);

                if (cad_op[cad_equip[idx].idx_op].equips == cad_op[cad_equip[idx].idx_op].nivel_operacional) {
                    cad_op[cad_equip[idx].idx_op].status_operador = 2;
                }

                printf("\nSelecione o tipo de equipamento: \n\n"
                        "1. Drone\n"
                        "2. Camera\n"
                        "3. Cancela de acesso\n"
                        "4. Catraca digital\n\n");

                receber_opcao(&opcao_selecionada, 1, 4);
                cad_equip[idx].tipo_equipamento = opcao_selecionada;

                printf("Selecione o estado operacional do equipamento:\n\n"
                        "1. Ativo\n"
                        "2. Inativo\n"
                        "3. Manuten��o\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);
                cad_equip[idx].estado_equipamento = opcao_selecionada;

                printf("\nSelecione o n�vel de prioridade do equipamento:\n\n"
                        "1. Baixa\n"
                        "2. M�dia\n"
                        "3. Alta\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);
                cad_equip[idx].nivel_prioridade_equipamento = opcao_selecionada;

                printf("\nEquipamento cadastrado com sucesso!\n\n");
                cad_equip[idx].registrado = 1;
                cont_equip++;
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                system("cls");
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
                            break;
                        }

                        verificar_busca_id("ID do equipamento", "A99", busca, 3, 1);
                        maiusculo(busca);

                        erro = 1;
                        for (int i = 0; i < LEN_EQ; i++) {
                            if (cad_equip[i].registrado == 1 && strcmp(cad_equip[i].id_equipamento, busca) == 0) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("Equipamento n�o encontrado.\n");
                            break;
                        }

                        printf("Atualizar equipamento:\n\n"
                               "1. Estado operacional\n"
                               "2. Operador respons�vel\n"
                               "3. Setor associado\n"
                               "4. N�vel de prioridade\n"
                               "5. Desativar\n\n");

                        receber_opcao(&opcao_selecionada, 1, 5);
                        printf("\nEquipamento %s - ", cad_equip[idx].id_equipamento);

                        switch (opcao_selecionada) {
                            case 1:
                                print_tipo_equip(cad_equip[idx].tipo_equipamento);
                                printf("Estado atual: ");
                                print_estado_equip(cad_equip[idx].estado_equipamento);

                                printf("Atualizar estado:\n"
                                        "1. Ativo\n"
                                        "2. Inativo\n"
                                        "3. Manuten��o\n\n");

                                receber_opcao(&opcao_selecionada, 1, 3);

                                cad_equip[idx].estado_equipamento = opcao_selecionada;
                                printf("\nEstado atualizado com sucesso!\n\n");

                                if(cad_equip[idx].idx_op != LEN_OP){
                                    cad_op[cad_equip[idx].idx_op].equips -= 1;
                                    cad_op[cad_equip[idx].idx_op].status_operador = 1;
                                    cad_equip[idx].idx_op = LEN_OP;
                                }
                                break;
                            case 2:
                                print_tipo_equip(cad_equip[idx].tipo_equipamento);
                                printf("Setor: %s\n", cad_equip[idx].setor_associado);
                                printf("Operador atual: %d - %s",
                                        cad_op[cad_equip[idx].idx_op].id_operador,
                                        cad_op[cad_equip[idx].idx_op].nome_operador);

                                printf("Operadores dispon�veis:\n\n");
                                erro = 1;
                                for (int i = 0; i < LEN_OP; i++) {
                                    if (cad_op[i].registrado == 1 &&
                                        i != cad_equip[idx].idx_op &&
                                        cad_op[i].status_operador == 1) {
                                        erro = 0;
                                        printf("%d - %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
                                    }
                                }

                                if (erro == 1) {
                                    printf("N�o h� operadores dispon�veis para o equipamento.\n");
                                    break;
                                }

                                do {
                                    printf("Digite o ID do operador: ");
                                    flag = scanf("%d", &id_op);
                                    limparBuffer();

                                    if (flag == 0) {
                                        printf("O ID deve ser num�rico!\n\n");
                                    } else if (id_op < 1000 || id_op > 1049) {
                                        printf("ID fora dos limites!\n\n");
                                    } else if (id_op == cad_op[cad_equip[idx].idx_op].id_operador) {
                                        printf("O operador j� est� vinculado a este equipamento!\n\n");
                                    } else {
                                        erro = verificar_disponibilidade(cad_op, cad_equip[idx]);
                                    }
                                } while (flag == 0 || erro != 0 || id_op < 1000 || id_op > 1049 ||
                                        id_op == cad_op[cad_equip[idx].idx_op].id_operador);
                                break;
                            case 3:
                                print_tipo_equip(cad_equip[idx].tipo_equipamento);
                                printf("Setor atual: %s\n\n", cad_equip[idx].setor_associado);
                                verificar_busca_id("setor", "AA99", busca, 4, 2);

                                erro = 1;
                                for (int i = 0; i < LEN_OP; i++) {
                                    if (cad_op[i].registrado == 1 &&
                                        strcmp(cad_op[i].setor_operador, busca) == 0 &&
                                        cad_op[i].status_operador == 1) {
                                        if (erro == 1) {
                                            printf("Operadores dispon�veis nesse setor:\n\n");
                                            erro = 0;
                                        }
                                        printf("%d - %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
                                    }
                                }

                                if (erro == 1) {
                                    printf("Nenhum operador dispon�vel nesse setor.\n\n");
                                    break;
                                }

                                strcpy(cad_equip[idx].setor_associado, busca);

                                do {
                                    printf("\nDigite o ID do novo operador: ");
                                    flag = scanf("%d", &id_op);
                                    limparBuffer();

                                    if (flag == 0) {
                                        printf("O ID � composto por 4 d�gitos.\n\n");
                                    } else if (id_op < 1000 || id_op > 1049) {
                                        printf("ID fora dos limites.\n\n");
                                    } else {
                                        erro = verificar_disponibilidade(cad_op, cad_equip[idx]);
                                    }

                                } while (flag == 0 || erro != 0 || id_op < 1000 || id_op > 1049);

                                printf("Setor atualizado com sucesso!\n\n");
                                break;
                            case 4:
                                print_tipo_equip(cad_equip[idx].tipo_equipamento);
                                printf("Prioridade atual: ");
                                print_prioridade_equip(cad_equip[idx].nivel_prioridade_equipamento);

                                printf("Atualizar prioridade:\n"
                                        "1. Baixa\n"
                                        "2. M�dia\n"
                                        "3. Alta\n\n");

                                receber_opcao(&opcao_selecionada, 1, 3);
                                cad_equip[idx].nivel_prioridade_equipamento = opcao_selecionada;
                                printf("\nPrioridade atualizada com sucesso!\n\n");
                                break;
                            case 5:
                                cad_equip[idx].registrado = 0;
                                cont_equip--;
                                printf("Equipamento desativado do registro.\n\n");
                                break;
                        }
                        break;
                    case 2:
                        system("cls");
                        if (cont_op == 0) {
                            printf("Nenhum operador registrado!");
                            break;
                        }

                        do {
                            printf("Digite o ID do operador: ");
                            flag = scanf("%d", &id_op);
                            limparBuffer();

                            if (flag == 0) {
                                printf("O ID deve ser num�rico!\n");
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
                            printf("\nOperador n�o encontrado.\n\n");
                            break;
                        }

                        printf("Atualizar operador:\n\n"
                               "1. Setor associado\n"
                               "2. Status\n"
                               "3. Quantidade de opera��es realizadas\n"
                               "4. Desativar\n\n");

                        receber_opcao(&opcao_selecionada, 1, 4);
                        printf("\nOperador %d - %s\n", cad_op[idx].id_operador, cad_op[idx].nome_operador);

                        switch (opcao_selecionada) {
                            case 1:
                                printf("Setor atual: %s\n\n", cad_op[idx].setor_operador);
                                verificar_busca_id("setor", "AA99", busca, 4, 2);
                                strcpy(cad_op[idx].setor_operador, busca);
                                printf("Setor atualizado com sucesso!\n\n");
                                break;
                            case 2:
                                printf("Status atual: ");
                                print_status(cad_op[idx].status_operador);

                                printf("Atualizar status:\n"
                                        "1. Ativo\n"
                                        "2. Ocupado\n"
                                        "3. Inativo\n"
                                        "4. Bloqueado\n\n");

                                receber_opcao(&opcao_selecionada, 1, 4);
                                cad_op[idx].status_operador = opcao_selecionada;
                                printf("\nStatus updated com sucesso!\n\n");
                                break;
                            case 3:
                                printf("Opera��es realizadas: %d\n\n", cad_op[idx].operacoes_realizadas);
                                do {
                                    printf("Digite a quantidade de opera��es realizadas pelo operador: ");
                                    flag = scanf("%d", &cad_op[idx].operacoes_realizadas);
                                    limparBuffer();

                                    if (flag == 0 || cad_op[idx].operacoes_realizadas < 0) {
                                        printf("Quantidade fora dos limites.\n\n");
                                    }
                                } while (flag == 0);
                                printf("\nStatus atualizado com sucesso!\n\n");
                                break;
                            case 4:
                                erro = 0;
                                for (int i = 0; i < LEN_EQ; i++) {
                                    if (cad_equip[i].registrado == 1 && cad_equip[i].idx_op == idx) {
                                        if (erro == 0) {
                                            erro = 1;
                                            printf("O operador ainda est� respons�vel por equipamentos:\n");
                                        }
                                        printf("%s - ", cad_equip[i].id_equipamento);
                                        print_tipo_equip(cad_equip[i].tipo_equipamento);
                                    }
                                }

                                if (erro == 0) {
                                    cad_op[idx].registrado = 0;
                                    cont_op--;
                                    printf("Operador desativado do registro.\n\n");
                                }
                                break;
                        }
                        break;
                }
                break;

            case 4:
                printf("Selecione a op��o que deseja consultar:\n\n"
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
                                        printf("ID inv�lido (deve ser entre 1000 e 1049). Tente novamente!\n");
                                        continue;
                                    }
                                }

                                for (int i = 0; i < LEN_OP; i++) {
                                    if (eh_id) {
                                        if (digitou_id == cad_op[i].id_operador && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("O operador %s est� ", cad_op[i].nome_operador);
                                            print_status(cad_op[i].status_operador);
                                            break;
                                        }
                                    } else {
                                        if (strcmp(busca_consultar, cad_op[i].nome_operador) == 0 && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("O operador %s est� ", cad_op[i].nome_operador);
                                            print_status(cad_op[i].status_operador);
                                            break;
                                        }
                                    }
                                }

                                if (!achou_user) {
                                    printf("Nenhum usu�rio encontrado com esse %s. Tente novamente!\n", eh_id ? "ID" : "nome");
                                } else {
                                    printf("Usu�rio encontrado com sucesso!\n");
                                }

                            } while (achou_user == 0);
                        }
                        break;
                    case 2:
                        verificar_busca_id("ID do equipamento", "A99", busca_consultar, 3, 1);
                        maiusculo(busca_consultar);
                        erro = 1;
                        for (int i = 0; i < LEN_EQ; i++){
                            if (cad_equip[i].registrado == 1 && !strcmp(busca_consultar, cad_equip[i].id_equipamento)){
                                printf("Atualmente este equipamento est� ");
                                print_estado_equip(cad_equip[i].estado_equipamento);
                                erro = 0;
                            }
                        }
                        if (erro) printf("Equipamento n�o cadastrado.\n");
                        break;
                    case 3:
                        verificar_busca_id("Setor para busca", "AA99", busca_consultar, 4, 2);
                        maiusculo(busca_consultar);
                        erro = 1;
                        for (int k = 0; k < LEN_OP; k++){
                            if (cad_op[k].registrado == 1 && !strcmp(busca_consultar, cad_op[k].setor_operador) && cad_op[k].status_operador == 1){
                                printf("O operador %s est� dispon�vel para operar neste setor!\n", cad_op[k].nome_operador);
                                erro = 0;
                            }
                        }
                        if (erro) printf("Nenhum operador dispon�vel para este setor.\n");
                        break;
                }
                break;

            case 5:
                system("cls");
                printf("Menu de Relat�rios Operacionais \n\n"
                       "1. Listar todos os operadores e suas informa��es\n"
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
                        verificar_busca_id("setor para busca", "AA99", s_busca, 4, 2);
                        maiusculo(s_busca);
                        listar_operadores_por_setor(cad_op, LEN_OP, s_busca);
                        break;
                    case 3:
                        verificar_busca_id("setor para busca", "AA99", s_busca, 4, 2);
                        maiusculo(s_busca);
                        listar_equipamentos_por_setor(cad_equip, LEN_EQ, s_busca);
                        break;
                    case 4:
                        verificar_busca_id("setor para busca", "AA99", s_busca, 4, 2);
                        maiusculo(s_busca);
                        relatorio_geral_setor(cad_op, LEN_OP, cad_equip, LEN_EQ, s_busca);
                        break;
                    case 5:
                        verificar_busca_id("setor para busca", "AA99", s_busca, 4, 2);
                        maiusculo(s_busca);
                        operador_mais_ativo_setor(cad_op, LEN_OP, s_busca);
                        break;
                }
                printf("\nPressione Enter para voltar ao menu...");
                getchar();
                system("cls");
                break;

            case 6:
                system("cls");
                printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\tCentral de Operações Autônomas (Setor VX27) - FINALIZANDO...\n\n\n\n\n\n\n\n\n\n\n\n\n");
                final = 1;
                break;
        }
    }

    return 0;
}

void receber_opcao(int *opt, int min, int max) {
    int flag;
    do {
        printf("Op��o: ");
        flag = scanf("%d", opt);
        limparBuffer();

        if (flag == 0 || *opt > max || *opt < min) {
            printf("Op��o fora dos limites. Tente novamente.\n");
        }
    } while (flag == 0 || *opt > max || *opt < min);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int excedeu(char str[]) {
    int out = 0;
    if (str[strlen(str) - 1] != '\n') {
        limparBuffer();
        out = 1;
    }
    str[strcspn(str, "\n")] = '\0';
    return out;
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
                    printf("\nO %s deve conter %d d�gitos!\n\n", str_verificado, len);
                } else {
                    printf("\nO %s deve conter %d letra e %d d�gitos em sequ�ncia (EX: %s)!\n\n",
                            str_verificado, alpha, len - alpha, formato);
                }
            }
        }
    } while (erro == 1);
}

void minusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) str[i] = tolower(str[i]);
}

void maiusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) str[i] = toupper(str[i]);
}

int verificar_disponibilidade(cadastro_operador cad_op[], cadastro_equipamento equip) {
    int out;
    for (int i = 0; i < LEN_OP; i++) {
        if (cad_op[i].registrado == 1 && i != equip.idx_op) {
            if (strcmp(cad_op[i].setor_operador, equip.setor_associado) == 0) {
                if (cad_op[i].status_operador == 1) {
                    cad_op[i].equips++;
                    if (cad_op[i].equips == cad_op[i].nivel_operacional) {
                        cad_op[i].status_operador = 2;
                    }
                    return 0;
                }
                printf("O operador n�o est� dispon�vel.\n\n");
                return 1;
            }
            printf("O operador pertence a outro setor.\n\n");
            return 2;
        }
    }
    printf("O ID do operador n�o est� registrado.\n\n");
    return 3;
}

void listar_operadores_disponiveis(cadastro_operador cad_op[], cadastro_equipamento cad_equip) {
    int erro, id_op, flag;
    erro = 1;
    for (int i = 0; i < LEN_OP; i++) {
        if (cad_op[i].registrado == 1 &&
            cad_op[i].status_operador == 1) {
            if (erro == 1) {
                erro = 0;
                printf("Operadores dispon�veis:\n\n");
            }

            printf("%d - %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
        }
    }

    if (erro == 1) {
        printf("Nenhum operador dispon�vel.\n\n");
        return;
    }

    do {
        printf("\nDigite o ID do operador respons�vel: ");
        flag = scanf("%d", &id_op);
        limparBuffer();

        if (flag == 0) {
            printf("O ID � composto por 4 d�gitos.\n\n");
        } else if (id_op < 1000 || id_op > 1049) {
            printf("ID fora dos limites.\n\n");
        } else {
            erro = verificar_disponibilidade(cad_op, cad_equip);
        }

    } while (flag == 0 || erro != 0 || id_op < 1000 || id_op > 1049);
}

void print_tipo_equip(int tipo) {
    switch (tipo) {
        case 1: printf("Drone\n"); break;
        case 2: printf("Camera\n"); break;
        case 3: printf("Cancela de acesso\n"); break;
        case 4: printf("Catraca digital\n"); break;
    }
}

void print_status(int status) {
    switch (status) {
        case 1: printf("Ativo\n"); break;
        case 2: printf("Ocupado\n"); break;
        case 3: printf("Inativo\n"); break;
        case 4: printf("Bloqueado\n"); break;
    }
}

void print_estado_equip(int estado) {
    switch (estado) {
        case 1: printf("Ativo\n"); break;
        case 2: printf("Inativo\n"); break;
        case 3: printf("Manuten��o\n"); break;
    }
}

void print_prioridade_equip(int prioridade) {
    switch (prioridade) {
        case 1: printf("Baixa\n"); break;
        case 2: printf("M�dia\n"); break;
        case 3: printf("Alta\n"); break;
    }
}

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores) {
    printf("\n Relat�rio - Todos os Operadores \n");
    int encontrou = 0;
    for(int i = 0; i < total_operadores; i++) {
        if (cad_op[i].registrado == 1) {
            printf("ID: %d \t Nome: %s \t Setor: %s \t Status: ",
                   cad_op[i].id_operador, cad_op[i].nome_operador, cad_op[i].setor_operador);
            print_status(cad_op[i].status_operador);
            encontrou = 1;
        }
    }
    if(!encontrou) printf("Nenhum operador registrado ativo.\n");
}

void listar_operadores_por_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]) {
    printf("\n Operadores do Setor %s \n", setorBusca);
    int encontrou = 0;
    for(int i = 0; i < total_operadores; i++) {
        if(cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            printf("ID: %d \t Nome: %s \t Status: ", cad_op[i].id_operador, cad_op[i].nome_operador);
            print_status(cad_op[i].status_operador);
            encontrou = 1;
        }
    }
    if(!encontrou) printf("Nenhum operador encontrado neste setor.\n");
}

void listar_equipamentos_por_setor(cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]) {
    printf("\n Equipamentos do Setor %s \n", setorBusca);
    int encontrou = 0;
    for(int i = 0; i < total_equipamentos; i++) {
        if(cad_equip[i].registrado == 1 && strcmp(cad_equip[i].setor_associado, setorBusca) == 0) {
            printf("ID: %s \t Tipo: ", cad_equip[i].id_equipamento);
            print_tipo_equip(cad_equip[i].tipo_equipamento);
            printf("Estado Operacional: ");
            print_estado_equip(cad_equip[i].estado_equipamento);
            encontrou = 1;
        }
    }
    if(!encontrou) printf("Nenhum equipamento encontrado neste setor.\n");
}

void relatorio_geral_setor(cadastro_operador cad_op[], int total_ops, cadastro_equipamento cad_eq[], int total_eq, char setorBusca[]) {
    printf("\n Relat�rio Integrado do Setor %s \n", setorBusca);

    printf("\nOperadores no Setor\n");
    for(int i = 0; i < total_ops; i++) {
        if(cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            printf("ID: %d \t Nome: %s\n", cad_op[i].id_operador, cad_op[i].nome_operador);
        }
    }

    printf("\n Equipamentos no Setor\n");
    for(int i = 0; i < total_eq; i++) {
        if(cad_eq[i].registrado == 1 && strcmp(cad_eq[i].setor_associado, setorBusca) == 0) {
            printf("ID: %s \t Tipo: ", cad_eq[i].id_equipamento);
            print_tipo_equip(cad_eq[i].tipo_equipamento);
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
        printf("\nMais ativo do setor %s: %s (ID: %d) com %d opera��es realizadas.\n",
               setorBusca, cad_op[indiceMaior].nome_operador, cad_op[indiceMaior].id_operador, maiorQtd);
    } else {
        printf("\nNenhum operador ativo encontrado no setor %s.\n", setorBusca);
    }
}
