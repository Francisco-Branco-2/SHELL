#include "shell.h"

//closes fdold, duplicates fd on top of fdold and closes fd
//annulls pointer to redirect symbol returns the number of arguments-two
//pre condition numargs >=3
int dupandclose(int fd, int fdold, int numargs, char *args[]){
    if (fd < 0 || fdold < 0){ //Da ficha anterior - verificação melhor
    perror("Invalid fds"); // !fd_is_valid(fd) || !fd_is_valid(fdold)
    exit(1); /*indicar um erro*/
    }
    dup2(fd, fdold);
    close(fd);
    args[numargs-2] = NULL;
    return ( numargs-2 );
}

int redirects(int numargs, char *args[]) {
    int fd;

    // Passo 1: Tratar do redirect do 2> (stderr)
    if (numargs >= 3 && strcmp(args[numargs - 2], "2>") == 0) {
        fd = creat(args[numargs - 1], FILE_MODE);
        numargs = dupandclose(fd, STDERR_FILENO, numargs, args);
    }

    // Passo 2a: Tratar do redirect do >
    if (numargs >= 3 && strcmp(args[numargs - 2], ">") == 0) {
        fd = creat(args[numargs - 1], FILE_MODE); // sobrescreve
        numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
    }

    // Passo 2b: Tratar do redirect do >>
    else if (numargs >= 3 && strcmp(args[numargs - 2], ">>") == 0) {
        fd = open(args[numargs - 1], O_CREAT | O_WRONLY | O_APPEND, FILE_MODE);
        numargs = dupandclose(fd, STDOUT_FILENO, numargs, args);
    }

    // Passo 3: Tratar do redirect do < (input)
    if (numargs >= 3 && strcmp(args[numargs - 2], "<") == 0) {
        fd = open(args[numargs - 1], O_RDONLY);
        numargs = dupandclose(fd, STDIN_FILENO, numargs, args);
    }

    return numargs; // devolver nº de argumentos a passar para exec(…)
}