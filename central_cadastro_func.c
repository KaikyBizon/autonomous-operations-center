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

void maiusculo(char str[]);
void limparBuffer();
void esperar();
void receber_opcao(int *opt, int min, int max);
int excedeu(char str[]);
int id_invalido(char str[], int len, int alpha);
void verificar_busca_id(char str_verificado[], char formato[], char busca[], int len, int alpha);
int verificar_disponibilidade(cadastro_operador cad_op[], int id, cadastro_equipamento *equip, int v_mesmo, int v_setor);
int mudar_operador(cadastro_operador cad_op[], cadastro_equipamento *equip, int v_mesmo, int v_setor);
void atualizar_op_equips(cadastro_operador *op, int val);
void listar_eq_do_op(cadastro_operador cad_op[], cadastro_equipamento cad_equip[], int idx);
int maior_nome(cadastro_operador cad_op[]);
void print_chars(char c, int n);
void print_tipo_equip(int tipo, int tab);
void print_estado_equip(int estado, int tab);
void print_prioridade_equip(int prioridade, int tab);
void print_status_op(int status, int tab);
void print_nivel_op(int nivel, int tab);

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores);
void listar_operadores_por_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]);
void listar_equipamentos_por_setor(cadastro_operador cad_op[], cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]);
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
    char buffer_id[6];
    char busca_consultar[72];
    int idx;
    char alternativa;

    int achou_user;
    int eh_id;
    int digitou_id;

    for (int i = 0; i < LEN_OP; i++) {
        cad_op[i].id_operador = 1000 + i;
        cad_op[i].registrado = 0;
    }

    strcpy(cad_equip[0].id_equipamento, "A00");
    cad_equip[0].registrado = 0;

    for (int i = 1; i < LEN_EQ; i++) {
        cad_equip[i].registrado = 0;
        strcpy(cad_equip[i].id_equipamento, cad_equip[i - 1].id_equipamento);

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

    while (final == 0) {
        system("cls");

        printf(
            "Selecione uma opção: \n\n"
            "1. Cadastrar operador\n"
            "2. Cadastrar equipamento\n"
            "3. Atualizar cadastro\n"
            "4. Consultar registro\n"
            "5. Gerar relatório operacional\n"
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
                        printf("Formato de nome invÃ¡lido!\n\n");
                    }

                } while (erro == 1 || strlen(cad_op[idx].nome_operador) < 3);

                verificar_busca_id("setor do operador", "AA99", cad_op[idx].setor_operador, 4, 2);
                maiusculo(cad_op[idx].setor_operador);

                printf("Nível operacional do operador:\n\n"
                        "1. Básico\n"
                        "2. Intermediário\n"
                        "3. Supervisor técnico\n\n");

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
                    printf("\nDigite a quantidade de operações já realizadas pelo operador: ");
                    flag = scanf("%d", &cad_op[idx].operacoes_realizadas);
                    limparBuffer();

                    if (flag == 0) {
                        printf("O valor deve ser numérico.\n");
                    } else if (cad_op[idx].operacoes_realizadas < 0) {
                        printf("O valor não pode ser negativo.\n");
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

                cad_equip[idx].idx_op = LEN_OP;

                if (opcao_selecionada == 1) {
                    erro = mudar_operador(cad_op, &cad_equip[idx], 0, 1);

                    if (erro != 0) {
                        break;
                    }
                }

                printf("\nSelecione o tipo de equipamento: \n\n"
                        "1. Drone\n"
                        "2. Câmera\n"
                        "3. Cancela de acesso\n"
                        "4. Catraca digital\n\n");

                receber_opcao(&opcao_selecionada, 1, 4);
                cad_equip[idx].tipo_equipamento = opcao_selecionada;

                printf("\nSelecione o nível de prioridade do equipamento:\n\n"
                        "1. Baixa\n"
                        "2. Média\n"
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
                            print_tipo_equip(cad_equip[idx].tipo_equipamento, 0);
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
                            print_tipo_equip(cad_equip[idx].tipo_equipamento, 0);

                            switch (opcao_selecionada) {
                                case 1:
                                    printf("\nEstado atual: ");
                                    print_estado_equip(cad_equip[idx].estado_equipamento, 0);
                                    printf("\n\n");

                                    printf("Atualizar estado:\n"
                                            "1. Ativo\n"
                                            "2. Inativo\n"
                                            "3. Manutenção\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 3);

                                    if (cad_equip[idx].estado_equipamento == opcao_selecionada) {
                                        printf("O equipamento já está no estado ");
                                        print_estado_equip(opcao_selecionada, 0);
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
                                        print_estado_equip(cad_equip[idx].estado_equipamento, 0);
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
                                        esperar();
                                        break;
                                    }

                                    erro = 0;
                                    if (cad_equip[idx].estado_equipamento == 1) {
                                        erro = mudar_operador(cad_op, &cad_equip[idx], 1, 1);
                                    }

                                    if (erro == 0) {
                                        printf("\nSetor atualizado com sucesso!\n\n");
                                        esperar();
                                    } else {
                                        strcpy(cad_equip[idx].setor_associado, buffer_id);
                                    }

                                    break;
                                case 4:
                                    printf("\nPrioridade atual: ");
                                    print_prioridade_equip(cad_equip[idx].nivel_prioridade_equipamento, 0);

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
                            printf("Nenhum operador registrado!\n");
                            esperar();
                            break;
                        }

                        do {
                            printf("Digite o ID do operador: ");
                            flag = scanf("%d", &id_op);
                            limparBuffer();

                            if (flag == 0) {
                                printf("O ID deve ser numérico!\n");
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
                            printf("Operador %d - %s\n\n", cad_op[idx].id_operador, cad_op[idx].nome_operador);

                            printf("Atualizar operador:\n\n"
                                    "1. Setor associado\n"
                                    "2. Status\n"
                                    "3. Quantidade de operações realizadas\n"
                                    "4. Nível operacional\n"
                                    "5. Desativar\n"
                                    "6. Voltar ao menu principal\n\n");

                            receber_opcao(&opcao_selecionada, 1, 6);

                            system("cls");
                            printf("Operador %d - %s\n", cad_op[idx].id_operador, cad_op[idx].nome_operador);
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
                                    print_status_op(cad_op[idx].status_operador, 0);

                                    printf("\nAtualizar status:\n"
                                            "1. Ativo\n"
                                            "2. Ocupado\n"
                                            "3. Inativo\n"
                                            "4. Bloqueado\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 4);

                                    if (opcao_selecionada == cad_op[idx].status_operador) {
                                        printf("O operador já está ");
                                        print_status_op(cad_op[idx].status_operador, 0);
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
                                    } while (flag == 0 || cad_op[idx].operacoes_realizadas < 0);

                                    printf("\nOperações atualizadas com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 4:
                                    printf("Nível atual: ");
                                    print_nivel_op(cad_op[idx].nivel_operacional, 0);
                                    printf("\n\n");

                                    printf("Atualizar nível operacional:\n\n"
                                           "1. Básico\n"
                                           "2. Intermediário\n"
                                           "3. Supervisor técnico\n\n");

                                    receber_opcao(&opcao_selecionada, 1, 3);

                                    if (opcao_selecionada == cad_op[idx].nivel_operacional) {
                                        printf("O operador já está no nível ");
                                        print_nivel_op(cad_op[idx].nivel_operacional, 0);
                                        printf(".\n\n");
                                        esperar();
                                        break;
                                    }

                                    if (opcao_selecionada < cad_op[idx].nivel_operacional &&
                                        cad_op[idx].nivel_operacional == cad_op[idx].nivel_operacional) {
                                        printf("O operador está no limite de equipamentos. Libere-o para continuar.\n\n");
                                        esperar();
                                        break;
                                    }

                                    if (cad_op[idx].status_operador == 2) {
                                        cad_op[idx].status_operador = 1;
                                    }

                                    cad_op[idx].nivel_operacional = opcao_selecionada;
                                    printf("Nível atualizado com sucesso!\n\n");
                                    esperar();
                                    break;
                                case 5:
                                    if (cad_op[idx].equips > 0) {
                                        printf("\nO operador ainda está responsável por %d equipamentos:\n\n",
                                                cad_op[idx].equips);

                                        listar_eq_do_op(cad_op, cad_equip, idx);

                                        printf("\nTransfira-os para continuar.\n\n");
                                        esperar();
                                        break;
                                    }

                                    printf("\n\nEssa ação não pode ser desfeita. Deseja prosseguir? [y/N] ");
                                    alternativa = toupper(getchar());
                                    limparBuffer();

                                    if (alternativa == 'Y') {
                                        cad_op[idx].registrado = 0;
                                        cont_op--;
                                        final = 1;

                                        printf("Operador desativado do registro.\n\n");
                                        esperar();
                                    }
                                    break;
                                case 6:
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
                       "1. Consultar status de operador\n"
                       "2. Consultar estado operacional de equipamento\n"
                       "3. Pesquisar operadores disponÃ­veis para operar equipamento em determinado setor\n\n");

                receber_opcao(&opcao_selecionada, 1, 3);

                switch (opcao_selecionada) {
                    case 1:
                        {
                            achou_user = 0;

                            if (cont_op == 0) {
                                printf("Nenhum operador registrado!\n\n");
                                esperar();
                                break;
                            }

                            do {
                                printf("Digite o nome ou ID de um operador: ");
                                fgets(busca_consultar, 72, stdin);
                                busca_consultar[strcspn(busca_consultar, "\n")] = '\0';

                                if (strlen(busca_consultar) == 0) {
                                    printf("\nEntrada vazia. Tente novamente!\n");
                                    continue;
                                }

                                eh_id = 1;
                                for (int i = 0; busca_consultar[i] != '\0'; i++) {
                                    if (!isdigit(busca_consultar[i])) {
                                        eh_id = 0;
                                        break;
                                    }
                                }

                                digitou_id = 0;
                                if (eh_id) {
                                    digitou_id = atoi(busca_consultar);
                                    if (digitou_id < 1000 || digitou_id > 1049) {
                                        printf("ID inválido (deve ser entre 1000 e 1049). Tente novamente!\n");
                                        continue;
                                    }
                                }

                                for (int i = 0; i < LEN_OP; i++) {
                                    if (eh_id) {
                                        if (digitou_id == cad_op[i].id_operador && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("\nO operador %s está ", cad_op[i].nome_operador);
                                            print_status_op(cad_op[i].status_operador, 0);
                                            printf("\n");
                                            break;
                                        }
                                    } else {
                                        if (strcmp(busca_consultar, cad_op[i].nome_operador) == 0 && cad_op[i].registrado == 1) {
                                            achou_user = 1;
                                            printf("\nO operador %s está ", cad_op[i].nome_operador);
                                            print_status_op(cad_op[i].status_operador, 0);
                                            printf("\n");
                                            break;
                                        }
                                    }
                                }

                                if (!achou_user) {
                                    printf("\nNenhum usuário encontrado com esse %s.\n", eh_id ? "ID" : "nome");
                                    break;
                                } else {
                                    printf("\nUsuário encontrado com sucesso!\n\n");
                                }

                            } while (achou_user == 0);
                            esperar();
                        }
                        break;
                    case 2:
                        if (cont_equip == 0) {
                            printf("Nenhum equipamento registrado!\n\n");
                            esperar();
                            break;
                        }

                        verificar_busca_id("ID do equipamento", "A99", busca_consultar, 3, 1);
                        maiusculo(busca_consultar);

                        erro = 1;
                        for (int i = 0; i < LEN_EQ; i++){
                            if (cad_equip[i].registrado == 1 && !strcmp(busca_consultar, cad_equip[i].id_equipamento)){
                                printf("Atualmente este equipamento está ");
                                print_estado_equip(cad_equip[i].estado_equipamento, 0);
                                printf("\n");
                                erro = 0;
                            }
                        }

                        if (erro) {
                            printf("Equipamento não cadastrado.\n");
                        }

                        esperar();
                        break;
                    case 3:
                        verificar_busca_id("setor para busca", "AA99", busca_consultar, 4, 2);
                        maiusculo(busca_consultar);
                        erro = 1;
                        printf("\n");
                        for (int k = 0; k < LEN_OP; k++){
                            if (cad_op[k].registrado == 1 && !strcmp(busca_consultar, cad_op[k].setor_operador) && cad_op[k].status_operador == 1){
                                printf("O operador %s está disponível para operar neste setor!\n", cad_op[k].nome_operador);
                                erro = 0;
                            }
                        }

                        if (erro) {
                            printf("Nenhum operador disponível para este setor.\n");
                        }

                        esperar();
                        break;
                }
                break;

            case 5:
                system("cls");
                printf("Menu de Relatórios Operacionais:\n\n"
                       "1. Listar todos os operadores e suas informações\n"
                       "2. Listar ID, nome e status dos operadores de um setor\n"
                       "3. Listar todos os equipamentos de um setor\n"
                       "4. Listar operadores e equipamentos de um determinado setor\n"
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
                        listar_equipamentos_por_setor(cad_op, cad_equip, LEN_EQ, buffer_id);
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
        printf("Opção: ");
        flag = scanf("%d", opt);
        limparBuffer();

        if (flag == 0 || *opt > max || *opt < min) {
            printf("Opção fora dos limites. Tente novamente.\n");
        }
    } while (flag == 0 || *opt > max || *opt < min);
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void esperar() {
    printf("\nPressione ENTER para voltar ao menu...");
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
                    printf("\nO %s deve conter %d dígitos!\n\n", str_verificado, len);
                } else {
                    printf("\nO %s deve conter %d letra e %d dígitos em sequência (EX: %s)!\n\n",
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
        if (cad_op[i].registrado == 1 && cad_op[i].status_operador == 1) {

            if ((v_mesmo == 1 && i == (*equip).idx_op) ||
                (v_setor == 1 && strcmp(cad_op[i].setor_operador, (*equip).setor_associado) != 0)) {
                continue;
            }

            if (erro == 1) {
                erro = 0;
                printf("Operadores disponíveis:\n\n");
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
            printf("O ID é composto por 4 dígitos.\n\n");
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
            print_tipo_equip(cad_equip[i].tipo_equipamento, 1);
            printf("\n");
        }
    }
}

void print_tipo_equip(int tipo, int tab) {
    if (tab) {
        tab = 17;
    }

    switch (tipo) {
        case 1:
            printf("%-*s", tab, "Drone");
            break;
        case 2:
            printf("%-*s", tab + 1, "Câmera");
            break;
        case 3:
            printf("%-*s", tab, "Cancela de acesso");
            break;
        case 4:
            printf("%-*s", tab, "Catraca digital");
            break;
    }
}

void print_estado_equip(int estado, int tab) {
    if (tab) {
        tab = 18;
    }

    switch (estado) {
        case 1:
            printf("%-*s", tab, "Ativo");
            break;
        case 2:
            printf("%-*s", tab, "Inativo");
            break;
        case 3:
            printf("%-*s", tab + 2, "Manutenção");
            break;
    }
}

void print_prioridade_equip(int prioridade, int tab) {
    if (tab) {
        tab = 10;
    }

    switch (prioridade) {
        case 1:
            printf("%-*s", tab, "Baixa");
            break;
        case 2:
            printf("%-*s", tab + 1, "Média");
            break;
        case 3:
            printf("%-*s", tab, "Alta");
            break;
    }
}

void print_status_op(int status, int tab) {
    if (tab) {
        tab = 9;
    }

    switch (status) {
        case 1:
            printf("%-*s", tab, "Ativo");
            break;
        case 2:
            printf("%-*s", tab, "Ocupado");
            break;
        case 3:
            printf("%-*s", tab, "Inativo");
            break;
        case 4:
            printf("%-*s", tab, "Bloqueado");
            break;
    }
}

void print_nivel_op(int nivel, int tab) {
    if (tab) {
        tab = 13;
    }

    switch (nivel) {
        case 1:
            printf("%-*s", tab + 1, "Básico");
            break;
        case 2:
            printf("%-*s", tab + 1, "Intermediário");
            break;
        case 3:
            printf("%-*s", tab, "Supervisor");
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

int busca_setor_operador(cadastro_operador cad_op[], char setorBusca[]) {
    for (int i = 0; i < LEN_OP; i++) {
        if (cad_op[i].registrado &&
            strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
            return 1;
        }
    }
    return 0;
}

int busca_setor_equipamento(cadastro_equipamento cad_equip[], char setorBusca[]) {
    for (int i = 0; i < LEN_EQ; i++) {
        if (cad_equip[i].registrado &&
            strcmp(cad_equip[i].setor_associado, setorBusca) == 0) {
            return 1;
        }
    }
    return 0;
}

void listar_todos_operadores(cadastro_operador cad_op[], int total_operadores) {
    int encontrou = 0, len = maior_nome(cad_op);
    system("cls");

    for(int i = 0; i < total_operadores; i++) {
        if (cad_op[i].registrado == 1) {
            if (encontrou == 0) {
                printf("\n");
                print_chars('-', (len + 43) / 2);
                printf("RELATÓRIO - TODOS OS OPERADORES");
                print_chars('-', (len + 43) - ((len + 43) / 2));

                printf("\n\n+------+");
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
            print_status_op(cad_op[i].status_operador, 1);
            printf(" | ");
            print_nivel_op(cad_op[i].nivel_operacional, 1);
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
    int encontrou = 0, setor_existe = 0, len = maior_nome(cad_op);

    system("cls");
    setor_existe = busca_setor_operador(cad_op, setorBusca);
    if (setor_existe){
        for(int i = 0; i < total_operadores; i++) {
            if (cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
                if (encontrou == 0) {
                    printf("\n");
                    print_chars('-', (len - 1) / 2);
                    printf("OPERADORES DO SETOR %s", setorBusca);
                    print_chars('-', (len - 1) - (len - 1) / 2);

                    printf("\n\n+------+");
                    print_chars('-', len + 2);
                    printf("+-----------+\n");

                    printf("| %-4s | %-*s | %-9s |\n", "ID", len, "Nome", "Status");

                    printf("+------+");
                    print_chars('-', len + 2);
                    printf("+-----------+\n");

                    encontrou = 1;
                }

                printf("| %d | %-*s | ", cad_op[i].id_operador, len, cad_op[i].nome_operador);
                print_status_op(cad_op[i].status_operador, 1);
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
    } else {
        printf("Setor não encontrado. Tente novamente!\n\n");
    }
}

void listar_equipamentos_por_setor(cadastro_operador cad_op[], cadastro_equipamento cad_equip[], int total_equipamentos, char setorBusca[]) {
    int encontrou = 0, setor_existe = 0, len = maior_nome(cad_op);

    system("cls");
    setor_existe = busca_setor_equipamento(cad_equip, setorBusca);

    if(setor_existe){
        for(int i = 0; i < total_equipamentos; i++) {
            if(cad_equip[i].registrado == 1 && strcmp(cad_equip[i].setor_associado, setorBusca) == 0) {
                if (encontrou == 0) {
                    print_chars('-', (len + 38) / 2);
                    printf("EQUIPAMENTOS DO SETOR %s", setorBusca);
                    print_chars('-', (len + 38) - ((len + 38) / 2));

                    printf("\n\n+-----+-------------------+");
                    print_chars('-', len + 2);
                    printf("+------------+--------------------+\n");

                    printf("| %-3s | %-17s | %-*s | %-10s | %s |\n", "ID", "Tipo", len, "Operador", "Prioridade", "Estado Operacional");

                    printf("+-----+-------------------+");
                    print_chars('-', len + 2);
                    printf("+------------+--------------------+\n");
                    encontrou = 1;
                }
                printf("| %s | ", cad_equip[i].id_equipamento);
                print_tipo_equip(cad_equip[i].tipo_equipamento, 1);

                if (cad_equip[i].idx_op == LEN_OP) {
                    printf(" | %-*s | ", len, "-");
                } else {
                    printf(" | %-*s | ", len, cad_op[cad_equip[i].idx_op].nome_operador);
                }

                print_prioridade_equip(cad_equip[i].nivel_prioridade_equipamento, 1);
                printf(" | ");
                print_estado_equip(cad_equip[i].estado_equipamento, 1);
                printf(" |\n");
            }
        }

        if (!encontrou) {
            printf("Nenhum equipamento encontrado neste setor.\n");
        } else {
            printf("+-----+-------------------+");
            print_chars('-', len + 2);
            printf("+------------+--------------------+\n");
        }
    } else {
        printf("Setor não encontrado. Tente novamente!\n\n");
    }
}

void relatorio_geral_setor(cadastro_operador cad_op[], int total_ops, cadastro_equipamento cad_equip[], int total_eq, char setorBusca[]) {
    int setor_existe = 0, len = maior_nome(cad_op);

    system("cls");
    setor_existe = busca_setor_operador(cad_op, setorBusca);
    if (setor_existe){
        printf("\n-------------------------------------------RELATÓRIO INTEGRADO DO SETOR %s-------------------------------------------\n\n", setorBusca);

        print_chars('-', (len - 8) / 2);
        printf("OPERADORES NO SETOR");
        print_chars('-', ((len - 8) - (len - 8) / 2));

        printf("\n+------+");
        print_chars('-', len + 2);
        printf("+\n");

        printf("| %-4s | %-*s |\n", "ID", len, "Nome");

        printf("+------+");
        print_chars('-', len + 2);
        printf("+\n");

        for (int i = 0; i < total_ops; i++) {
            if (cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
                printf("| %d | %-*s |\n", cad_op[i].id_operador, len, cad_op[i].nome_operador);
            }
        }
        printf("+------+");
        print_chars('-', len + 2);
        printf("+\n");

    } else {
        printf("Não há operadores registrados neste setor.\n\n");
    }


    setor_existe = busca_setor_equipamento(cad_equip, setorBusca);
    if (setor_existe){ 

        printf("\n---EQUIPAMENTOS NO SETOR---\n");

        printf("+-----+-------------------+\n");
        printf("| %-3s | %-17s |\n", "ID", "Tipo");
        printf("+-----+-------------------+\n");

        for (int i = 0; i < total_eq; i++) {
            if (cad_equip[i].registrado == 1 && strcmp(cad_equip[i].setor_associado, setorBusca) == 0) {
                printf("| %s | ", cad_equip[i].id_equipamento);
                print_tipo_equip(cad_equip[i].tipo_equipamento, 1);
                printf(" |\n");
            }
        }
        printf("+-----+-------------------+\n");
    } else {
        printf("Não há equipamentos registrados neste setor.\n\n");
    }
}

void operador_mais_ativo_setor(cadastro_operador cad_op[], int total_operadores, char setorBusca[]) {
    int maiorQtd = -1;
    int indiceMaior = -1;
    int setor_existe = 0;

    setor_existe = busca_setor_operador(cad_op, setorBusca);
    if (setor_existe){
        for(int i = 0; i < total_operadores; i++) {
            if(cad_op[i].registrado == 1 && strcmp(cad_op[i].setor_operador, setorBusca) == 0) {
                if(cad_op[i].operacoes_realizadas > maiorQtd) {
                    maiorQtd = cad_op[i].operacoes_realizadas;
                    indiceMaior = i;
                }
            }
        }

        if(indiceMaior != -1) {
            printf("\nMais ativo do setor %s: %s (ID: %d) com %d operações realizadas.\n",
                setorBusca, cad_op[indiceMaior].nome_operador, cad_op[indiceMaior].id_operador, maiorQtd);
        } else {
            printf("\nNenhum operador ativo encontrado no setor %s.\n", setorBusca);
        }
    } else {
        printf("Não há operadores registrados neste setor.\n\n");
    }
}
