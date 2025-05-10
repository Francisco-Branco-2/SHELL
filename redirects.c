#include "shell.h"

// closes fdold, duplicates fd on top of fdold and closes fd
// annulls pointer to redirect symbol returns the number of arguments-two
// pre condition numargs >=3
int dupandclose(int fd, int fdold, int numargs, char *args[])
{
    if (fd < 0 || fdold < 0)
    {                          // Da ficha anterior - verificação melhor
        perror("Invalid fds"); // !fd_is_valid(fd) || !fd_is_valid(fdold)
        exit(1);               /*indicar um erro*/
    }
    dup2(fd, fdold);
    close(fd);
    args[numargs - 2] = NULL;
    return (numargs - 2);
}

int redirects(int numargs, char *args[])
{
    // 1. Redirecionamento de erro: 2>
    if (numargs >= 3 && strcmp(args[numargs - 2], "2>") == 0)
    {
        int fd = creat(args[numargs - 1], FILE_MODE);
        numargs = dupandclose(fd, STDERR_FILENO, numargs, args);
    }

    // 2. Redirecionamento de saída: > (truncar) e >> (append)
    if (numargs >= 3)
    {
        if (strcmp(args[numargs - 2], ">") == 0)
        {
            int fd = creat(args[numargs - 1], FILE_MODE);
            numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
        }
        else if (strcmp(args[numargs - 2], ">>") == 0)
        {
            int fd = open(args[numargs - 1], O_CREAT | O_APPEND | O_WRONLY, FILE_MODE);
            numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
        }
    }

    // 3. Redirecionamento de entrada: <
    if (numargs >= 3 && strcmp(args[numargs - 2], "<") == 0)
    {
        int fd = open(args[numargs - 1], O_RDONLY);
        numargs = dupandclose(fd, STDIN_FILENO, numargs, args);
    }

    return numargs;
}
