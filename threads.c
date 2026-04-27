#include "shell.h"
#define MAX 100
#define STR_SIZE 256

// Função que espera um certo tempo e depois mostra um aviso
void aviso(char *mesg, int tempo)
{
    // Conta o tempo (em segundos) até chegar a zero
    while (tempo > 0)
    {
        sleep(1);
        tempo--;
    }
    // Mostra o aviso no ecrã
    fprintf(stderr, YELLOW "Aviso: %s\n" RESET, mesg);
}

// Função que a thread vai usar para correr o aviso sem bloquear o resto do programa
void *avisowrapper(void *args)
{
    aviso_t *ptr = (aviso_t *)args; // Converte a estrutura de dados para podermos ler a mensagem e o tempo
    aviso(ptr->msg, ptr->tempo); // Chama a função que faz o aviso
    free(ptr); // Liberta a memória usada para passar os dados
    return NULL;
}

// Função que a thread vai usar para copiar um ficheiro sem bloquear a consola
void *socp_wrapper(void *args)
{
    copiar_t *ptr = (copiar_t *)args; // Converte os dados (ficheiro de origem e ficheiro de destino)
    socp(ptr->fonte, ptr->destino); // Chama a função que faz a cópia
    free(ptr); // Liberta a memória usada para passar os dados
    return NULL;
}

// Guarda o dia, a hora e o nome do ficheiro que foi copiado
void infocopias(const char *fileName)
{
    char strings[MAX][STR_SIZE]; // Array para guardar as linhas de texto
    int k = 0;    
    char t[130];        
    time_t tempoAtual; // Variável para guardar o momento atual
    
    time(&tempoAtual); // Vai buscar a data e hora do sistema
    char *diaHora = ctime(&tempoAtual); // Converte para texto
    
    strncpy(t, diaHora, sizeof(t) - 1); // Copia o texto para a nossa variável de forma segura
    t[sizeof(t) - 1] = '\0'; // Garante que a string termina corretamente
    
    if ('\n' == t[strlen(t) - 1])
        t[strlen(t) - 1] = '\0'; // Remove o parágrafo extra que o ctime coloca no fim
        
    // Junta a data/hora e o nome do ficheiro numa frase e guarda no array
    snprintf(strings[k++ % MAX], STR_SIZE, "%s %s", t, fileName);
}