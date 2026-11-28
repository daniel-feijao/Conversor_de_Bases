#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <math.h>

typedef struct {
    int parte_inteira;
    double parte_frac;
    int binario[50];
    int bin_frac[50];
} s_numero;

/*==========================================================================================*/

/* Divide um numero decimal em parte inteira e parte fracionaria */
void dividirDecimal(double decimal, s_numero *pnum) {
    pnum->parte_inteira = (int)decimal;
    pnum->parte_frac = decimal - (int)decimal;
}

/*==========================================================================================*/

/* Imprime os digitos hexadecimais (0-9 e A-F) na ordem correta */
void trocar_base_hexa(int valor_hexa[], int ilaco) {
    for (; ilaco >= 0; ilaco--) {
        switch (valor_hexa[ilaco]) {
            case 10:
                printf("A");
                break;
            case 11:
                printf("B");
                break;
            case 12:
                printf("C");
                break;
            case 13:
                printf("D");
                break;
            case 14:
                printf("E");
                break;
            case 15:
                printf("F");
                break;
            default:
                printf("%d", valor_hexa[ilaco]);
                break;
        }
    }
}

/*==========================================================================================*/

/* Converte decimal (suportando numero negativo e parte fracionaria) para binario */
void converterDec_Bin(s_numero *pnum) {
    int i;
    double resto;
    int cont = 0;
    double fracao;
    int limite;

    if (pnum->parte_inteira >= 0) {
        for (i = 0; pnum->parte_inteira != 0; i++) {
            resto = pnum->parte_inteira % 2;
            pnum->parte_inteira = pnum->parte_inteira / 2;
            pnum->binario[i] = (int)resto;
            cont++;
        }

        pnum->binario[i] = 0;

        for (i = cont; i >= 0; i--) {
            printf("%d", pnum->binario[i]);
        }

        printf(",");

        for (i = 0; i < 4; i++) {
            fracao = pnum->parte_frac * 2;
            pnum->bin_frac[i] = (int)fracao;

            pnum->parte_frac *= 2;
            pnum->parte_frac = fracao - pnum->bin_frac[i];

            printf("%d", pnum->bin_frac[i]);
        }
    } else {
        /* Complemento de dois para numeros inteiros negativos */
        pnum->parte_inteira -= (pnum->parte_inteira * 2);
        pnum->parte_frac -= (pnum->parte_frac * 2);

        for (i = 0; pnum->parte_inteira != 0; i++) {
            resto = pnum->parte_inteira % 2;
            pnum->parte_inteira = pnum->parte_inteira / 2;
            pnum->binario[i] = (int)resto;
            cont++;
        }

        pnum->binario[i] = 0;

        limite = cont;
        for (i = 0; i < cont; i++) {
            if (pnum->binario[i] == 1) {
                limite = i;
                break;
            }
        }

        for (i = limite + 1; i <= cont; i++) {
            if (pnum->binario[i] == 0) {
                pnum->binario[i] = 1;
            } else if (pnum->binario[i] == 1) {
                pnum->binario[i] = 0;
            }
        }

        for (i = cont; i >= 0; i--) {
            printf("%d", pnum->binario[i]);
        }
    }
}

/*==========================================================================================*/

/* Converte numero decimal inteiro positivo para hexadecimal */
void converter_Dec_Hexa(long long int num_decimal) {
    int i, cont = 0;
    int resto;
    int hexad[32];
    long long int divisor = num_decimal;

    if (divisor == 0) {
        printf("0");
        return;
    }

    for (i = 0; divisor != 0; i++) {
        resto = (int)(divisor % 16);
        divisor /= 16;
        hexad[i] = resto;
        cont++;
    }

    cont -= 1;
    trocar_base_hexa(hexad, cont);
}

/*==========================================================================================*/

/* Converte string em base nao-binaria (inteiro positivo) para decimal */
long long int Transforma_base_HOB_decimal(char num[32], int base) {
    long num_transformado;
    num_transformado = strtol(num, NULL, base);
    return (long long int)num_transformado;
}

/*==========================================================================================*/

/* Converte string em binario (suportando sinal e fracao) para decimal */
double binario_para_decimal(char binario[]) {
    double decimal = 0.0;
    double potencia = 1.0;
    int tamanho = (int)strlen(binario);
    int i;
    int inicio = 0;
    int sinal = 1;
    int posseparador = -1;
    int fiminteira = tamanho;

    if (binario[0] == '-') {
        sinal = -1;
        inicio = 1;
    }

    for (i = fiminteira - 1; i >= inicio; i--) {
        if (binario[i] == '1') {
            decimal = decimal + potencia;
        } else if (binario[i] != '0') {
            return -999999.0;
        }
        potencia = potencia * 2.0;
    }

    if (posseparador != -1) {
        potencia = 0.5;
        for (i = posseparador + 1; i < tamanho; i++) {
            if (binario[i] == '1') {
                decimal += potencia;
            } else if (binario[i] != '0') {
                return -999999.0;
            }
            potencia = potencia / 2.0;
        }
    }

    return decimal * sinal;
}

/*==========================================================================================*/

int main() {
    char a[32];
    long long int d;
    int opcao;
    long long int decimal_para_octal;
    char resposta[16] = "nao";
    char resposta_nova[16] = "nao";
    char bin[65];
    double resultado;

    setlocale(LC_ALL, "");

    printf("Deseja realizar uma conversao de bases numericas? (s/n ou sim/nao): ");
    scanf("%15s", resposta);

    while (strcmp(resposta, "s") == 0 || strcmp(resposta, "S") == 0 || strcmp(resposta, "sim") == 0 || strcmp(resposta, "SIM") == 0) {
        do {
            printf("\n=== MENU DE CONVERSOES ===\n");
            printf(" 1. Decimal para Binario\n");
            printf(" 2. Decimal para Octal\n");
            printf(" 3. Decimal para Hexadecimal\n");
            printf(" 4. Binario para Decimal\n");
            printf(" 5. Binario para Octal\n");
            printf(" 6. Binario para Hexadecimal\n");
            printf(" 7. Octal para Decimal\n");
            printf(" 8. Octal para Binario\n");
            printf(" 9. Octal para Hexadecimal\n");
            printf("10. Hexadecimal para Decimal\n");
            printf("11. Hexadecimal para Binario\n");
            printf("12. Hexadecimal para Octal\n");
            printf(" 0. Encerrar o programa\n");
            printf("\nInforme a opcao desejada: ");
            scanf("%d", &opcao);
            system("cls");

            switch (opcao) {
                case 1: {
                    double dec_bin;
                    s_numero num_bin;
                    printf("Informe o numero decimal para conversao em binario: ");
                    scanf("%lf", &dec_bin);
                    system("cls");
                    dividirDecimal(dec_bin, &num_bin);
                    printf("Numero informado: %lf\n", dec_bin);
                    printf("Resultado em binario: ");
                    converterDec_Bin(&num_bin);
                    printf("\n");
                    break;
                }

                case 2:
                    printf("Informe o numero inteiro positivo para conversao de decimal para octal: ");
                    scanf("%lld", &decimal_para_octal);
                    system("cls");
                    if (decimal_para_octal < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %lld\n", decimal_para_octal);
                        printf("Resultado em octal: %llo\n", decimal_para_octal);
                    }
                    break;

                case 3: {
                    long long int dec_hex;
                    printf("Informe o numero inteiro positivo para conversao em hexadecimal: ");
                    scanf("%lld", &dec_hex);
                    system("cls");
                    if (dec_hex < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %lld\n", dec_hex);
                        printf("Resultado em hexadecimal: ");
                        converter_Dec_Hexa(dec_hex);
                        printf("\n");
                    }
                    break;
                }

                case 4:
                    printf("Informe o numero binario para conversao em decimal: ");
                    scanf("%64s", bin);
                    system("cls");
                    resultado = binario_para_decimal(bin);
                    if (resultado == -999999.0) {
                        printf("Entrada invalida: informe apenas digitos binarios validos.\n");
                    } else {
                        printf("Numero informado: %s\n", bin);
                        printf("Resultado em decimal: %g\n", resultado);
                    }
                    break;

                case 5:
                    printf("Informe o numero binario para conversao em octal: ");
                    scanf("%64s", bin);
                    system("cls");
                    resultado = binario_para_decimal(bin);
                    if (resultado == -999999.0 || resultado < 0) {
                        printf("Entrada invalida para esta conversao.\n");
                    } else {
                        d = (long long int)resultado;
                        printf("Numero informado: %s\n", bin);
                        printf("Resultado em octal: %llo\n", d);
                    }
                    break;

                case 6:
                    printf("Informe o numero binario para conversao em hexadecimal: ");
                    scanf("%64s", bin);
                    system("cls");
                    resultado = binario_para_decimal(bin);
                    if (resultado == -999999.0 || resultado < 0) {
                        printf("Entrada invalida para esta conversao.\n");
                    } else {
                        d = (long long int)resultado;
                        printf("Numero informado: %s\n", bin);
                        printf("Resultado em hexadecimal: ");
                        converter_Dec_Hexa(d);
                        printf("\n");
                    }
                    break;

                case 7:
                    printf("Informe o numero octal para conversao em decimal: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 8);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        printf("Resultado em decimal: %lld\n", d);
                    }
                    break;

                case 8: {
                    s_numero num_oct_bin;
                    printf("Informe o numero octal para conversao em binario: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 8);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        dividirDecimal((double)d, &num_oct_bin);
                        printf("Resultado em binario: ");
                        converterDec_Bin(&num_oct_bin);
                        printf("\n");
                    }
                    break;
                }

                case 9:
                    printf("Informe o numero octal para conversao em hexadecimal: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 8);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        printf("Resultado em hexadecimal: ");
                        converter_Dec_Hexa(d);
                        printf("\n");
                    }
                    break;

                case 10:
                    printf("Informe o numero hexadecimal para conversao em decimal: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 16);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        printf("Resultado em decimal: %lld\n", d);
                    }
                    break;

                case 11: {
                    s_numero num_hex_bin;
                    printf("Informe o numero hexadecimal para conversao em binario: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 16);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        dividirDecimal((double)d, &num_hex_bin);
                        printf("Resultado em binario: ");
                        converterDec_Bin(&num_hex_bin);
                        printf("\n");
                    }
                    break;
                }

                case 12:
                    printf("Informe o numero hexadecimal para conversao em octal: ");
                    scanf("%31s", a);
                    system("cls");
                    d = Transforma_base_HOB_decimal(a, 16);
                    if (d < 0) {
                        printf("Entrada invalida: informe apenas numeros inteiros positivos.\n");
                    } else {
                        printf("Numero informado: %s\n", a);
                        printf("Resultado em octal: %llo\n", d);
                    }
                    break;

                case 0:
                    printf("Encerrando o menu de conversoes.\n");
                    break;

                default:
                    printf("Opcao invalida. Selecione uma opcao entre 0 e 12.\n");
                    break;
            }

            if (opcao == 0) {
                break;
            }

            printf("\nDeseja realizar outra conversao? (s/n ou sim/nao): ");
            scanf("%15s", resposta_nova);
            if (strcmp(resposta_nova, "s") == 0 || strcmp(resposta_nova, "S") == 0 || strcmp(resposta_nova, "sim") == 0 || strcmp(resposta_nova, "SIM") == 0) {
                continue;
            } else if (strcmp(resposta_nova, "n") == 0 || strcmp(resposta_nova, "N") == 0 || strcmp(resposta_nova, "nao") == 0 || strcmp(resposta_nova, "NAO") == 0) {
                break;
            } else {
                break;
            }

        } while (opcao != 0);

        strcpy(resposta, "nao");
    }

    printf("Programa encerrado.\n");
    return 0;
}
