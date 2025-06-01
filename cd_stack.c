#include "shell.h"

#define DEPTH 100 // numero maximo de diretorias a serem guardadas

char dir_stack[DEPTH][PATH_MAX];  //array 2d de strings (cada linha é uma diretoria)
int stack_top = -1; // -1 indica stack vazia

void push_dir(const char *dir) //mandar diret
{
    if (stack_top < DEPTH - 1)  //ha espaco na pilha?
    {
        stack_top++; //sobe o topo
        strncpy(dir_stack[stack_top], dir, PATH_MAX);  //copia o caminho
    }
    else
    {
        printf("Erro: stack de diretorias cheia!\n");
    }
}

char *pop_dir()
{
    if (stack_top >= 0)  //ha alguma coisa na pilha
    {
        return dir_stack[stack_top--]; //se ha devolve a stack e desce o topo
    }
    else
    {
        printf("Sem diretoria anterior.\n");
        return NULL;
    }
}
