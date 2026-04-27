#include "shell.h"

// Verifica se o ID do ficheiro (file descriptor) está realmente aberto e válido
int fd_is_valid(int fd) {
    return fcntl(fd, F_GETFD) != -1 || errno != EBADF;
}

// Tenta abrir um ficheiro para podermos lê-lo mais tarde
void openfile(char *nome) {
    int fd = open(nome, O_RDONLY);
    if (fd >= 0)
        printf(GREEN "Ficheiro %s aberto com sucesso (foi-lhe atribuído o número %d)\n" RESET, nome, fd);
    else
        perror("Erro ao tentar abrir o ficheiro");
}

// Fecha o ficheiro associado ao número fornecido e liberta esse espaço
void closefd(int fd) {
    if (close(fd) < 0)
        perror("Erro ao fechar o ficheiro");
    else
        printf(GREEN "O ficheiro com o número %d foi fechado corretamente\n" RESET, fd);
}

// Lê uma quantidade de bytes de um ficheiro e mostra no ecrã como texto (ASCII) e como código Hexadecimal
void readfile(int fd, int nbytes) {
    unsigned char *buf = malloc(nbytes);
    if (!buf) {
        perror("Sem memória disponível");
        return;
    }
    ssize_t lidos = read(fd, buf, nbytes);
    if (lidos < 0) {
        perror("Erro enquanto tentava ler os dados");
        free(buf);
        return;
    }
    printf(CYAN "Texto normal: " RESET);
    for (ssize_t i = 0; i < lidos; i++)
        // Se a letra não for visível no ecrã, mostramos um ponto (.)
        printf("%c", (buf[i] >= 32 && buf[i] <= 126) ? buf[i] : '.');
    printf(CYAN "\nEm Hexadecimal: " RESET);
    for (ssize_t i = 0; i < lidos; i++)
        printf("%02x ", buf[i]);
    printf("\n");
    free(buf); // Limpa a memória usada
}

// Mostra várias informações e estatísticas sobre os ficheiros que a nossa shell tem abertos neste momento
void fileinfo() {
    printf(CYAN "A saída principal do programa (STDOUT) está %s e usa o número %d\n" RESET, (stdout != NULL) ? "aberta" : "fechada", fileno(stdout));

    struct rlimit rl; // Estrutura que nos diz os limites impostos pelo Linux
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0)
        printf(CYAN "O nosso programa pode abrir até %ld ficheiros ao mesmo tempo\n" RESET, (long)rl.rlim_cur);
    else
        perror("Erro a verificar o limite de ficheiros do programa");

    int abertos = 0;
    printf(CYAN "Números dos ficheiros que estão abertos agora: " RESET);

    // Como tentar ler todos os números do sistema até 1 milhão seria lento, espreitamos logo a pasta onde o Linux guarda esta informação
    DIR *dir = opendir("/proc/self/fd");
    if (dir != NULL) {
        struct dirent *ent;
        int fds[1024];
        int dir_fd = dirfd(dir); // Guarda o número que a própria pasta está a ocupar

        while ((ent = readdir(dir)) != NULL) {
            // Ignora ficheiros ocultos do sistema que não nos interessam
            if (ent->d_name[0] >= '0' && ent->d_name[0] <= '9') {
                int fd = atoi(ent->d_name);
                if (fd != dir_fd) {
                    fds[abertos++] = fd; // Guarda o número na nossa lista
                }
            }
        }
        closedir(dir);

        // Organiza os números dos ficheiros do menor para o maior (para ficar bonito no ecrã)
        for (int i = 0; i < abertos - 1; i++) {
            for (int j = i + 1; j < abertos; j++) {
                if (fds[i] > fds[j]) {
                    int t = fds[i]; fds[i] = fds[j]; fds[j] = t;
                }
            }
        }

        for (int i = 0; i < abertos; i++) {
            printf("%d ", fds[i]);
        }
    } else {
        // Se a pasta secreta do Linux não funcionar, vamos usar a maneira antiga e testar até ao limite máximo
        int limit = rl.rlim_cur > 1024 ? 1024 : rl.rlim_cur;
        for (int fd = 0; fd < limit; fd++) {
            if (fd_is_valid(fd)) {
                printf("%d ", fd);
                abertos++;
            }
        }
    }
    printf(CYAN "\nO programa tem %d ficheiros em uso.\n" RESET, abertos);
}