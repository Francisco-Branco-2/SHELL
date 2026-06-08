#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>
#include <sys/wait.h>
#include <math.h>
#include <errno.h>
#include <sys/resource.h>
#include <linux/limits.h> // Necessário para saber o tamanho máximo dos caminhos de ficheiros
#include <readline/readline.h>
#include <reanndline/history.h>
#include <dirent.h>
#include <time.h>

#define FILE_MODE 0666 // Permissões padrão para criar ficheiros (leitura e escrita para todos)

// Cores para o terminal
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"

// Funções para navegar entre as pastas (Histórico do 'cd')
void push_dir(const char *dir);
char *pop_dir();

// Função que separa a linha de comando em palavras
int parse(char *buf, char **args);

// Funções para executar comandos e detetar execução em segundo plano
int ultimo(int *numargs, char **args);
void execute(int numargs, char **args);

// Função que trata dos comandos internos da shell (como 'cd', 'sair', etc.)
int builtin(char **args, int numargs);

// Funções para copiar ficheiros
void socp(char *fonte, char *destino);
int ioCopy(int IN, int OUT);

// Funções para fazer cálculos matemáticos e operações com bits
void calc(char *value1, char *op, char *value2);
void bits(char *op1, char *op, char *op2);
void displayBitOps(char *um, char *dois);

// Função para verificar se um ficheiro é uma imagem JPEG
int isjpg(int fileDescriptor);

// Funções para lidar com descritores de ficheiro (ficheiros abertos)
int fd_is_valid(int fd);
void openfile(char *nome);
void closefd(int fd);
void readfile(int fd, int nbytes);
void fileinfo(void);

// Função para redirecionar o texto para ficheiros (<, >, >>)
int redirects(int numargs, char *args[]);

// Funções que usam Threads (tarefas em paralelo)
typedef struct
{
    char msg[100];
    int tempo;
} aviso_t;

typedef struct
{
    char fonte[100];
    char destino[100];
} copiar_t;

void aviso(char *mesg, int tempo);
void *avisowrapper(void *args);

void *socp_wrapper(void *args);

void infocopias(const char *fileName);

// Funções utilitárias (alterar permissões, listar ficheiros, etc.)
void maiorTamanho(char *fic1, char *fic2);
void setx(char *fic);
void removerl(char *fic);
void listar(char *pasta);

// Funções para criar números aleatórios e interagir num modelo cliente-servidor
void cria_ints(void);
void servidor_ng_ne(int numargs, char **args);

/* Constantes para dizer à shell como deve correr um programa */
#define BG 0 // Background (Corre em segundo plano)
#define FG 1 // Foreground (Espera que o comando termine)
