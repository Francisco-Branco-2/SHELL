#include "shell.h"

// Cria um ficheiro binário ('ints.bin') cheio de números aleatórios
void cria_ints(void) {
    srand(getpid()); // Prepara o gerador de números aleatórios usando o ID do programa
    int vetor[100], inicio = rand() % 1000;
    
    // Preenche o array com 100 números seguidos
    for (int i = 0; i < 100; i++) 
        vetor[i] = inicio + i;
        
    int fd = creat("ints.bin", FILE_MODE);
    if (fd < 0) {
        perror("Erro ao criar o ficheiro ints.bin");
        return;
    }
    write(fd, vetor, 100 * sizeof(int)); // Escreve os números no ficheiro
    close(fd);
    printf(GREEN "Ficheiro ints.bin criado com sucesso.\n" RESET);
}

// Lida com a criação de processos em segundo plano (NG) ou primeiro plano (NE)
// NG: O programa principal não fica à espera (background)
// NE: O programa principal espera que a tarefa acabe (foreground)
void servidor_ng_ne(int numargs, char **args) {
    if (numargs < 3) {
        printf(RED "Comando incompleto." RESET YELLOW " Uso correto: %s A B [ficheiro]\n" RESET, args[0]);
        return;
    }
    
    int a = atoi(args[1]);
    int b = atoi(args[2]);
    if (a < 0 || b > 99 || a > b) {
        printf(RED "Erro nos limites: A e B têm de estar entre 0 e 99, e A não pode ser maior que B.\n" RESET);
        return;
    }

    // Cria um novo processo (processo filho)
    int pid = fork();
    if (pid == 0) {
        // --- Estamos no Processo Filho ---
        int fd = open("ints.bin", O_RDONLY);
        if (fd < 0) {
            perror("Erro ao abrir o ficheiro ints.bin");
            exit(1);
        }
        
        int size = b - a + 1; // Quantos números vamos ler
        int buffer[100];
        
        // Salta diretamente para a posição do número A no ficheiro
        lseek(fd, a * sizeof(int), SEEK_SET);
        read(fd, buffer, size * sizeof(int)); // Lê os números que precisamos
        close(fd);

        if (numargs >= 4) {
            // Se o utilizador pediu, guardamos o resultado num ficheiro de texto
            int out = creat(args[3], FILE_MODE);
            if (out < 0) {
                perror("Erro ao criar o ficheiro de saída");
                exit(1);
            }
            for (int i = 0; i < size; i++) {
                char str[32];
                sprintf(str, "%d\n", buffer[i]);
                write(out, str, strlen(str)); // Escreve linha a linha
            }
            close(out);
        } else {
            // Se não, mostramos o resultado no ecrã
            for (int i = 0; i < size; i++) {
                printf("%d\n", buffer[i]);
            }
        }
        exit(0); // O processo filho termina o seu trabalho aqui
    } else if (pid > 0) {
        // --- Estamos no Processo Pai (A Shell Principal) ---
        if (strcmp(args[0], "NE") == 0) {
            waitpid(pid, NULL, 0); // Fica bloqueado à espera que o filho termine
        }
        // Se for "NG", ele simplesmente ignora o 'waitpid' e continua a funcionar
    } else {
        perror("Erro crítico ao criar o novo processo (fork)");
    }
}
