#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

void minusculo(char str[]);
void limparBuffer();
void receber_opcao(int *opt, int min, int max);

typedef struct {
    char id_operador[5];
    char nome_operador[6];
    char setor_operador[5];
    char nivel_operacional[19];
    char status_operador[10];
    int operacoes_realizadas;
} cadastro_operador;

typedef struct{
    char id_equipamento[4];
    char tipo_equipamento[20];
    char setor_associado[5];
    char estado_equipamento[10];
    char id_operador_equipamento[5];
    char nivel_prioridade_equipamento[6];
} cadastro_equipamento;

int main(){
    setlocale(LC_ALL, "portuguese");

    cadastro_operador cad_op[50];
    cadastro_equipamento cad_equip;
    int opcao_selecionada, indice_cad_user = 0;
    int erro;

    while (1) {
        printf(
            "Selecione uma opção: \n"
            "1. Cadastrar operador\n"
            "2. Cadastrar equipamento\n"
            "3. Atualizar cadastro\n"
            "4. Consultar registro\n"
            "5. Gerar relatório operacional\n\n"
            );

        receber_opcao(&opcao_selecionada, 1, 5);

        switch (opcao_selecionada) {
            case 1:
                do {
                    erro = 0;
                    printf("Digite o ID do operador:");
                    limparBuffer();
                    fgets(cad_op[indice_cad_user].id_operador, 5, stdin);
                    cad_op[indice_cad_user].id_operador[strcspn(cad_op[indice_cad_user].id_operador, "\n")] = '\0';

                    if (strlen(cad_op[indice_cad_user].id_operador) != 4){
                        printf("\nO ID deve possuir 4 dígitos!\n\n");
                    } else {
                      for (int i = 0; i < 4; i++) {
                        if (!isdigit(cad_op[indice_cad_user].id_operador[i])) {
                          erro = 1;
                          break;
                        }
                      }
                    }
                } while (erro == 1 || strlen(cad_op[indice_cad_user].id_operador) != 4);

                do {
                    printf("Digite o nome do operador:");
                    scanf("%s", &cad_op[indice_cad_user].nome_operador);

                    if (strlen(cad_op[indice_cad_user].nome_operador) > 70 || strlen(cad_op[indice_cad_user].nome_operador) < 3){
                        printf("Formato de nome inválido!\n\n");
                    }
                } while (strlen(cad_op[indice_cad_user].nome_operador) > 70 || strlen(cad_op[indice_cad_user].nome_operador) < 3);

                do {
                    printf("Digite o setor do operador:");
                    scanf("%s", &cad_op[indice_cad_user].setor_operador);

                    if (strlen(cad_op[indice_cad_user].setor_operador) != 4
                         || !isalpha(cad_op[indice_cad_user].setor_operador[0])
                         || !isalpha(cad_op[indice_cad_user].setor_operador[1])
                         || !isdigit(cad_op[indice_cad_user].setor_operador[2])
                         || !isdigit(cad_op[indice_cad_user].setor_operador[3]))
                         {
                            printf("O setor deve conter 2 letras e 2 dígitos em sequência (EX: AA99)!");
                         }
                } while (strlen(cad_op[indice_cad_user].setor_operador) != 4
                         || !isalpha(cad_op[indice_cad_user].setor_operador[0])
                         || !isalpha(cad_op[indice_cad_user].setor_operador[1])
                         || !isdigit(cad_op[indice_cad_user].setor_operador[2])
                         || !isdigit(cad_op[indice_cad_user].setor_operador[3]));

                do {
                    printf("Digite o nivel operacional do operador: \n\n Básico\nIntermediário\nSupervisor técnico");
                    scanf("%[^\n]", &cad_op[indice_cad_user].nivel_operacional);
                    limparBuffer();
                    minusculo(cad_op[indice_cad_user].nivel_operacional);

                    if (strcmp(cad_op[indice_cad_user].nivel_operacional, "basico") != 0
                         && strcmp(cad_op[indice_cad_user].nivel_operacional, "intermediario") != 0
                         && strcmp(cad_op[indice_cad_user].nivel_operacional, "supervisor tecnico") != 0 )
                         {
                             printf("Digite um status válido!");
                         }

                } while (strcmp(cad_op[indice_cad_user].nivel_operacional, "basico") != 0
                         && strcmp(cad_op[indice_cad_user].nivel_operacional, "intermediario") != 0
                         && strcmp(cad_op[indice_cad_user].nivel_operacional, "supervisor tecnico") != 0 );

                do {
                printf("Digite o status do operador:");
                scanf("%s", &cad_op[indice_cad_user].status_operador);
                minusculo(cad_op[indice_cad_user].status_operador);

                    if (strcmp(cad_op[indice_cad_user].status_operador, "ativo") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "ocupado") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "inativo") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "bloqueado") != 0)
                         {
                             printf("Digite um status válido!");
                         }

                } while (strcmp(cad_op[indice_cad_user].status_operador, "ativo") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "ocupado") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "inativo") != 0
                         && strcmp(cad_op[indice_cad_user].status_operador, "bloqueado") != 0);

                printf("Digite a quantide de operações já realizadas pelo operador:");
                scanf("%d", &cad_op[indice_cad_user].operacoes_realizadas);

                indice_cad_user++;
                break;
        }
        break;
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
            printf("Opção fora dos limites. Tente novamente.");
        }
    } while (flag == 0 || *opt > max || *opt < min);
}

void minusculo(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
