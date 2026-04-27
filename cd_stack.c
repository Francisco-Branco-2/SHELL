#include "shell.h"

#define DEPTH 100 // Número máximo de pastas que a pilha pode guardar

char dir_stack[DEPTH][PATH_MAX];  // Array que guarda o caminho das pastas (histórico)
int stack_top = -1; // Indica qual é o topo da pilha (-1 significa que está vazia)

// Função para adicionar uma nova pasta à pilha
void push_dir(const char *dir)
{
    if (stack_top < DEPTH - 1)  // Verifica se ainda há espaço na pilha
    {
        stack_top++; // Sobe a posição do topo
        strncpy(dir_stack[stack_top], dir, PATH_MAX);  // Copia o caminho da pasta para a pilha
    }
    else
    {
        printf(RED "Erro: A pilha de diretórios está cheia!\n" RESET);
    }
}

// Função para retirar e devolver a última pasta da pilha
char *pop_dir()
{
    if (stack_top >= 0)  // Verifica se a pilha tem pelo menos um item
    {
        return dir_stack[stack_top--]; // Devolve a pasta atual e desce a posição do topo
    }
    else
    {
        printf(YELLOW "Aviso: Não há pastas anteriores no histórico.\n" RESET);
        return NULL;
    }
}
