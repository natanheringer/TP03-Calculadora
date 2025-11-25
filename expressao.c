#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "expressao.h"

#define MAX_PILHA 256
#define PI 3.14159265358979323846

// Pilha para números (float)
typedef struct {
    float dados[MAX_PILHA];
    int topo;
} PilhaFloat;

// Pilha para strings (subexpressões)
typedef struct {
    char* dados[MAX_PILHA];
    int topo;
} PilhaString;

// Inicializa pilha de floats
void initPilhaFloat(PilhaFloat *p) { 

    p->topo = -1;

}

// Empilha float
int pushFloat(PilhaFloat *p, float valor) { 

    if (p->topo >= MAX_PILHA - 1) { 

        return 0;

    }
    
    p->topo++;
    p->dados[p->topo] = valor;
    return 1;

}

// Desempilha float
int popFloat(PilhaFloat *p, float *valor) { 

    if (p->topo < 0) { 

        return 0;

    }
    
    *valor = p->dados[p->topo];
    p->topo--;
    return 1;

}

// Inicializa pilha de strings
void initPilhaString(PilhaString *p) { 

    p->topo = -1;

}

// Empilha string (cria cópia)
int pushString(PilhaString *p, const char *str) { 

    if (p->topo >= MAX_PILHA - 1) { 

        return 0;

    }
    
    p->topo++;
    p->dados[p->topo] = (char*)malloc(strlen(str) + 1);
    
    if (p->dados[p->topo] == NULL) { 

        p->topo--;
        return 0;

    }
    
    strcpy(p->dados[p->topo], str);
    return 1;

}

// Desempilha string
int popString(PilhaString *p, char **str) { 

    if (p->topo < 0) { 

        return 0;

    }
    
    *str = p->dados[p->topo];
    p->topo--;
    return 1;

}

// Libera memória da pilha de strings
void liberaPilhaString(PilhaString *p) { 

    while (p->topo >= 0) { 

        free(p->dados[p->topo]);
        p->topo--;

    }

}

// Verifica se é operador binário
int ehOperadorBinario(const char *token) { 

    return (strlen(token) == 1 && strchr("+-*/%^", token[0]) != NULL);

}

// Verifica se é função unária
int ehFuncaoUnaria(const char *token) { 

    return (strcmp(token, "raiz") == 0 || strcmp(token, "sen") == 0 || 
            strcmp(token, "cos") == 0 || strcmp(token, "tg") == 0 || 
            strcmp(token, "log") == 0);

}

// Aplica operador binário
float aplicaOperadorBinario(char op, float a, float b) { 

    switch (op) { 

        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            return a / b;
        case '%':
            return fmod(a, b);
        case '^':
            return pow(a, b);
        default:
            return 0;

    }

}

// Aplica função unária
float aplicaFuncaoUnaria(const char *funcao, float valor) { 

    if (strcmp(funcao, "raiz") == 0) { 

        return sqrt(valor);

    }
    
    if (strcmp(funcao, "sen") == 0) { 

        return sin(valor * PI / 180.0);

    }
    
    if (strcmp(funcao, "cos") == 0) { 

        return cos(valor * PI / 180.0);

    }
    
    if (strcmp(funcao, "tg") == 0) { 

        return tan(valor * PI / 180.0);

    }
    
    if (strcmp(funcao, "log") == 0) { 

        return log10(valor);

    }
    
    return 0;

}

// Obtém próximo token da string
int proximoToken(const char *str, int *pos, char *token) { 

    int i = *pos;
    int j = 0;

    // Pula espaços
    while (str[i] == ' ' || str[i] == '\t') { 

        i++;

    }
    
    if (str[i] == '\0') { 

        return 0;

    }

    // Se é operador de um caractere
    if (strchr("+-*/%^", str[i]) != NULL) { 

        token[j++] = str[i++];
        token[j] = '\0';
        *pos = i;
        return 1;

    }

    // Lê palavra (número ou função)
    while (str[i] != '\0' && str[i] != ' ' && str[i] != '\t' && 
           strchr("+-*/%^", str[i]) == NULL) { 

        token[j++] = str[i++];

    }
    
    token[j] = '\0';
    *pos = i;
    return 1;

}

// Calcula valor da expressão pós-fixa
float getValorPosFixa(char *StrPosFixa) { 

    PilhaFloat pilha;
    char token[64];
    int pos = 0;
    float num, op1, op2, resultado;

    initPilhaFloat(&pilha);

    while (proximoToken(StrPosFixa, &pos, token)) { 

        // Tenta converter para número
        if (sscanf(token, "%f", &num) == 1) { 

            pushFloat(&pilha, num);

        } else if (ehOperadorBinario(token)) { 

            if (!popFloat(&pilha, &op2) || !popFloat(&pilha, &op1)) { 

                return 0;

            }

            resultado = aplicaOperadorBinario(token[0], op1, op2);
            pushFloat(&pilha, resultado);

        }

        else if (ehFuncaoUnaria(token)) { 

            if (!popFloat(&pilha, &op1)) { 

                return 0;

            }
            resultado = aplicaFuncaoUnaria(token, op1);
            pushFloat(&pilha, resultado);

        }
        else { 

            return 0;

        }

    }

    if (!popFloat(&pilha, &resultado) || pilha.topo >= 0) { 

        return 0;

    }

    return resultado;

}

// Verifica se expressão é um número simples
int ehNumeroSimples(const char *expr) { 

    int i = 0;
    int temPonto = 0;

    if (expr[0] == '\0') { 

        return 0;

    }

    // Verifica se é número (com ou sem ponto decimal)
    while (expr[i] != '\0') { 

        if (isdigit(expr[i])) { 

            i++;
            continue;

        }

        if (expr[i] == '.' && !temPonto) { 

            temPonto = 1;
            i++;
            continue;

        }
        return 0;

    }

    return 1;

}

// Obtém precedência do operador (maior número = maior precedência)
int precedencia(char op) { 

    if (op == '+' || op == '-') { 

        return 1;

    }

    if (op == '*' || op == '/' || op == '%') { 

        return 2;

    }

    if (op == '^') { 

        return 3;

    }
    return 0;

}

// Encontra o operador de menor precedência no nível mais externo
int encontraOperadorMenorPrecedencia(const char *expr) { 

    int i;
    int dentroParenteses = 0;
    int menorPrec = 999;

    for (i = 0; expr[i] != '\0'; i++) { 

        if (expr[i] == '(') { 

            dentroParenteses++;
            continue;

        }

        if (expr[i] == ')') { 

            dentroParenteses--;
            continue;

        }

        // Se está dentro de parênteses, ignora
        if (dentroParenteses > 0) { 

            continue;

        }

        // Verifica se é operador
        if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || 
            expr[i] == '/' || expr[i] == '%' || expr[i] == '^') { 

            int prec = precedencia(expr[i]);
            if (prec < menorPrec) { 

                menorPrec = prec;

            }

        }

    }

    return menorPrec;

}

// Verifica se expressão precisa parênteses quando usada como operando de op
int precisaParenteses(const char *expr, char op) { 

    // Se é número simples, não precisa
    if (ehNumeroSimples(expr)) { 

        return 0;

    }

    int precOp = precedencia(op);
    int menorPrecExpr = encontraOperadorMenorPrecedencia(expr);

    // Se não encontrou operador (pode ser função), verifica se é função
    if (menorPrecExpr == 999) { 

        // Se é função unária, não precisa parênteses externos
        if (strstr(expr, "(") != NULL) { 

            return 0;

        }
        return 0;

    }

    // Precisa parênteses se a precedência do operador mais fraco em expr é menor que op
    if (menorPrecExpr < precOp) { 

        return 1;

    }

    // Para + e -, precisa parênteses se expr contém operadores de mesma precedência
    if (op == '+' || op == '-') { 

        // Se expr tem + ou - (mesma precedência), precisa parênteses
        if (menorPrecExpr == 1) { 

            return 1;

        }

        // Se expr contém parênteses E operadores binários (não é só função), precisa parênteses
        if (strchr(expr, '(') != NULL && menorPrecExpr < 999) { 

            return 1;

        }

    }

    return 0;

}

// Cria string para operador binário na forma infixa
char* criaExpressaoBinaria(char op, const char *a, const char *b) { 

    char *resultado;
    int precisaParentesesA = 0, precisaParentesesB = 0;
    int lenA = strlen(a), lenB = strlen(b);
    int tam = lenA + lenB + 3 + 1; // a + b + operador + '\0'

    // Verifica se precisa parênteses usando a função precisaParenteses
    if (precisaParenteses(a, op)) { 

        precisaParentesesA = 1;
        tam += 2;

    }
    
    if (precisaParenteses(b, op)) { 

        precisaParentesesB = 1;
        tam += 2;

    }

    resultado = (char*)malloc(tam);
    
    if (resultado == NULL) { 

        return NULL;

    }

    resultado[0] = '\0';
    
    if (precisaParentesesA) { 

        strcat(resultado, "(");
        strcat(resultado, a);
        strcat(resultado, ")");

    }
    else { 

        strcat(resultado, a);

    }

    char opStr[2] = {op, '\0'};
    strcat(resultado, opStr);

    if (precisaParentesesB) { 

        strcat(resultado, "(");
        strcat(resultado, b);
        strcat(resultado, ")");

    }
    else { 

        strcat(resultado, b);

    }

    return resultado;

}

// Cria string para função unária na forma infixa
char* criaExpressaoUnaria(const char *funcao, const char *operando) { 

    char *resultado;
    int tam = strlen(funcao) + strlen(operando) + 3; // funcao(operando) + '\0'

    resultado = (char*)malloc(tam);
    if (resultado == NULL) { 

        return NULL;

    }

    sprintf(resultado, "%s(%s)", funcao, operando);
    return resultado;

}

// Converte expressão pós-fixa para infixa
char * getFormaInFixa(char *Str) { 

    PilhaString pilha;
    char token[64];
    int pos = 0;
    char *op1, *op2, *resultado, *temp;

    initPilhaString(&pilha);

    while (proximoToken(Str, &pos, token)) { 

        // Tenta converter para número
        float num;
        if (sscanf(token, "%f", &num) == 1) { 

            // Converte número para string
            temp = (char*)malloc(32);
            
            if (temp == NULL) { 

                liberaPilhaString(&pilha);
                return NULL;

            }
            
            sprintf(temp, "%g", num);
            pushString(&pilha, temp);
            free(temp);

        }
        else if (ehOperadorBinario(token)) { 

            if (!popString(&pilha, &op2) || !popString(&pilha, &op1)) { 

                liberaPilhaString(&pilha);
                return NULL;

            }
            
            resultado = criaExpressaoBinaria(token[0], op1, op2);
            
            if (resultado == NULL) { 

                free(op1);
                free(op2);
                liberaPilhaString(&pilha);
                return NULL;

            }

            pushString(&pilha, resultado);
            free(op1);
            free(op2);
            free(resultado);

        }
        else if (ehFuncaoUnaria(token)) { 

            if (!popString(&pilha, &op1)) { 

                liberaPilhaString(&pilha);
                return NULL;

            }
            
            resultado = criaExpressaoUnaria(token, op1);
            
            if (resultado == NULL) { 

                free(op1);
                liberaPilhaString(&pilha);
                return NULL;

            }
            
            pushString(&pilha, resultado);
            free(op1);
            free(resultado);

        }
        else { 

            liberaPilhaString(&pilha);
            return NULL;

        }

    }

    if (!popString(&pilha, &resultado) || pilha.topo >= 0) { 

        liberaPilhaString(&pilha);
        return NULL;

    }

    liberaPilhaString(&pilha);
    return resultado;

}

