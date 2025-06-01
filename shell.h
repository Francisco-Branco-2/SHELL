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
#include <linux/limits.h> //para o cd com stack
#include <readline/readline.h>
#include <readline/history.h>
#include <dirent.h>

#define FILE_MODE 0666 // permissões padrão

// cd_stack
void push_dir(const char *dir);
char *pop_dir();

int parse(char *buf, char **args);

// execute.c
int ultimo(int *numargs, char **args);
void execute(int numargs, char **args);

// main.c
int builtin(char **args, int numargs);

// socp
void socp(char *fonte, char *destino);

void ioCopy(int IN, int OUT);

// calc
void calc(char *value1, char *op, char *value2);

void bits(char *op1, char *op, char *op2);

void displayBitOps(char *um, char *dois);

//
int isjpg(int fileDescriptor);

int fd_is_valid(int fd);
void openfile(char *nome);
void closefd(int fd);
void readfile(int fd, int nbytes);
void fileinfo(void);

// redirects.c
int redirects(int numargs, char *args[]);

// threads.c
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

// fileutils
void maiorTamanho(char *fic1, char *fic2);
void setx(char *fic);
void removerl(char *fic);
void listar(char *pasta);

/* constantes que podem tornar uteis*/

#define BG 0
#define FG 1
