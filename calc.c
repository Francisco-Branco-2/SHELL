#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define epsilon 1.0e-16

void
calc (char *value1, char *op, char *value2)
{
  float num1 = atof (value1);	// Converte para float
  float num2 = atof (value2);	

  //numeros minusculos muito proximos de 0
    if(fabs(num1) < epsilon)
        num1=0;

    if(fabs(num2) < epsilon)
        num2=0;

  // verifica o operador
  if (strcmp (op, "+") == 0)
    {
      printf ("%.2f %s %.2f = %.2f\n", num1, op, num2, num1 + num2);
    }
  else if (strcmp (op, "-") == 0)
    {
      printf ("%.2f %s %.2f = %.2f\n", num1, op, num2, num1 - num2);
    }
  else if (strcmp (op, "*") == 0 || strcmp (op, "x") == 0)
    {
      printf ("%.2f %s %.2f = %.2f\n", num1, op, num2, num1 * num2);
    }
  else if (strcmp (op, "/") == 0)
    {
      if (num2 == 0)
	{
	  perror("Erro: Divisão por zero não é permitida.\n");
	}
      else
	{
	  printf ("%.2f %s %.2f = %.2f\n", num1, op, num2, num1 / num2);
	}
    }
  else if (strcmp (op, "^") == 0)
    {
      printf ("%.2f %s %.2f = %.2f\n", num1, op, num2, pow (num1, num2));
    }
  else
    {
      perror("Erro: Operador inválido. Use +, -, *, /, x ou ^.\n");
    }
}

void bits(char *op1, char *op, char *op2) {
    // Validação de argumentos em caso do op1 ser ~
    if (strcmp(op1 ,"~")==0) {
        unsigned short neg=~((unsigned short) (atoi(op)));
        printf("Resultado bits ~%u = %u\n", (unsigned short) (atoi(op)) , neg);
        return;
    }

    unsigned short num1 = (op1 != NULL) ? (unsigned short)atoi(op1) : 0;
    unsigned short num2 = (op2 != NULL) ? (unsigned short)atoi(op2) : 0;

    // Verificar operação de bit a ser realizada
    if (strcmp(op, "&") == 0) {
        printf("Resultado bits %u & %u = %u\n", num1, num2, num1 & num2);
    }
    else if (strcmp(op, "^") == 0) {
        printf("Resultado bits %u ^ %u = %u\n", num1, num2, num1 ^ num2);
    }
    else if (strcmp(op, "|") == 0) {
        printf("Resultado bits %u | %u = %u\n", num1, num2, num1 | num2);
    }

    else if (strcmp(op, "<<") == 0) {
        // Operação de deslocamento à esquerda
        printf("Resultado bits %u << %u = %u\n", num1, num2, num1 << num2);
    }
    else if (strcmp(op, ">>") == 0) {
        // Operação de deslocamento à direita
        printf("Resultado bits %u >> %u = %u\n", num1, num2, num1 >> num2);
    }
    else {
        perror("Erro: Operador desconhecido. Operadores possíveis: &, ^, |, ~, >>, <<\n");
    }
    return;
}
