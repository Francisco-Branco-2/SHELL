#include "shell.h"

// Função para copiar dados de um ficheiro de origem (IN) para um de destino (OUT)
void ioCopy(int IN, int OUT) {
    char buffer[4096]; // Cria um espaço temporário (buffer) de 4KB para copiar os dados
    ssize_t lidos; // Guarda o número de bytes que foram lidos

    // Continua a ler do ficheiro de origem enquanto houver dados
    while ((lidos = read(IN, buffer, sizeof(buffer))) > 0) {
        // Escreve os dados no destino e verifica se houve algum erro
        if (write(OUT, buffer, lidos) != lidos) {
            perror("Erro ao escrever no ficheiro de destino"); 
            exit(1);
        }
    }
    // Verifica se ocorreu um erro ao ler do ficheiro original
    if (lidos < 0) {
        perror("Erro ao ler do ficheiro de origem");
        exit(1);
    }
}

// Função principal que copia um ficheiro para outro
void socp(char *fonte, char *destino) {
    int fd_fonte, fd_destino;

    // Abre o ficheiro de origem apenas para leitura
    fd_fonte = open(fonte, O_RDONLY);
    if (fd_fonte < 0) { // Se der erro a abrir
        perror(fonte); // Mostra o erro
        exit(1);
    }

    // Abre ou cria o ficheiro de destino. Se já existir, apaga o que estava lá (O_TRUNC)
    fd_destino = open(destino, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_destino < 0) { // Se houver um erro a abrir o destino
        perror(destino); 
        close(fd_fonte); // Fecha a origem antes de terminar o programa
        exit(1);
    }

    // Copia os dados
    ioCopy(fd_fonte, fd_destino);

    // No fim, fecha os dois ficheiros
    close(fd_fonte);
    close(fd_destino);
}
