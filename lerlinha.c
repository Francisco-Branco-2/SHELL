/*
sudo apt-get install libreadline-dev
gcc lerlinha.c -o lerlinha -lreadline
*/
#include "shell.h"

/*
int main() {
    char *input;

    while ((input = readline("prompt ctrl-d or exit to stop: ")) != NULL) {
        if (*input) {
            // Adicionar
            add_history(input);

            // Echo the input
            printf("COMANDO: %s\n", input);
        }
        if (strcmp(input, "exit") == 0) {
            exit(1);
        }
        if (strcmp(input, "history") == 0) {
            print_history();
        }
        free(input); //dont forget me
    }

    printf("\nEOF Exiting.\n");
    return 0;
}*/

void print_history() {
    HIST_ENTRY **lista = history_list();
    if (lista) {
        for (int i = 0; lista[i]; i++) {
            printf("%4d: %s\n", i + history_base, lista[i]->line);
        }
    }
}