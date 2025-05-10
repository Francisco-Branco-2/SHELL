
#include "shell.h"

int parse(char *ptrLinha, char **args)
{
    int cont = 0;
    while (*ptrLinha != '\0') {  //'0' é fim da string
        while (isspace((unsigned char)*ptrLinha))
            ptrLinha++;

        if (*ptrLinha == '\0')
            break;

        args[cont++] = ptrLinha;

        while (*ptrLinha && !isspace((unsigned char)*ptrLinha))
            ptrLinha++;

        if (*ptrLinha)
            *ptrLinha++ = '\0'; // termina o argumento
    }

    args[cont] = NULL; // termina o array de argumentos
    return cont;
}


/* ex: ls -l /home
fica: args[0]-> ls
      args[1]-> -l
      args[2]-> /home
      args[3]-> NULL
*/