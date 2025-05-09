#include "shell.h"

// Verifica se o descritor de ficheiro é válido
int fd_is_valid(int fd) {
    return fcntl(fd, F_GETFD) != -1 || errno != EBADF;
}

// Abre um ficheiro para leitura e mostra o descritor
void openfile(char *nome) {
    int fd = open(nome, O_RDONLY);
    if (fd >= 0)
        printf("Aberto %s para operações de leitura com descritor fd %d\n", nome, fd);
    else
        perror("open");
}

// Fecha um descritor de ficheiro
void closefd(int fd) {
    if (close(fd) < 0)
        perror("close");
    else
        printf("%d fechado com sucesso\n", fd);
}

// Lê nbytes de um ficheiro e imprime em ASCII e hexadecimal
void readfile(int fd, int nbytes) {
    unsigned char *buf = malloc(nbytes);
    if (!buf) {
        perror("malloc");
        return;
    }
    ssize_t lidos = read(fd, buf, nbytes);
    if (lidos < 0) {
        perror("read");
        free(buf);
        return;
    }
    printf("ASCII: ");
    for (ssize_t i = 0; i < lidos; i++)
        printf("%c", (buf[i] >= 32 && buf[i] <= 126) ? buf[i] : '.');
    printf("\nHEX:   ");
    for (ssize_t i = 0; i < lidos; i++)
        printf("%02x ", buf[i]);
    printf("\n");
    free(buf);
}

// Mostra informações sobre o stdout e descritores abertos
void fileinfo() {
    printf("stdout FILE*: %s\n", (stdout != NULL) ? "ABERTO" : "NULL");
    int fd_stdout = fileno(stdout);
    printf("stdout file descriptor: %d\n", fd_stdout);

    struct rlimit rl;
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0)
        printf("Max open files: %ld\n", rl.rlim_cur);
    else
        perror("getrlimit");

    int abertos = 0;
    printf("Descritores abertos: ");
    for (int fd = 0; fd < (int)rl.rlim_cur; fd++) {
        if (fd_is_valid(fd)) {
            printf("%d ", fd);
            abertos++;
        }
    }
    printf("\nTotal de descritores abertos: %d\n", abertos);
}