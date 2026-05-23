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

typedef struct {
    char id_operador[6];
    char nome_operador[72];
    char setor_operador[6];
    // char nivel_operacional[19];
    int nivel_operacional;
    // char status_operador[10];
    int status_operador;
    int operacoes_realizadas;
} cadastro_operador;

typedef struct{
    char id_equipamento[5];
    char tipo_equipamento[20];
    char setor_associado[6];
    char estado_equipamento[10];
    char id_operador_equipamento[6];
    char nivel_prioridade_equipamento[6];
} cadastro_equipamento;

int main(){
    setlocale(LC_ALL, "portuguese");

    cadastro_operador cad_op[50];
    cadastro_equipamento cad_equip;
    int opcao_selecionada, indice_cad_user = 0;
    int erro, flag, final = 0;
    char id_op[5] = "0000";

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
                //         printf("\nO ID deve possuir 4 dígitos!\n\n");
                //         limparBuffer();
                //     } else if (strlen(cad_op[indice_cad_user].id_operador) < 4) {
                //         erro = 1;
                //         printf("\nO ID deve possuir 4 dígitos!\n\n");
                //     } else {
                //         for (int i = 0; i < 4; i++) {
                //             if (!isdigit(cad_op[indice_cad_user].id_operador[i])) {
                //                 erro = 1;
                //                 printf("\nO ID deve ser numérico!\n\n");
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
                        printf("O valor deve ser numérico.\n");
                    } else if (cad_op[indice_cad_user].operacoes_realizadas < 0) {
                        printf("O valor não pode ser negativo.\n");
                    }
                } while (flag == 0 || cad_op[indice_cad_user].operacoes_realizadas < 0);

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
            case 2:
                break;
            case 3:
                system("cls");
                printf("Atualizar:\n\n"
                       "1. Estado operacional do equipamento\n"
                       "2. Disponibilidade dos operadores\n"
                       "3. Setor do equipamento\n"
                       "4. Registrar ocorrências\n"
                       "5. Desativar registros\n\n");

                receber_opcao(&opcao_selecionada, 1, 5);

                switch (opcao_selecionada) {
                    case 1:
                        break;
                    case 2:
                        break;
                    case 3:
                        break;
                    case 4:
                        break;
                    case 5:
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

        if (*opt > max || *opt < min) {
            printf("Opção fora dos limites. Tente novamente.\n");
        }
    } while (flag == 0 || *opt > max || *opt < min);
}

int excedeu(char str[]) {
    int out = 0;
    if (str[strlen(str) - 1] != '\n') {
        out = 1;
    }

    str[strcspn(str, "\n")] = '\0';

    return out;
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

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
