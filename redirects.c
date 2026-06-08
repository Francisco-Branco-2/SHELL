#include "shell.h"

// Trata dos redirecionamentos de entrada e saída (como >, <, >>, 2>)
// Retorna a nova quantidade de argumentos depois de remover os símbolos de redirecionamento, ou -1 em caso de erro
int redirects(int numargs, char *args[])
{
    int i = 0;
    while (i < numargs - 1)
    {
        int fd = -1;
        int fdold = -1;
        int is_redirect = 0; // Indica se encontrámos algum símbolo de redirecionamento (0 = não, 1 = sim)

        /* 'ENTRADA' é o alias em português para '<' (Exercício de Conhecimento) */
        if (strcmp(args[i], "<") == 0 || strcmp(args[i], "ENTRADA") == 0)
        {
            fd = open(args[i + 1], O_RDONLY);
            if (fd < 0) { perror("Erro ao abrir ficheiro de entrada"); return -1; }
            fdold = STDIN_FILENO;
            is_redirect = 1;
        }
        /* 'SAIDA' é o alias em português para '>' (Exercício de Conhecimento) */
        else if (strcmp(args[i], ">") == 0 || strcmp(args[i], "SAIDA") == 0)
        {
            fd = creat(args[i + 1], FILE_MODE);
            if (fd < 0) { perror("Erro ao criar ficheiro de saída"); return -1; }
            fdold = STDOUT_FILENO;
            is_redirect = 1;
        }
        else if (strcmp(args[i], ">>") == 0)
        {
            // Adiciona o resultado do comando ao final do ficheiro (Append)
            fd = open(args[i + 1], O_CREAT | O_APPEND | O_WRONLY, FILE_MODE);
            if (fd < 0) { perror("Erro ao abrir ficheiro de saída (>>)"); return -1; }
            fdold = STDOUT_FILENO;
            is_redirect = 1;
        }
        else if (strcmp(args[i], "2>") == 0)
        {
            // Redireciona apenas os erros para um ficheiro (Standard Error)
            fd = creat(args[i + 1], FILE_MODE);
            if (fd < 0) { perror("Erro ao criar ficheiro de erros (2>)"); return -1; }
            fdold = STDERR_FILENO;
            is_redirect = 1;
        }

        if (is_redirect)
        {
            // Substitui a entrada/saída original por este novo ficheiro
            dup2(fd, fdold);
            close(fd);

            // Remove o símbolo de redirecionamento e o nome do ficheiro dos argumentos
            for (int j = i; j < numargs - 2; j++)
            {
                args[j] = args[j + 2];
            }
            numargs -= 2; // Atualiza a quantidade de argumentos
            args[numargs] = NULL; // O último tem de ser sempre NULL
        }
        else
        {
            i++;
        }
    }
    return numargs;
}

