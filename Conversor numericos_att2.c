#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <math.h>


/*==========================================================================================*/
/*==========================================================================================*/

/* =================== ISSO AQ TUDO E A PARTE DO GUSTAVO =================*/

typedef struct {
    int parte_inteira;
    
    
    int binario[50];
    
} s_numero; /*struct para armazenar o decimal e binario*/

/*==========================================================================================*/
/*==========================================================================================*/

void dividirDecimal(double decimal, s_numero *pnum) {
    pnum->parte_inteira = (int)decimal;
    
    
}  /*funcao para dividir a parte inteira e a parte fracionaria do decimal.*/

/* ============================================================================================================================*/
/* ============================================================================================================================*/

void trocar_base_hexa(int valor_hexa[], int ilaco) {
	/* essa funcao troca os valores entre 10 e 15 dos decimais para os caracteres entre A e F dos hexadecimais */
	/* alem da troca ela imprime todo o decimal convertido em hexadecimal */
	/* valor_hexa e o vetor que esta guardado os decimais inteiros a serem convertidos */
	/* ilaco e o tamanho dele  */
	
	for(ilaco; ilaco >= 0; ilaco--) {
	
		switch(valor_hexa[ilaco]) {
			case 10: {
				printf("A");
				break;
			}
			case 11: {
				printf("B");
				break;
			}
			case 12: {
				printf("C");
				break;
			}
			case 13: {
				printf("D");
				break;
			}
			case 14: {
				printf("E");
				break;
			}
			case 15: {
				printf("F");
				break;
			}
			default:
				printf("%d", valor_hexa[ilaco]);
		}
		
	}
		
}

/* ============================================================================================================================*/
/* ============================================================================================================================*/

void converterDec_Bin(s_numero *pnum) {
    int i; 
	double resto;
    int cont = 0; /*contador para inverter o binario*/
	
    int limite; /*para o complemento de 2;*/
    
	if(pnum->parte_inteira >=0) {
	
	    /*laço para as divisoes sucessivas por dois.*/
	    for(i=0; pnum->parte_inteira != 0; i++) {
	    	
	        resto = pnum->parte_inteira % 2; 				 /* resto recebe o ponteiro apontado para a variavel 'parte_inteira' na struct */
	        pnum->parte_inteira = pnum->parte_inteira / 2;  /*o valor da 'parte_inteira' e dividido*/
	        pnum->binario[i] = resto;						/*os valores do resto da divisao e armazenado na variavel 'binario' na struct*/
	        cont++;		/*incremento do contador*/
	    }
	    
	    pnum->binario[i] = 0;  /*garante que o binario fique com 0 no comeco, indicando ele ser positivo*/
	    
	    /*laco for para imprimir na ordem correta;*/
	    for(i = cont ; i>=0; i--) {
	    	printf("%d", pnum->binario[i]);
		}
		
	} else if(pnum->parte_inteira < 0) {
		
		
	/*DAQUI PRA FRENTE e A PARTE CASO O USUARIO ESCOLHA UM NUMERO NEGATIVO, ASSIM O BINARIO e */
	/*TRANSFORMADO EM COMPLEMENTO DE 2*/
		
		pnum->parte_inteira -= (pnum->parte_inteira*2); /*isso garante que o negativo se torne positivo*/
		
		
		/*laco para as divisoes sucessivas por dois.*/
	    for(i=0; pnum->parte_inteira != 0; i++) {
	    	
	        resto = pnum->parte_inteira % 2; 				 /* resto recebe o ponteiro apontado para a variavel 'parte_inteira' na struct */
	        pnum->parte_inteira = pnum->parte_inteira / 2;  /*o valor da 'parte_inteira' e dividid*/
	        pnum->binario[i] = resto;						/*os valores do resto da divisao e armazenado na variavel 'binario' na struct*/
	        cont++;		/*incremento do contador*/
	    }
	    
	    pnum->binario[i] = 0; /*o ultimo valor recebe 0 para representar o bit de sinal 'positivo'*/
	    
	    
		
		/* 1 for para a inversao do inteiro */
		/* checar onde tem 1 para inverter os numeros apos esse 1 */
		for(i=0; i < cont; i++) {
			if(pnum->binario[i] == 1) {
				limite = i;
				break;
			}
		}
		
		for(i = limite + 1; i<=cont; i++) {	
	    	if(pnum->binario[i] == 0) {
	    		pnum->binario[i] = 1;
			} else if(pnum->binario[i] == 1) {
				pnum->binario[i] = 0;
			}
		}
		
		  for(i = cont; i>=0; i--) {
	    	printf("%d", pnum->binario[i]);
		} 
		
	} /*do else if*/
}  /*da funcao*/

/* ============================================================================================================================*/
/* ============================================================================================================================*/

void converter_Dec_Hexa(double num_decimal) {
	/* esta funçao serve para fazer as divisoes inteiras sucessivas por 16 para obter os restos  */
	int i, cont = 0;
	int resto;     
	int hexad[32];
	int divisor = (int)num_decimal;
	
	
	
	for(i=0; divisor != 0; i++) {
		
		resto = divisor % 16;
		divisor /= 16;
		hexad[i] = resto;
		cont++;
	}
	cont -= 1 ;/*isso serve pois na impressao estava saindo um vetor nao atribuido, gerando lixo de memoria*/
	trocar_base_hexa(hexad, cont);  /*funcao anterior para a impressao.*/
 
}

/*==========================================================================================*/
/*==========================================================================================*/











/* ==========   DAQUI PRA BAIXO E A PARTE DO DANIEL =============*/

/*conversor, ele utiliza o strtol para transformar as bases, ele retorna um long long int */
/*entradas aceitaveis: hex: num e -num, octa: num e -num, bin: primeiro digito sera o bit de sinal(podendo ser*/
/*substituido por + ou -) se for 0 o numero e positivo se for 1 sera negativo, se for 1 ele sera tratado */
/*segundo o complemento de 2, se for 0 ou + sera tratado normalmente, se for - sera tratado normalmente.*/
 
long long int Transforma_base_HOB_decimal(char num[32], int base){
	/*strtol retorna long int, entao para garantir o retorno correto usa-se uma var long para gerar long long int*/
	long num_transformado;
	
	/*aqui testamos se o numero e um binario*/
	if (base == 2){
		
		/* se o numero for digitado no formato de complemento de dois, nos o converteremos para um formato aceitavel */
		if (num[0] == '1'){
			num[0] = '-';
			int i, lim, tamanho_lista= strlen(num);
			
			/*apartir daq fazemos a operacao reversa a do complemento de 2*/
			for (i=tamanho_lista-1; i>0; i--){
				if (num[i]=='1'){
					lim = i;
					break;
				}
			}
			
			for (i=1; i< tamanho_lista; i++ ){
				if (i<lim && num[i]=='1'){
					num[i] = '0';
				}
				
				else if (i<lim && num[i]=='0'){
					num[i] = '1';
				}
				
				else{
					break;
				}
			}
			num_transformado = strtol(num, NULL, base);
			num[0] = ' ';
			
			/*numero long long int*/
			return num_transformado;
		}
		else{
			
			/*caso o numero seja binario mas nao esta em complemento de 2 ele e tradado de forma padrao*/
			num_transformado = strtol(num, NULL, base);
			return num_transformado;
		}
	}
			
	else{
		
		/*caso nao seja binario ele e tratado de forma padrao*/
		num_transformado = strtol(num, NULL, base);
		return num_transformado;
	}
}

/*==========================================================================================*/
/*==========================================================================================*/


/* ========== DAQUI PRA BAIXO A PARTE DA IZA =========== */

/*aplicao de exemplo:*/
int main(){
	char a[32];
	float b;
	int c;
	long long int d;
	 
	setlocale(LC_ALL, "Portuguese"); /* Configura acentuacao/idioma para portugues */
	int opcao;            /* 'opcao' guarda a escolha do menu; 'resultado' recebe o retorno da conversao */
	long long int decimal_para_octal; /* Armazena o numero decimal informado na opcao 7 */
	char resposta[10] = "sim", resposta_nova[10] = "sim"; /* Controlam se o usuario quer continuar */
	char bin[65];                    /* Buffer para ate 64 bits + caractere nulo '\0' */
	long long int resultado;
	
	printf("Gostaria de fazer alguma conversao?: ");
	scanf("%9s", resposta); /* Le ate 9 caracteres evitando estourar o array 'resposta' */

		
	/* Enquanto a resposta inicial for "sim" ou "SIM" */
	while(strcmp(resposta, "sim") == 0 || strcmp(resposta, "SIM") == 0 || strcmp(resposta, "s") == 0 || strcmp(resposta, "S" ) == 0){
		
		do{
	 		/* Exibe as opcoes do menu de conversoes */
	 		printf("0. Sair do menu de conversao\n");
			printf("01. Decimal para Binario\n");
            printf("02. Decimal para Octal\n");
            printf("03. Decimal para Hexadecimal\n");
            printf("04. Binario para Decimal\n");
            printf("05. Binario para Octal\n");
            printf("06. Binario para Hexadecimal\n");
            printf("07. Octal para Decimal\n");
            printf("08. Octal para Binario\n");
            printf("09. Octal para Hexadecimal\n");
            printf("10. Hexadecimal para Decimal\n");
            printf("11. Hexadecimal para Binario\n");
            printf("12. Hexadecimal para Octal\n");
            
            printf("\nEscolha uma opção de conversão: ");
            scanf("%d", &opcao); /* Le a opcao escolhida pelo usuario */
            system("cls");
            
            
                switch(opcao){
                case 1: /* Decimal para Binario */
                {
                    double dec_bin;
                    s_numero num_bin;
                    printf("Digite o numero decimal para transformar em binario: ");
                    scanf("%lf", &dec_bin);
                    system("cls");
                    dividirDecimal(dec_bin, &num_bin);
                    printf("Seu numero para transformacao e: %.0lf\n", dec_bin);
                    printf("E esse e seu numero transformado em binario: ");
                    converterDec_Bin(&num_bin);
                    printf("\n");
                    break;
                }

                	case 2: /* Na mensagem pede decimal para octal (embora o menu liste 7 como Octal para Decimal) */
			      printf("Digite o numero que voce quer transformar de decimal para octal: ");
					scanf("%lld", &decimal_para_octal); /* Le o numero decimal */
					system("cls"); /* Limpa a tela no Windows */
					
					if(decimal_para_octal > 0){
					    /* Nota: fazer cast para (unsigned int) pode truncar um long long int grande */
					    printf("Seu numero para transformacao e: %lld", (unsigned int)decimal_para_octal);
					    printf("\nE esse e seu numero transformado: %llo\n", decimal_para_octal); /* Imprime em octal com %llo */
					} else {
						decimal_para_octal = decimal_para_octal * -1;
					    printf("Seu numero para transformacao e: -%lld", decimal_para_octal);
					    printf("\nE esse e seu numero transformado: -%llo\n", decimal_para_octal);
					}
	              break;

                case 3: /* Decimal para Hexadecimal */
                {
                    double dec_hex;
                    printf("Digite o numero decimal para transformar em hexadecimal: ");
                    scanf("%lf", &dec_hex);
                    system("cls");
                    if(dec_hex < 0){
                    	dec_hex = dec_hex * -1;
                    printf("Seu numero para transformacao e: %.0lf\n", dec_hex);
                    printf("E esse e seu numero transformado em hexadecimal: -");
                    converter_Dec_Hexa(dec_hex);
                    printf("\n");
					}
					else{
                    printf("Seu numero para transformacao e: %.0lf\n", dec_hex);
                    printf("E esse e seu numero transformado em hexadecimal: ");
                    converter_Dec_Hexa(dec_hex);
                    printf("\n");
                	}
					break;
                }

                case 4: /* Binario para Decimal */
                  	printf("Digite o numero que voce quer transformar de binario pra decimal: ");
					scanf("%64s", bin); 
					system("cls");      
					
					resultado = Transforma_base_HOB_decimal(bin, 2); 
					
					
					if (resultado == -999999.0) {
					    printf("\nNumero invalido\n"); 
					} else {
					    printf("Seu numero para transformacao e: %s\n", bin);
					   
					    printf("E esse e seu numero transformado: %lld\n", resultado);
					}

                    break;

                case 5: /* Binario para Octal */
                    printf("Digite o numero binario para transformar em octal: ");
                    scanf("%64s", bin);
                    system("cls");
                    d = Transforma_base_HOB_decimal(bin, 2);
            
                     if(d > 0){
                        printf("Seu numero para transformacao e: %s\n", bin);
                        printf("E esse e seu numero transformado: %llo\n", d);
                    }
                    else{
                    	d = d * -1;
                    	printf("Seu numero para transformacao e: %s\n", bin);
                        printf("E esse e seu numero transformado: -%llo\n", d);
					}
                    break;

                case 6: /* Binario para Hexadecimal */
                    printf("Digite o numero binario para transformar em hexadecimal: ");
                    scanf("%64s", bin);
                    system("cls");
                    d = Transforma_base_HOB_decimal(bin, 2);
                    if (d > 0) {
                        printf("Seu numero para transformacao e: %s\n", bin);
                        printf("E esse e seu numero transformado em hexadecimal: ");
                        converter_Dec_Hexa((double)d);
                        printf("\n");
                    } else {
                    	d = d * -1;
                        printf("Seu numero para transformacao e: %s\n", bin);
                        printf("E esse e seu numero transformado em hexadecimal: -");
                        converter_Dec_Hexa((double)d);
                        printf("\n");
                    }
                    break;

                case 7: /* Octal para Decimal */
                    printf("Digite o numero octal para transformar em decimal: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 8);
                    printf("E esse e seu numero transformado em decimal: %lld\n", d);
                    break;

                case 8: /* Octal para Binario */
                {
                    s_numero num_oct_bin;
                    printf("Digite o numero octal para transformar em binario: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 8);
                    dividirDecimal((double)d, &num_oct_bin);
                    printf("E esse e seu numero transformado em binario: ");
                    converterDec_Bin(&num_oct_bin);
                    printf("\n");
                    break;
                }

                case 9: /* Octal para Hexadecimal */
                    printf("Digite o numero octal para transformar em hexadecimal: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 8);
                    if (d > 0){
                    printf("E esse e seu numero transformado em hexadecimal: ");
                    converter_Dec_Hexa((double)d);
                    printf("\n");
                	}
                	else {
                	d = d * -1;
					printf("E esse e seu numero transformado em hexadecimal: -");
                    converter_Dec_Hexa((double)d);
                    printf("\n");
					}
                    break;

                case 10: /* Hexadecimal para Decimal */
                    printf("Digite o numero hexadecimal para transformar em decimal: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 16);
                    printf("E esse e seu numero transformado em decimal: %lld\n", d);
                    break;

                case 11: /* Hexadecimal para Bin?rio */
                {
                    s_numero num_hex_bin;
                    printf("Digite o numero hexadecimal para transformar em binario: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 16);
                    dividirDecimal((double)d, &num_hex_bin);
                    printf("E esse e seu numero transformado em binario: ");
                    converterDec_Bin(&num_hex_bin);
                    printf("\n");
                    break;
                }

                case 12: /* Hexadecimal para Octal */
                    printf("Digite o numero hexadecimal para transformar em octal: ");
                    scanf("%31s", a);
                    system("cls");
                    printf("Seu numero para transformacao e: %s\n", a);
                    d = Transforma_base_HOB_decimal(a, 16);
                    if (d > 0){
                    printf("E esse e seu numero transformado em octal: %llo\n", d);
                	}
                	else {
                		d = d * -1;
                		printf("E esse e seu numero transformado em octal: -%llo\n", d);
                	
					}
					break;

                case 0:
                    printf("Encerrando menu de conversoes...\n");
                    break;

                default:
                    printf("Opcao invalida! Escolha entre 0 e 12.\n");
                    break;
            }


            /* Pergunta se deseja fazer outra convers?o dentro do la?o 'do...while' */
            printf("\nGostaria de fazer mais alguma conversao?\n");
			scanf("%9s", resposta_nova);
			if(strcmp(resposta_nova, "sim") == 0 || strcmp(resposta_nova, "SIM") == 0 || strcmp(resposta_nova, "s") == 0 || strcmp(resposta_nova, "S") == 0){
				continue; /* Volta para o inicio do 'do...while' */
			} else if (strcmp(resposta_nova, "nao") != 0 || strcmp(resposta_nova, "NAO") != 0 || strcmp(resposta_nova, "n") != 0 || strcmp(resposta_nova, "N") != 0){
				continue; /* Sai do 'do...while' */
			}
			else{
				break;
			}

        } while (opcao != 0); /* Se o usuario digitou 0 e respondeu "sim" acima, o 'do...while' ainda repetiria uma vez */

        strcpy(resposta, "não"); /* Garante que o 'while' externo encerre apos sair do 'do...while' */
  }
 }
