#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "expressao.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void testaExpressao(const char *posFixa, const char *esperadoInFixa, float esperadoValor) { 

    char *inFixa;
    float valor;
    char *copiaPosFixa;

    printf("\n=== Teste ===\n");
    printf("Pós-fixa: %s\n", posFixa);
    
    copiaPosFixa = (char*)malloc(strlen(posFixa) + 1);
    strcpy(copiaPosFixa, posFixa);
    
    inFixa = getFormaInFixa(copiaPosFixa);
    valor = getValorPosFixa(copiaPosFixa);
    
    printf("Infixa obtida: %s\n", inFixa ? inFixa : "NULL");
    printf("Infixa esperada: %s\n", esperadoInFixa);
    printf("Valor obtido: %.6f\n", valor);
    printf("Valor esperado: %.6f\n", esperadoValor);
    
    if (inFixa != NULL && strcmp(inFixa, esperadoInFixa) == 0) { 

        printf("✓ Infixa CORRETA\n");

    }
    else { 

        printf("✗ Infixa INCORRETA\n");

    }
    
    if (fabs(valor - esperadoValor) < 0.01) { 

        printf("✓ Valor CORRETO\n");

    }
    else { 

        printf("✗ Valor INCORRETO\n");

    }
    
    if (inFixa != NULL) { 

        free(inFixa);

    }
    free(copiaPosFixa);

}

int main() { 

    printf("========================================\n");
    printf("  TESTES DA TABELA DE INSTRUÇÕES\n");
    printf("========================================\n");

    // Teste 1: 3 4 + 5 * -> (3 + 4) * 5 = 35
    testaExpressao("3 4 + 5 *", "(3+4)*5", 35.0);

    // Teste 2: 7 2 * 4 + -> 7 * 2 + 4 = 18
    testaExpressao("7 2 * 4 +", "7*2+4", 18.0);

    // Teste 3: 8 5 2 4 + * + -> 8 + (5 * (2 + 4)) = 38
    testaExpressao("8 5 2 4 + * +", "8+(5*(2+4))", 38.0);

    // Teste 4: 6 2 / 3 + 4 * -> (6 / 2 + 3) * 4 = 24
    testaExpressao("6 2 / 3 + 4 *", "(6/2+3)*4", 24.0);

    // Teste 5: 9 5 2 8 * 4 + * + -> 9 + (5 * (4 + 8 * 2)) = 109
    testaExpressao("9 5 2 8 * 4 + * +", "9+(5*(4+8*2))", 109.0);

    // Teste 6: 2 3 + log 5 / -> log(2 + 3) / 5 ≈ 0.14
    testaExpressao("2 3 + log 5 /", "log(2+3)/5", log10(5.0) / 5.0);

    // Teste 7: 10 log 3 ^ 2 + -> (log10)^3 + 2 = 3
    testaExpressao("10 log 3 ^ 2 +", "(log10)^3+2", 3.0);

    // Teste 8: 45 60 + 30 cos * -> (45 + 60) * cos(30) ≈ 90.93
    testaExpressao("45 60 + 30 cos *", "(45+60)*cos(30)", 105.0 * cos(30.0 * M_PI / 180.0));

    // Teste 9: 0.5 45 sen 2 ^ + -> sen(45)^2 + 0.5 = 1
    float sen45 = sin(45.0 * M_PI / 180.0);
    testaExpressao("0.5 45 sen 2 ^ +", "sen(45)^2+0.5", sen45 * sen45 + 0.5);

    printf("\n========================================\n");
    printf("  TESTES ADICIONAIS\n");
    printf("========================================\n");

    // Teste adicional 1: Operação simples
    testaExpressao("5 3 +", "5+3", 8.0);

    // Teste adicional 2: Raiz quadrada
    testaExpressao("16 raiz", "raiz(16)", 4.0);

    // Teste adicional 3: Função com operação
    testaExpressao("4 2 + raiz", "raiz(4+2)", sqrt(6.0));

    // Teste adicional 4: Múltiplas funções
    testaExpressao("30 sen 2 ^ 30 cos 2 ^ +", "sen(30)^2+cos(30)^2", 
                   pow(sin(30.0 * M_PI / 180.0), 2) + pow(cos(30.0 * M_PI / 180.0), 2));

    // Teste adicional 5: Módulo
    testaExpressao("10 3 %", "10%3", 1.0);

    printf("\n========================================\n");
    printf("  TESTES DE CASOS EXTREMOS\n");
    printf("========================================\n");

    // Teste com zero
    testaExpressao("0 5 +", "0+5", 5.0);
    testaExpressao("5 0 +", "5+0", 5.0);
    testaExpressao("0 5 *", "0*5", 0.0);
    testaExpressao("5 0 *", "5*0", 0.0);

    // Teste com números decimais
    testaExpressao("3.5 2.5 +", "3.5+2.5", 6.0);
    testaExpressao("10.5 2.5 /", "10.5/2.5", 4.2);
    testaExpressao("0.1 0.2 +", "0.1+0.2", 0.3);

    // Teste com potência
    testaExpressao("2 3 ^", "2^3", 8.0);
    testaExpressao("5 2 ^", "5^2", 25.0);
    testaExpressao("2 0 ^", "2^0", 1.0);

    // Teste com todas as funções trigonométricas
    testaExpressao("0 sen", "sen(0)", 0.0);
    testaExpressao("90 sen", "sen(90)", 1.0);
    testaExpressao("0 cos", "cos(0)", 1.0);
    testaExpressao("90 cos", "cos(90)", 0.0);
    testaExpressao("45 tg", "tg(45)", 1.0);

    // Teste com logaritmo
    testaExpressao("1 log", "log(1)", 0.0);
    testaExpressao("100 log", "log(100)", 2.0);
    testaExpressao("1000 log", "log(1000)", 3.0);

    // Teste com raiz quadrada
    testaExpressao("0 raiz", "raiz(0)", 0.0);
    testaExpressao("1 raiz", "raiz(1)", 1.0);
    testaExpressao("25 raiz", "raiz(25)", 5.0);

    // Teste com expressões complexas
    testaExpressao("2 3 ^ 4 5 ^ +", "2^3+4^5", 8.0 + 1024.0);
    testaExpressao("10 2 / 3 + 4 *", "(10/2+3)*4", 32.0);
    testaExpressao("5 3 + 2 * 4 -", "(5+3)*2-4", 12.0);

    // Teste com funções aninhadas
    testaExpressao("30 sen 2 ^ 30 cos 2 ^ +", "sen(30)^2+cos(30)^2", 
                   pow(sin(30.0 * M_PI / 180.0), 2) + pow(cos(30.0 * M_PI / 180.0), 2));
    testaExpressao("16 raiz 4 +", "raiz(16)+4", 8.0);
    testaExpressao("100 log 2 ^", "(log100)^2", 4.0);

    // Teste com múltiplas operações
    testaExpressao("1 2 + 3 + 4 +", "1+2+3+4", 10.0);
    testaExpressao("2 2 * 2 * 2 *", "2*2*2*2", 16.0);
    testaExpressao("10 2 / 2 /", "10/2/2", 2.5);

    // Teste com módulo
    testaExpressao("15 4 %", "15%4", 3.0);
    testaExpressao("20 6 %", "20%6", 2.0);
    testaExpressao("7 3 %", "7%3", 1.0);

    printf("\n========================================\n");
    printf("  TESTES DE ERRO (devem retornar NULL ou 0)\n");
    printf("========================================\n");

    // Teste com expressão vazia
    char *resultado = getFormaInFixa("");
    float valor = getValorPosFixa("");
    printf("\nTeste erro 1 - Expressão vazia:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    // Teste com operador sem operandos suficientes
    resultado = getFormaInFixa("5 +");
    valor = getValorPosFixa("5 +");
    printf("\nTeste erro 2 - Operador sem operandos suficientes:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    // Teste com função sem operando
    resultado = getFormaInFixa("sen");
    valor = getValorPosFixa("sen");
    printf("\nTeste erro 3 - Função sem operando:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    // Teste com token inválido
    resultado = getFormaInFixa("5 xyz +");
    valor = getValorPosFixa("5 xyz +");
    printf("\nTeste erro 4 - Token inválido:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    // Teste com muitos operandos (pilha não vazia no final)
    resultado = getFormaInFixa("5 3 2 +");
    valor = getValorPosFixa("5 3 2 +");
    printf("\nTeste erro 5 - Muitos operandos:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    // Teste com apenas números (sem operadores)
    resultado = getFormaInFixa("5 3");
    valor = getValorPosFixa("5 3");
    printf("\nTeste erro 6 - Apenas números:\n");
    printf("Infixa: %s (esperado: NULL)\n", resultado ? resultado : "NULL");
    printf("Valor: %.6f (esperado: 0.0)\n", valor);
    if (resultado == NULL && valor == 0.0) { 

        printf("✓ CORRETO\n");

    }
    else { 

        printf("✗ INCORRETO\n");

    }

    printf("\n========================================\n");
    printf("  TESTES CONCLUÍDOS\n");
    printf("========================================\n");

    return 0;

}

