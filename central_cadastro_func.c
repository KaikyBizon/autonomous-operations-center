#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

void minusculo(char str[]);
void maiusculo(char str[]);
void limparBuffer();
void receber_opcao(int *opt, int min, int max);
int excedeu(char str[]);
int id_invalido(char str[], int len, int alpha);
void verificar_busca_id(char str_verificado[], char formato[], char busca[], int len, int alpha);

typedef struct {
    char id_operador[6];
    char nome_operador[72];
    char setor_operador[6];
    int nivel_operacional;
    int status_operador;
    int operacoes_realizadas;
    int registrado;
} cadastro_operador;

typedef struct {
    char id_equipamento[5];
    //char tipo_equipamento[20];
    int tipo_equipamento;
    char setor_associado[6];
    //char estado_equipamento[10];
    int estado_equipamento;
    char id_operador_equipamento[6];
    //char nivel_prioridade_equipamento[6];
    int nivel_prioridade_equipamento;
    int registrado;
} cadastro_equipamento;

int main(){
    setlocale(LC_ALL, "portuguese");

    cadastro_operador cad_op[50];
    cadastro_equipamento cad_equip[150];
    int opcao_selecionada, indice_cad_user = 0, indice_cad_equip = 0;
    int erro, flag, final = 0;
    char id_op[5] = "0000";
    int cont_equip = 0;
    char busca[6];
    int idx;

    system("cls");
    while (final == 0) {
        
        printf(
            "Selecione uma opção: \n"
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
                strcpy(cad_op[indice_cad_user].id_operador, id_op);
                printf("ID do operador: %s\n\n", cad_op[indice_cad_user].id_operador);

                // do {
                //     printf("Digite o ID do operador: ");
                //     fgets(cad_op[indice_cad_user].id_operador, 6, stdin);
                //
                //     erro = excedeu(cad_op[indice_cad_user].id_operador);
                //
                //     if (erro == 1) {
                //         printf("\nO ID deve possuir 4 dï¿½gitos!\n\n");
                //         limparBuffer();
                //     } else if (strlen(cad_op[indice_cad_user].id_operador) < 4) {
                //         erro = 1;
                //         printf("\nO ID deve possuir 4 dï¿½gitos!\n\n");
                //     } else {
                //         for (int i = 0; i < 4; i++) {
                //             if (!isdigit(cad_op[indice_cad_user].id_operador[i])) {
                //                 erro = 1;
                //                 printf("\nO ID deve ser numï¿½rico!\n\n");
                //                 break;
                //             }
                //         }
                //     }
                // } while (erro == 1 || strlen(cad_op[indice_cad_user].id_operador) < 4);

                do {
                    printf("Digite o nome do operador: ");
                    fgets(cad_op[indice_cad_user].nome_operador, 72, stdin);

                    erro = excedeu(cad_op[indice_cad_user].nome_operador);

                    if (erro == 1){
                        printf("Formato de nome inválido!\n\n");
                        limparBuffer();
                    } else if (strlen(cad_op[indice_cad_user].nome_operador) < 3) {
                        printf("Formato de nome inválido!\n\n");
                    }
                    
                } while (erro == 1 || strlen(cad_op[indice_cad_user].nome_operador) < 3);

                do {
                    printf("Digite o setor do operador: ");
                    fgets(cad_op[indice_cad_user].setor_operador, 6, stdin);

                    erro = excedeu(cad_op[indice_cad_user].setor_operador);

                    if (erro == 1) {
                        printf("O setor dever conter 4 caracteres");
                        limparBuffer();
                    } else if (strlen(cad_op[indice_cad_user].setor_operador) < 4) {
                        printf("O setor dever conter 4 caracteres");
                    } else if (!isalpha(cad_op[indice_cad_user].setor_operador[0]) ||
                               !isalpha(cad_op[indice_cad_user].setor_operador[1]) ||
                               !isdigit(cad_op[indice_cad_user].setor_operador[2]) ||
                               !isdigit(cad_op[indice_cad_user].setor_operador[3])) {
                        printf("O setor deve conter 2 letras e 2 dígitos em sequência (EX: AA99)!");
                    } else {
                        maiusculo(cad_op[indice_cad_user].setor_operador);
                    }
                } while (erro == 1 ||
                        strlen(cad_op[indice_cad_user].setor_operador) < 4  ||
                        !isalpha(cad_op[indice_cad_user].setor_operador[0]) ||
                        !isalpha(cad_op[indice_cad_user].setor_operador[1]) ||
                        !isdigit(cad_op[indice_cad_user].setor_operador[2]) ||
                        !isdigit(cad_op[indice_cad_user].setor_operador[3]));

                printf("Nível operacional do operador:\n\n"
                        "1. Básico\n"
                        "2. Intermediário\n"
                        "3. Supervisor técnico\n\n");
                
                receber_opcao(&opcao_selecionada, 1, 3);

                cad_op[indice_cad_user].nivel_operacional = opcao_selecionada;

                printf("\nStatus do operador:\n\n"
                        "1. Ativo\n"
                        "2. Ocupado\n"
                        "3. Inativo\n"
                        "4. Bloqueado\n\n");

                receber_opcao(&opcao_selecionada, 1, 4);

                cad_op[indice_cad_user].status_operador = opcao_selecionada;

                do {
                    printf("\nDigite a quantidade de operações já realizadas pelo operador: ");
                    flag = scanf("%d", &cad_op[indice_cad_user].operacoes_realizadas);
                    limparBuffer();

                    if (flag == 0) {
                        printf("O valor deve ser numï¿½rico.\n");
                    } else if (cad_op[indice_cad_user].operacoes_realizadas < 0) {
                        printf("O valor nï¿½o pode ser negativo.\n");
                    }
                } while (flag == 0 || cad_op[indice_cad_user].operacoes_realizadas < 0);

                cad_op[indice_cad_user].registrado = 1;

                indice_cad_user++;

                for (int i = 3; i >= 0; i--) {
                    if (id_op[i] < '9') {
                        id_op[i]++;
                        break;
                    } else {
                        id_op[i] = '0';
                    }
                }

                break;


            // cadastro de equipamento
            case 2:
                //id do equipamento

                    //tipo de equipamento
                    printf("\nSelecione o tipo de equipamento: \n\n"
                        "1. Drone\n"
                        "2. Camera\n"
                        "3. Cancela de acesso\n"
                        "4. Catraca digital\n\n");

                    receber_opcao(&opcao_selecionada, 1, 4);
                    
                    cad_equip[indice_cad_equip].tipo_equipamento = opcao_selecionada;
                    

                //setor associado
                do {
                    printf("Digite o setor do equipamento: ");
                    fgets(cad_equip[indice_cad_equip].setor_associado, 6, stdin);

                    erro = excedeu(cad_equip[indice_cad_equip].setor_associado);

                    if (erro == 1) {
                        printf("O setor dever conter 4 caracteres\n\n");
                        limparBuffer();
                    } else if (strlen(cad_equip[indice_cad_equip].setor_associado) < 4) {
                        printf("O setor dever conter 4 caracteres\n\n");
                    } else if (!isalpha(cad_equip[indice_cad_equip].setor_associado[0]) ||
                               !isalpha(cad_equip[indice_cad_equip].setor_associado[1]) ||
                               !isdigit(cad_equip[indice_cad_equip].setor_associado[2]) ||
                               !isdigit(cad_equip[indice_cad_equip].setor_associado[3])) {
                        printf("O setor deve conter 2 letras e 2 dígitos em sequência (EX: AA99)!\n\n");
                    } else {
                        maiusculo(cad_equip[indice_cad_equip].setor_associado);
                    }
                } while (erro == 1 ||
                        strlen(cad_equip[indice_cad_equip].setor_associado) < 4  ||
                        !isalpha(cad_equip[indice_cad_equip].setor_associado[0]) ||
                        !isalpha(cad_equip[indice_cad_equip].setor_associado[1]) ||
                        !isdigit(cad_equip[indice_cad_equip].setor_associado[2]) ||
                        !isdigit(cad_equip[indice_cad_equip].setor_associado[3]));


                    //estado operacional
                    printf("Selecione o estado operacional do equipamento:\n\n"
                        "1. Ativo\n"
                        "2. Inativo\n"
                        "3. Manutenção\n\n");
                
                    receber_opcao(&opcao_selecionada, 1, 3);

                    cad_equip[indice_cad_equip].estado_equipamento = opcao_selecionada;
                    
                
                    //id do operador
                    do {
                        printf("\nDigite o ID do operador responsável:");
                        fgets(cad_equip[indice_cad_equip].id_operador_equipamento, 6, stdin);
                        
                        erro = excedeu(cad_equip[indice_cad_equip].id_operador_equipamento);

                        if (erro == 1) {
                            printf("O id dever conter 4 caracteres\n\n");
                            limparBuffer();
                        } else {
                            for(int i = 0; i <= indice_cad_user; i++) {
                                erro = 1;
                                if(!strcmp(cad_op[i].id_operador, cad_equip[indice_cad_equip].id_operador_equipamento)){
                                    erro = 0;
                                    break;
                                }
                            }
                            if (erro){
                                printf("Esse ID não está cadastrado. Tente novamente!\n\n");
                            }
                        }

                    } while (erro);

                    //nivel de prioridade
                    printf("\nSelecione o nível de prioridade do equipamento:\n\n"
                           "1. Baixa\n"
                           "2. Média\n"
                           "3. Alta\n\n");

                    receber_opcao(&opcao_selecionada, 1, 3);

                    cad_equip[indice_cad_equip].nivel_prioridade_equipamento = opcao_selecionada;

                break;
            case 3:
                system("cls");
                printf("Atualizar:\n\n"
                       "1. Estado operacional do equipamento\n"
                       "2. Status do operador\n"
                       "3. Setor do equipamento\n"
                       "4. Registrar ocorrências\n"
                       "5. Desativar registros\n\n");

                receber_opcao(&opcao_selecionada, 1, 5);

                switch (opcao_selecionada) {
                    case 1:
                        if (cont_equip == 0) {
                            printf("Nenhum equipamento registrado!\n\n");
                            break;
                        }

                        verificar_busca_id("ID do equipamento", "A99", busca, 3, 1);

                        maiusculo(busca);

                        erro = 1;
                        for (int i = 0; i < 150; i++) {
                            if (cad_equip[i].registrado == 1 &&
                                strcmp(cad_equip[i].id_equipamento, busca) == 0) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("Equipamento não encontrado.\n");
                        } else {
                            printf(
                                "\nEquipamento %s - %d\n"
                                "Estado atual: ",
                                cad_equip[idx].id_equipamento,
                                cad_equip[idx].tipo_equipamento
                            );
                            switch (cad_equip[idx].estado_equipamento) {
                                case 1:
                                    printf("Ativo\n\n");
                                    break;
                                case 2:
                                    printf("Inativo\n\n");
                                    break;
                                case 3:
                                    printf("Manutenção\n\n");
                                    break;
                            }

                            printf("Atualizar estado:\n"
                                   "1. Ativo\n"
                                   "2. Inativo\n"
                                   "3. Manutenção\n\n");

                            receber_opcao(&opcao_selecionada, 1, 3);

                            cad_equip[idx].estado_equipamento = opcao_selecionada;
                            printf("\nEstado atualizado com sucesso!\n\n");
                        }
                        break;
                    case 2:
                        if (indice_cad_user == 0) {
                            printf("Nenhum operador registrado!");
                            break;
                        }

                        verificar_busca_id("ID do operador", "0000", busca, 4, 0);

                        erro = 1;
                        for (int i = 0; i < 50; i++) {
                            if (cad_op[i].registrado == 1 &&
                                strcmp(cad_op[i].id_operador, busca) == 0) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("\nOperador não encontrado.\n\n");
                        } else {
                            printf(
                                "\nOperador %s - %s\n"
                                "Status atual: ",
                                cad_op[idx].id_operador,
                                cad_op[idx].nome_operador
                            );

                            switch (cad_op[idx].status_operador) {
                                case 1:
                                    printf("Ativo\n\n");
                                    break;
                                case 2:
                                    printf("Ocupado\n\n");
                                    break;
                                case 3:
                                    printf("Inativo\n\n");
                                    break;
                                case 4:
                                    printf("Bloqueado\n\n");
                                    break;
                            }

                            printf("Atualizar status:\n"
                                   "1. Ativo\n"
                                   "2. Ocupado\n"
                                   "3. Inativo\n"
                                   "4. Bloqueado\n\n");

                            receber_opcao(&opcao_selecionada, 1, 4);

                            cad_op[idx].status_operador = opcao_selecionada;
                            printf("\nStatus atualizado com sucesso!\n\n");
                        }

                        break;
                    case 3:
                        if (cont_equip == 0) {
                            printf("Nenhum equipamento registrado!\n\n");
                            break;
                        }

                        verificar_busca_id("ID do equipamento", "A99", busca, 3, 1);

                        maiusculo(busca);

                        erro = 1;
                        for (int i = 0; i < 150; i++) {
                            if (strcmp(cad_equip[i].id_equipamento, busca) == 0) {
                                idx = i;
                                erro = 0;
                                break;
                            }
                        }

                        if (erro == 1) {
                            printf("Equipamento não encontrado.\n");
                        } else {
                            printf(
                                "Equipamento %s - %d\n"
                                "Setor atual: %s\n\n",
                                cad_equip[idx].id_equipamento,
                                cad_equip[idx].tipo_equipamento,
                                cad_equip[idx].setor_associado
                            );

                            verificar_busca_id("setor", "AA99", busca, 4, 2);

                            strcpy(cad_equip[idx].setor_associado, busca);

                            printf("\nSetor atualizado com sucesso!\n\n");
                        }
                        break;
                    case 4:
                        break;
                    case 5:
                        printf("Desativar:\n\n"
                               "1. Operador\n"
                               "2. Equipamento\n\n");

                        receber_opcao(&opcao_selecionada, 1, 2);

                        switch (opcao_selecionada) {
                            case 1:
                                if (cont_equip == 0) {
                                    printf("Nenhum equipamento registrado!\n\n");
                                    break;
                                }

                                verificar_busca_id("ID do equipamento", "A99", busca, 3, 1);

                                maiusculo(busca);

                                erro = 1;
                                for (int i = 0; i < 150; i++) {
                                    if (cad_equip[i].registrado == 1 &&
                                        strcmp(cad_equip[i].id_equipamento, busca) == 0) {
                                        idx = i;
                                        erro = 0;
                                        break;
                                    }
                                }

                                if (erro == 1) {
                                    printf("Equipamento não encontrado.\n");
                                } else {
                                    cad_equip[idx].registrado = 0;
                                }
                                break;
                            case 2:
                                if (indice_cad_user == 0) {
                                    printf("Nenhum operador registrado!");
                                    break;
                                }

                                verificar_busca_id("ID do operador", "0000", busca, 4, 0);

                                erro = 1;
                                for (int i = 0; i < 50; i++) {
                                    if (cad_op[i].registrado == 1 &&
                                        strcmp(cad_op[i].id_operador, busca) == 0) {
                                        idx = i;
                                        erro = 0;
                                        break;
                                    }
                                }

                                if (erro == 1) {
                                    printf("\nOperador não encontrado.\n\n");
                                } else {
                                    cad_op[idx].registrado = 0;
                                }
                                break;
                        }
                        break;
                }
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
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
        flag = scanf("%1d", opt);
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
        if (!isalpha(str[i])) {
            return 1;
        }
    }

    for (int i = relativo; i < len; i++) {
        if (!isdigit(str[i])) {
            return 1;
        }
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
                            str_verificado,
                            alpha,
                            len - alpha,
                            formato);
                }
            }
        }
    } while (erro == 1);
}

void minusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

void maiusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}
