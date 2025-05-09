#include "shell.h"
#define MAX 100 // Define MAX as a constant

void aviso(char *mesg, int tempo)
{
    while (tempo > 0)
    {
        sleep(1);
        tempo--;
    }
    fprintf(stderr, "Aviso : %s\n", mesg);
}

void *avisowrapper(void *args)
{
    aviso_t *ptr = (aviso_t *)args;
    aviso(ptr->msg, ptr->tempo);
    free(ptr);
    return NULL;
}

void *socp_wrapper(void *args)
{
    copiar_t *ptr = (copiar_t *)args;
    socp(ptr->fonte, ptr->destino);
    free(ptr);
    return NULL;
}



void infocopias(const char *fileName)
{
    char strings[MAX][130];
    int k = 0;    
    char t[130];        
    time_t tempoAtual;
    time(&tempoAtual);
    char *diaHora = ctime(&tempoAtual);
    strncpy(t, diaHora, sizeof(t) - 1); // Copiar diaHora para t
    t[sizeof(t) - 1] = '\0';
    if ('\n' == t[strlen(t) - 1])
        t[strlen(t) - 1] = '\0'; // Remove o \n inserido pelo ctime
    snprintf(strings[k++ % MAX], sizeof(strings[0]), "%s %s", t, fileName);
}