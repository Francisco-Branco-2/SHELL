#include "shell.h"

// Verifica se o ficheiro é uma imagem JPEG/JPG
int isjpg(int fileDescriptor)
{
    /* O ficheiro já tem de estar aberto para usarmos esta função */
    unsigned char b[4]; // Array para guardar os primeiros 4 bytes do ficheiro
    
    // Lê os primeiros 4 bytes do ficheiro
    int n = read(fileDescriptor, b, 4);
    if (n < 4) {
        printf(YELLOW "Aviso: o ficheiro é demasiado pequeno para podermos verificar.\n" RESET);
        return 0; // Devolve 0 porque não é válido
    }
    
    // Volta a colocar a posição de leitura no início do ficheiro
    lseek(fileDescriptor, 0, SEEK_SET); 

    // Verifica as "assinaturas" típicas dos ficheiros JPG/JPEG
    // Os bytes costumam ser: FF D8 FF e depois E0, E1, E2 ou E8.
    if (b[0] == 0xff && b[1] == 0xd8 && b[2] == 0xff && 
       (b[3] == 0xe0 || b[3] == 0xe1 || b[3] == 0xe2 || b[3] == 0xe8)) {
        printf(GREEN "O ficheiro é uma imagem JPEG válida.\n" RESET);
        return 1;
    }
    
    printf(RED "O ficheiro não é um JPEG válido.\n" RESET);
    return 0;
}