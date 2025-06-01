#include "shell.h"

void maiorTamanho(char *fic1, char *fic2)
{
    struct stat st1, st2; // definida em <sys/types.h>
    if (stat(fic1, &st1) != 0)
    {
        perror(fic1);
        return;
    }
    if (stat(fic2, &st2) != 0)
    {
        perror(fic2);
        return;
    }

    if (st1.st_size > st2.st_size)
    {
        printf("Maior: %s (%.2f KB)\n", fic1, st1.st_size / 1024.0);
    }
    else if (st2.st_size > st1.st_size)
    {
        printf("Maior: %s (%.2f KB)\n", fic2, st2.st_size / 1024.0);
    }
    else
    {
        printf("Os ficheiros têm o mesmo tamanho (%.2f KB)\n", st1.st_size / 1024.0);
    }
}

void setx(char *fic)
{
    struct stat st;
    if (stat(fic, &st) != 0)
    {
        perror(fic);
        return;
    }
    mode_t novoModo = st.st_mode | S_IXUSR;
    if (chmod(fic, novoModo) != 0)
    {
        perror("chmod");
    }
    else
    {
        printf("Permissão de execução atribuída ao dono em %s\n", fic);
    }
}

void removerl(char *fic)
{
    struct stat st;
    if (stat(fic, &st) != 0)
    {
        perror(fic);
        return;
    }
    mode_t novoModo = st.st_mode & ~S_IRUSR;
    if (chmod(fic, novoModo) != 0)
    {
        perror("chmod");
    }
    else
    {
        printf(" %s\n", fic);
    }
}

void listar(char *pasta) {
    if (pasta == NULL)
        pasta = ".";

    DIR *dir = opendir(pasta);
    if (!dir) {
        perror(pasta);
        return;
    }

    struct dirent *entry;
    struct stat st;
    char caminho[PATH_MAX];

    printf("%-30s %-12s %-10s %-24s\n", "Nome", "Inode", "Tamanho", "Última Modificação");
    while ((entry = readdir(dir)) != NULL) {
        snprintf(caminho, sizeof(caminho), "%s/%s", pasta, entry->d_name);
        if (stat(caminho, &st) == 0) {
            char *modtime = ctime(&st.st_mtime);
            if (modtime) {
                modtime[strcspn(modtime, "\n")] = 0; // remove o \n do final
            }
            printf("%-30s %-12lu %-10ld %-24s\n",
                   entry->d_name,
                   (unsigned long)entry->d_ino,
                   (long)st.st_size,
                   modtime ? modtime : "N/A");
        }
    }
    closedir(dir);
}