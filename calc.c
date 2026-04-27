#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <ctype.h>

// Códigos para colocar cores no terminal (para as mensagens ficarem mais bonitas)
#define COLOR_RESET   "\x1b[0m"
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_CYAN    "\x1b[36m"

#define epsilon 1.0e-16 // Um número muito pequeno usado para ignorar erros de arredondamento

// Opções da calculadora que o utilizador pode ligar ou desligar
static int verbose_mode = 0; // Se 1, mostra mais detalhes sobre as operações
static int color_output = 1; // Se 1, usa cores no terminal
static int quiet_mode = 0;   // Se 1, mostra apenas o resultado final sem texto extra

// Tenta converter texto (string) num número com casas decimais (double) com segurança
static int parse_double(const char *str, double *result)
{
  if (str == NULL || strlen(str) == 0)
    return 0; // Se a string estiver vazia, falha logo
  
  char *endptr;
  errno = 0; // Limpa erros antigos antes de tentar converter
  *result = strtod(str, &endptr);
  
  // Verifica se o número era demasiado grande ou pequeno para caber na variável
  if (errno == ERANGE)
  {
    if (verbose_mode)
      fprintf(stderr, COLOR_RED "ERRO: O número '%s' é demasiado grande ou pequeno para a calculadora.\n" COLOR_RESET, str);
    return 0;
  }
  
  // Verifica se o utilizador escreveu letras depois do número (ex: "123abc")
  if (*endptr != '\0' && !isspace(*endptr))
  {
    if (verbose_mode)
      fprintf(stderr, COLOR_RED "ERRO: Letras ou símbolos inválidos encontrados em '%s' (na parte '%s').\n" COLOR_RESET, str, endptr);
    return 0;
  }
  
  return 1; // Sucesso na conversão
}

// Ajusta pequenos erros de arredondamento, arredondando para zero se o número for minúsculo
static double normalize(double num)
{
  if (fabs(num) < epsilon)
    return 0.0;
  return num;
}

// Mostra o resultado da conta de forma limpa
static void print_result(double result)
{
  // Se o número for inteiro (ex: 5.0), mostra sem casas decimais (5)
  if (fabs(result - round(result)) < epsilon)
    printf("%.0f", result);
  else
    printf("%.6g", result);  // O 'g' corta zeros desnecessários no fim
}

// Mostra a operação completa (ex: "5 + 3 = 8") com cores, se aplicável
static void print_operation_info(double num1, const char *op, double num2, double result)
{
  if (quiet_mode) {
    print_result(result); // Se for o modo silencioso, mostra só o número e pronto
    printf("\n");
    return;
  }
  
  if (color_output)
    printf(COLOR_CYAN "Operação Aritmética: " COLOR_RESET);
  
  printf("%.6g %s %.6g = ", num1, op, num2);
  
  if (color_output)
    printf(COLOR_GREEN);
  
  print_result(result); // Mostra o resultado a verde
  
  if (color_output)
    printf(COLOR_RESET); // Volta à cor normal
  
  printf("\n");
  
  // Se o modo detalhado (verbose) estiver ativo, mostra mais uma linha de informação
  if (verbose_mode)
  {
    printf("  [Operação executada: %s | Modo: %s]\n", op, quiet_mode ? "silencioso" : "regular");
  }
}

// Mostra as instruções de como usar a calculadora
void print_calc_help()
{
  printf(COLOR_BLUE "=== CALCULADORA ARITMÉTICA (calc) ===" COLOR_RESET "\n");
  printf("Como usar: calc [número1] [operador] [número2]\n\n");
  printf("Operadores suportados:\n");
  printf("  %-6s - Somar\n", "+");
  printf("  %-6s - Subtrair\n", "-");
  printf("  %-6s - Multiplicar (também aceita a letra 'x')\n", "*");
  printf("  %-6s - Dividir\n", "/");
  printf("  %-6s - Resto da divisão\n", "%");
  printf("  %-6s - Elevar à potência\n", "^");
  printf("  %-6s - Raiz quadrada\n", "sqrt");
  printf("\nExemplos:\n");
  printf("  calc 10 + 5      → 15\n");
  printf("  calc 20 / 4      → 5\n");
  printf("  calc 2 ^ 10      → 1024\n");
  printf("\nOpções extra:\n");
  printf("  calc --help      - Mostra esta ajuda\n");
  printf("  calc --quiet     - Mostra apenas o resultado final (esconde texto extra)\n");
  printf("  calc --verbose   - Mostra mensagens com mais detalhes\n");
  printf("  calc --no-color  - Desativa as cores\n");
}

// A função principal da calculadora que faz as contas normais
void calc(char *value1, char *op, char *value2)
{
  // Volta aos valores de origem sempre que corremos um novo comando
  verbose_mode = 0;
  color_output = 1;
  quiet_mode = 0;
  
  // Verifica se o primeiro argumento é uma daquelas opções extra (começa por '-')
  if (value1 && value1[0] == '-')
  {
    if (strcmp(value1, "--help") == 0 || strcmp(value1, "-h") == 0)
    {
      print_calc_help();
      return;
    }
    else if (strcmp(value1, "--quiet") == 0)
    {
      quiet_mode = 1;
      return;
    }
    else if (strcmp(value1, "--verbose") == 0)
    {
      verbose_mode = 1;
      printf(COLOR_YELLOW "Modo Detalhado (VERBOSE) ativado.\n" COLOR_RESET);
      return;
    }
    else if (strcmp(value1, "--no-color") == 0)
    {
      color_output = 0;
      printf("Cores desativadas.\n");
      return;
    }
  }
  
  // Confirma que recebemos os 3 pedaços (número, símbolo, número)
  if (value1 == NULL || op == NULL || value2 == NULL)
  {
    fprintf(stderr, COLOR_RED "Erro: Faltam números ou o operador para fazer a conta.\n" COLOR_RESET);
    fprintf(stderr, "Experimente: calc --help\n");
    return;
  }
  
  double num1, num2;
  
  // Tenta ler os dois números
  if (!parse_double(value1, &num1))
  {
    fprintf(stderr, COLOR_RED "Erro: O primeiro valor ('%s') não é um número válido.\n" COLOR_RESET, value1);
    return;
  }
  
  if (!parse_double(value2, &num2))
  {
    fprintf(stderr, COLOR_RED "Erro: O segundo valor ('%s') não é um número válido.\n" COLOR_RESET, value2);
    return;
  }
  
  // Limpa pequenos erros nas casas decimais
  num1 = normalize(num1);
  num2 = normalize(num2);
  
  double result = 0.0;
  int valid_op = 1; // Vamos usar isto para saber se a operação correu bem
  
  // Faz a conta correspondente ao sinal pedido
  if (strcmp(op, "+") == 0)
  {
    result = num1 + num2;
  }
  else if (strcmp(op, "-") == 0)
  {
    result = num1 - num2;
  }
  else if (strcmp(op, "*") == 0 || strcmp(op, "x") == 0)
  {
    result = num1 * num2;
  }
  else if (strcmp(op, "/") == 0)
  {
    if (fabs(num2) < epsilon) // Não podemos dividir por zero
    {
      fprintf(stderr, COLOR_RED "Erro: Não é possível dividir um número por zero.\n" COLOR_RESET);
      return;
    }
    result = num1 / num2;
  }
  else if (strcmp(op, "%") == 0)
  {
    if (fabs(num2) < epsilon)
    {
      fprintf(stderr, COLOR_RED "Erro: Não é possível calcular o resto de uma divisão por zero.\n" COLOR_RESET);
      return;
    }
    result = fmod(num1, num2); 
  }
  else if (strcmp(op, "^") == 0)
  {
    // Avisa se o número for ficar gigantesco
    if (num1 != 0 && num2 > 100)
    {
      fprintf(stderr, COLOR_RED "AVISO: O número final pode ser demasiado grande para o sistema.\n" COLOR_RESET);
    }
    result = pow(num1, num2);
  }
  else if (strcmp(op, "sqrt") == 0)
  {
    if (num1 < 0)
    {
      fprintf(stderr, COLOR_RED "Erro: A calculadora não faz raízes quadradas de números negativos.\n" COLOR_RESET);
      return;
    }
    result = sqrt(num1);
  }
  else
  {
    valid_op = 0; // Sinal desconhecido
    fprintf(stderr, COLOR_RED "Erro: Operador ('%s') desconhecido.\n" COLOR_RESET, op);
    fprintf(stderr, "Operadores aceites: +, -, *, x, /, %%, ^, sqrt\n");
    fprintf(stderr, "Experimente: calc --help\n");
    return;
  }
  
  // Se correu tudo bem, mostra o resultado no ecrã
  if (valid_op)
  {
    print_operation_info(num1, op, num2, result);
  }
}

// Mostra as instruções para a calculadora de bits
void print_bits_help()
{
  printf(COLOR_BLUE "=== CALCULADORA DE BITS (bits) ===" COLOR_RESET "\n");
  printf("Como usar: bits [número1] [operador] [número2]\n");
  printf("           bits ~ [número]\n\n");
  printf("Operadores aceites:\n");
  printf("  %-6s - AND (Devolve 1 apenas se os dois bits forem 1)\n", "&");
  printf("  %-6s - OR (Devolve 1 se pelo menos um dos bits for 1)\n", "|");
  printf("  %-6s - XOR (Devolve 1 se os bits forem diferentes)\n", "^");
  printf("  %-6s - Empurrar os bits para a esquerda (Left Shift)\n", "<<");
  printf("  %-6s - Empurrar os bits para a direita (Right Shift)\n", ">>");
  printf("  %-6s - NOT (Inverte os bits: 0 vira 1, 1 vira 0)\n", "~");
  printf("\nExemplos:\n");
  printf("  bits 5 & 3          → 1 (101 & 011 = 001)\n");
  printf("  bits 5 | 3          → 7 (101 | 011 = 111)\n");
  printf("  bits 8 << 2         → 32 (1000 << 2 = 100000)\n");
  printf("  bits ~ 5            → Inverte todos os bits do número 5\n");
  printf("\nOpções extra:");
  printf("  bits --help         - Mostra esta ajuda\n");
  printf("  bits --display      - Formato mais avançado de apresentação\n");
}

// Tenta converter texto num número inteiro muito grande e sempre positivo (unsigned long)
static int parse_ul(const char *str, unsigned long *result)
{
  if (str == NULL || strlen(str) == 0)
    return 0; 
  
  char *endptr;
  errno = 0;
  *result = strtoul(str, &endptr, 10);  // O 10 indica que estamos a usar a base decimal (números normais)
  
  // Se o número for demasiado grande
  if (errno == ERANGE)
  {
    if (verbose_mode)
      fprintf(stderr, COLOR_RED "Erro: O número '%s' é demasiado grande.\n" COLOR_RESET, str);
    return 0;
  }
  
  // Se contiver letras (ex: "45abc")
  if (*endptr != '\0' && !isspace(*endptr))
  {
    if (verbose_mode)
      fprintf(stderr, COLOR_RED "Erro: Letras ou símbolos inválidos encontrados em '%s'.\n" COLOR_RESET, str);
    return 0;
  }
  
  return 1;
}

// Código que permite mostrar a operação em mais detalhe (comentado a pedido)
/*
static void print_bitwise_result(const char *description, unsigned long value)
{
  if (quiet_mode) {
    printf("%lu\n", value);
    return;
  }
  
  if (color_output)
    printf(COLOR_CYAN "%s" COLOR_RESET " | ", description);
  else
    printf("%s | ", description);
  
  printf("Extensão decimal: ");
  
  if (color_output)
    printf(COLOR_GREEN "%lu" COLOR_RESET, value);
  else
    printf("%lu", value);
  
  printf(" | Hexadecimal restrito: 0x%lX | Octal padronizado: 0%lo\n", value, value);
}
*/

// A função principal que lida com os operadores binários (&, |, ^, <<, >>, ~)
void bits(char *op1, char *op, char *op2)
{
  // Reinicia as configurações para o modo normal
  verbose_mode = 0;
  color_output = 1;
  quiet_mode = 0;
  
  // Se pedirem o menu de ajuda
  if (op1 && (strcmp(op1, "--help") == 0 || strcmp(op1, "-h") == 0))
  {
    print_bits_help();
    return;
  }
  
  // Faltam argumentos (ex: escreveram apenas "bits 5")
  if (op1 == NULL || op == NULL)
  {
    fprintf(stderr, COLOR_RED "Erro: Faltam informações para calcular. São necessários os números e o operador.\n" COLOR_RESET);
    fprintf(stderr, "Experimente: bits --help\n");
    return;
  }
  
  unsigned long num1, num2;
  
  // Trata do operador especial '~' (que inverte os bits e só precisa de um número)
  if (strcmp(op1, "~") == 0)
  {
    if (!parse_ul(op, &num1))
    {
      fprintf(stderr, COLOR_RED "Erro: Não é possível usar o operador ~ em '%s'.\n" COLOR_RESET, op);
      return;
    }
    
    unsigned long result = ~num1; // Inverte os bits
    
    if (!quiet_mode)
    {
      if (color_output)
        printf(COLOR_CYAN "Operação Lógica: " COLOR_RESET);
      printf("~%lu = %lu\n", num1, result);
    }
    else
    {
      printf("%lu\n", result);
    }
    
    return;
  }
  
  // Lê os dois números
  if (!parse_ul(op1, &num1))
  {
    fprintf(stderr, COLOR_RED "Erro: O primeiro número '%s' não é válido.\n" COLOR_RESET, op1);
    return;
  }
  
  if (!parse_ul(op2, &num2))
  {
    fprintf(stderr, COLOR_RED "Erro: O segundo número '%s' não é válido.\n" COLOR_RESET, op2);
    return;
  }
  
  unsigned long result = 0;
  int valid_op = 1;
  
  // Faz a operação correspondente
  if (strcmp(op, "&") == 0)
  {
    result = num1 & num2;
    if (!quiet_mode)
      printf("%lu & %lu = %lu\n", num1, num2, result);
    else
      printf("%lu\n", result);
  }
  else if (strcmp(op, "|") == 0)
  {
    result = num1 | num2;
    if (!quiet_mode)
      printf("%lu | %lu = %lu\n", num1, num2, result);
    else
      printf("%lu\n", result);
  }
  else if (strcmp(op, "^") == 0)
  {
    result = num1 ^ num2;
    if (!quiet_mode)
      printf("%lu ^ %lu = %lu\n", num1, num2, result);
    else
      printf("%lu\n", result);
  }
  else if (strcmp(op, "<<") == 0)
  {
    // Previne que se empurre os bits demasiadas vezes (o máximo costuma ser 63 posições)
    if (num2 > 63)
    {
      fprintf(stderr, COLOR_RED "Erro: Não é possível empurrar os bits mais de 63 posições.\n" COLOR_RESET);
      return;
    }
    result = num1 << num2;
    if (!quiet_mode)
      printf("%lu << %lu = %lu\n", num1, num2, result);
    else
      printf("%lu\n", result);
  }
  else if (strcmp(op, ">>") == 0)
  {
    if (num2 > 63)
    {
      fprintf(stderr, COLOR_RED "Erro: Não é possível empurrar os bits mais de 63 posições.\n" COLOR_RESET);
      return;
    }
    result = num1 >> num2;
    if (!quiet_mode)
      printf("%lu >> %lu = %lu\n", num1, num2, result);
    else
      printf("%lu\n", result);
  }
  else
  {
    valid_op = 0;
    fprintf(stderr, COLOR_RED "Erro: Operador desconhecido ('%s')\n" COLOR_RESET, op);
    fprintf(stderr, "Operadores de bits aceites: &, |, ^, <<, >>, ~\n");
    fprintf(stderr, "Experimente: bits --help\n");
    return;
  }
  
  if (valid_op && verbose_mode)
  {
    printf("  [Operação usada: %s]\n", op);
  }
}

// === Funções para ver o interior dos números (Bits e Bytes) ===
typedef unsigned long tipo;
// Máscara que serve para ler apenas o primeiro bit à esquerda num sistema de 64-bits
tipo mask = 0x8000000000000000UL;  

// Escreve os zeros e uns do número no ecrã
void printBits(tipo numero, tipo mascara)
{
  while (mascara > 0)
  {
    // Se o bit naquela posição for um 0, escreve 0. Senão escreve 1.
    if (0 == (numero & mascara))
      putchar('0');
    else
      putchar('1');
    mascara = mascara >> 1; // Passa para o bit seguinte (à direita)
  }
}

// Escreve os bits de um número e dá um "enter" (quebra de linha) no final
void printBitsLn(tipo numero, tipo mascara)
{
  printBits(numero, mascara);
  putchar('\n');
}

// Mostra uma tabela completa das operações lógicas com binários (displayBitOps)
void displayBitOps(char* um, char* dois)
{
  unsigned long op_um, op_dois;
  
  // Tenta ler os dois números
  if (!parse_ul(um, &op_um))
  {
    fprintf(stderr, COLOR_RED "Erro com o primeiro número ('%s'). Verifique se é válido.\n" COLOR_RESET, um);
    return;
  }
  
  if (!parse_ul(dois, &op_dois))
  {
    fprintf(stderr, COLOR_RED "Erro com o segundo número ('%s'). Verifique se é válido.\n" COLOR_RESET, dois);
    return;
  }
  
  printf("\n");
  if (color_output)
    printf(COLOR_BLUE);
  
  // O cabeçalho da tabela
  printf("%-15s | %-20s | %-10s | %-8s | %-8s\n", "Nome", "Binário (Bits)", "Decimal", "Octal", "Hexadecimal");
  
  if (color_output)
    printf(COLOR_RESET);
  
  // A linha de separação da tabela
  printf("%-15s-+-%-20s-+-%-10s-+-%-8s-+-%-8s\n", "---------------", "--------------------", "----------", "--------", "--------");
  
  // O primeiro número original
  printf("%-15s | ", "Primeiro N.");
  printBits(op_um, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_um, op_um, op_um);
  
  // O segundo número original
  printf("%-15s | ", "Segundo N.");
  printBits(op_dois, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_dois, op_dois, op_dois);
  
  printf("\n");
  
  // Operador AND (&)
  printf("%-15s | ", "Operador (&)");
  printBits(op_um & op_dois, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_um & op_dois, op_um & op_dois, op_um & op_dois);
  
  // Operador OR (|)
  printf("%-15s | ", "Operador (|)");
  printBits(op_um | op_dois, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_um | op_dois, op_um | op_dois, op_um | op_dois);
  
  // Operador XOR (^)
  printf("%-15s | ", "Operador (^)");
  printBits(op_um ^ op_dois, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_um ^ op_dois, op_um ^ op_dois, op_um ^ op_dois);
  
  // Operador AND NOT (&~)
  printf("%-15s | ", "Negação (&~)");
  printBits(op_um & ~op_dois, mask);
  printf(" | %10lu | %6lo | %6lX\n", op_um & ~op_dois, op_um & ~op_dois, op_um & ~op_dois);
  
  printf("\n");
}
