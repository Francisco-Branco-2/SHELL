#include "shell.h"

/* Copia os dados de IN para OUT em blocos de 4 KB com I/O de baixo nível.
   Devolve 0 em caso de sucesso ou -1 em caso de erro (sem chamar exit). */
int ioCopy(int IN, int OUT) {
    char buffer[4096];
    ssize_t lidos;

    while ((lidos = read(IN, buffer, sizeof(buffer))) > 0) {
        if (write(OUT, buffer, lidos) != lidos) {
            perror("Erro ao escrever no ficheiro de destino");
            return -1;
        }
    }
    if (lidos < 0) {
        perror("Erro ao ler do ficheiro de origem");
        return -1;
    }
    return 0;
}

/* Copia o ficheiro 'fonte' para 'destino' usando open/read/write/close.
   Usa return em vez de exit para não matar a shell quando chamado como builtin. */
void socp(char *fonte, char *destino) {
    int fd_fonte = open(fonte, O_RDONLY);
    if (fd_fonte < 0) {
        perror(fonte);
        return;
    }

    int fd_destino = open(destino, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_destino < 0) {
        perror(destino);
        close(fd_fonte);
        return;
    }

    ioCopy(fd_fonte, fd_destino);
    close(fd_fonte);
    close(fd_destino);
}
