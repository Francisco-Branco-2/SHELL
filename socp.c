#include "shell.h"

void ioCopy(int IN, int OUT) {
    char buffer[4096]; // cria um buffer de 4KB
    ssize_t lidos; // quantos bytes a read() leu

    while ((lidos = read(IN, buffer, sizeof(buffer))) > 0) { // enquanto conseguir ler
        if (write(OUT, buffer, lidos) != lidos) { // escreve o que leu
            perror("Erro a escrever no destino"); // erro
            exit(1);
        }
    }
    if (lidos < 0) { // se a read() deu erro
        perror("Erro a ler do ficheiro origem");
        exit(1);
    }
}

void socp(char *fonte, char *destino) {
    int fd_fonte, fd_destino;

    // abrir o ficheiro fonte para ler
    fd_fonte = open(fonte, O_RDONLY);
    if (fd_fonte < 0) { // erro
        perror(fonte); // diz o que se passou
        exit(1);
    }

    // abrir o ficheiro destino para escrever (cria se não existir, apaga se já existe)
    fd_destino = open(destino, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_destino < 0) { // erro a abrir o destino
        perror(destino); 
        close(fd_fonte); // fecha o ficheiro fonte antes de sair
        exit(1);
    }

    // copia
    ioCopy(fd_fonte, fd_destino);

    // no fim fecha
    close(fd_fonte);
    close(fd_destino);
}
