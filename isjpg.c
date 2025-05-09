#include "shell.h"

int isjpg(int fileDescriptor)
{
    /* ficheiro tem que estar aberto */
    unsigned char b[4];
    int n = read(fileDescriptor, b, 4);
    if (n < 4) {
        printf("Erro: não foi possível ler 4 bytes do ficheiro.\n");
        return 0;
    }
    lseek(fileDescriptor, 0, SEEK_SET); // voltar ao início do ficheiro

    // detectar assinatura JPG
    if (b[0] == 0xff && b[1] == 0xd8 && b[2] == 0xff && (b[3] == 0xe0 || b[3] == 0xe1)) {
        printf("É um ficheiro JPG válido.\n");
        return 1;
    }
    printf("Não é um ficheiro JPG válido.\n");
    return 0;
}