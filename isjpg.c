#include "shell.h"

/* Verifica se o ficheiro aberto em fileDescriptor é um JPEG.
   Critério (conforme enunciado):
     - início: bytes 0-2 == FF D8 FF  (marcador SOI + início de segmento)
     - fim:    últimos 2 bytes == FF D9  (marcador EOI, End of Image) */
int isjpg(int fileDescriptor)
{
    unsigned char inicio[3];

    /* 1. Lê os primeiros 3 bytes e verifica o marcador de início */
    if (read(fileDescriptor, inicio, 3) < 3) {
        printf(YELLOW "Aviso: ficheiro demasiado pequeno para verificar.\n" RESET);
        lseek(fileDescriptor, 0, SEEK_SET);
        return 0;
    }

    if (!(inicio[0] == 0xff && inicio[1] == 0xd8 && inicio[2] == 0xff)) {
        printf(RED "O ficheiro não é um JPEG válido (marcador de início incorreto).\n" RESET);
        lseek(fileDescriptor, 0, SEEK_SET);
        return 0;
    }

    /* 2. Salta para os últimos 2 bytes e verifica o marcador de fim FF D9 (EOI) */
    unsigned char fim[2];
    if (lseek(fileDescriptor, -2, SEEK_END) < 0 ||
        read(fileDescriptor, fim, 2) < 2     ||
        !(fim[0] == 0xff && fim[1] == 0xd9)) {
        printf(RED "O ficheiro não é um JPEG válido (marcador de fim FF D9 ausente).\n" RESET);
        lseek(fileDescriptor, 0, SEEK_SET);
        return 0;
    }

    printf(GREEN "O ficheiro é uma imagem JPEG válida.\n" RESET);
    lseek(fileDescriptor, 0, SEEK_SET);
    return 1;
}