/*
Instruções para compilar com a biblioteca readline:
sudo apt-get install libreadline-dev
gcc lerlinha.c -o lerlinha -lreadline
*/

#include "shell.h"

// Função para mostrar os comandos que foram executados no histórico
void print_history() {
    HIST_ENTRY **lista = history_list(); // Vai buscar a lista de histórico
    if (lista) {
        // Percorre a lista até encontrar o final
        for (int i = 0; lista[i]; i++) {
            printf("%4d: %s\n", i + history_base, lista[i]->line);
        }
    }
}