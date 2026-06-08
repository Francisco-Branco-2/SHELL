#include "shell.h"

// Separa a linha de comandos em vários argumentos (palavras)
// Guarda o resultado no array 'args' e devolve a quantidade de argumentos
int parse(char *ptrLinha, char **args)
{
    static char buf[1024];
    int j = 0;
    
    /* Pré-processamento: adicionar espaços à volta dos metacarateres
       (|, <, >, &, >>, <<, 2>) para que o tokenizador os separe bem. */
    for (int i = 0; ptrLinha[i] != '\0' && j < 1000; i++) {
        if (ptrLinha[i] == '>' && ptrLinha[i+1] == '>') {
            buf[j++] = ' '; buf[j++] = '>'; buf[j++] = '>'; buf[j++] = ' ';
            i++;
        } else if (ptrLinha[i] == '<' && ptrLinha[i+1] == '<') {
            /* << é usado em 'bits' como left-shift; trata como token único */
            buf[j++] = ' '; buf[j++] = '<'; buf[j++] = '<'; buf[j++] = ' ';
            i++;
        } else if (ptrLinha[i] == '2' && ptrLinha[i+1] == '>') {
            buf[j++] = ' '; buf[j++] = '2'; buf[j++] = '>'; buf[j++] = ' ';
            i++;
        } else if (ptrLinha[i] == '|' || ptrLinha[i] == '<' || ptrLinha[i] == '>' || ptrLinha[i] == '&') {
            buf[j++] = ' '; buf[j++] = ptrLinha[i]; buf[j++] = ' ';
        } else {
            buf[j++] = ptrLinha[i];
        }
    }
    buf[j] = '\0';

    int cont = 0;
    char *p = buf;
    
    // Continua a ler até chegar ao fim da string (o caráter '\0' marca o fim)
    while (*p != '\0') {
        // Ignora os espaços em branco iniciais
        while (isspace((unsigned char)*p))
            p++;

        // Se a string acabar depois dos espaços, para a função
        if (*p == '\0')
            break;

        // Guarda a posição onde a palavra (argumento) começa
        args[cont++] = p;

        // Avança até ao fim dessa palavra (até encontrar o próximo espaço)
        while (*p && !isspace((unsigned char)*p))
            p++;

        // Troca o espaço em branco por um '\0' para separar a palavra do resto
        if (*p)
            *p++ = '\0';
    }

    // Coloca NULL na última posição para indicar que os argumentos acabaram (necessário para o execvp)
    args[cont] = NULL;
    
    // Devolve o número de argumentos encontrados
    return cont;
}

/* 
 * Exemplo de como a função funciona:
 * Linha original: "ls -l /home"
 * Como fica no array args:
 * args[0] -> "ls"
 * args[1] -> "-l"
 * args[2] -> "/home"
 * args[3] -> NULL
 */