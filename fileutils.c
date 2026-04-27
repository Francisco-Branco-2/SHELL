#include "shell.h"

// Verifica qual dos dois ficheiros é maior
void maiorTamanho(char *fic1, char *fic2)
{
    struct stat st1, st2; // Estruturas que vão guardar a informação de cada ficheiro
    
    // Tenta obter informações do primeiro ficheiro; se falhar, mostra erro e sai
    if (stat(fic1, &st1) != 0)
    {
        perror(fic1);
        return;
    }
    // Faz o mesmo para o segundo ficheiro
    if (stat(fic2, &st2) != 0)
    {
        perror(fic2);
        return;
    }

    // Compara o tamanho (st_size) dos dois ficheiros
    if (st1.st_size > st2.st_size)
    {
        printf(GREEN "Maior: %s (%.2f KB)\n" RESET, fic1, st1.st_size / 1024.0);
    }
    else if (st2.st_size > st1.st_size)
    {
        printf(GREEN "Maior: %s (%.2f KB)\n" RESET, fic2, st2.st_size / 1024.0);
    }
    else
    {
        printf(YELLOW "Ambos os ficheiros têm o mesmo tamanho (%.2f KB)\n" RESET, st1.st_size / 1024.0);
    }
}

// Dá permissão para executar um ficheiro (tal como fazer 'chmod u+x')
void setx(char *fic)
{
    struct stat st;
    if (stat(fic, &st) != 0)
    {
        perror(fic);
        return;
    }
    
    // Junta a permissão de execução (S_IXUSR) às permissões que o ficheiro já tem
    mode_t novoModo = st.st_mode | S_IXUSR;
    
    // Altera as permissões do ficheiro
    if (chmod(fic, novoModo) != 0)
    {
        perror("Erro ao tentar mudar as permissões");
    }
    else
    {
        printf(GREEN "Permissão de execução dada a: %s\n" RESET, fic);
    }
}

// Tira a permissão de leitura a um ficheiro (tal como fazer 'chmod u-r')
void removerl(char *fic)
{
    struct stat st;
    if (stat(fic, &st) != 0)
    {
        perror(fic);
        return;
    }
    
    // Tira a permissão de leitura (S_IRUSR) das permissões que o ficheiro já tem
    mode_t novoModo = st.st_mode & ~S_IRUSR;
    
    if (chmod(fic, novoModo) != 0)
    {
        perror("Erro ao tentar mudar as permissões");
    }
    else
    {
        printf(GREEN "Permissão de leitura retirada de: %s\n" RESET, fic);
    }
}

// Mostra o que está dentro de uma pasta (como o comando 'ls -l')
void listar(char *pasta) {
    // Se o utilizador não disser que pasta quer ver, mostramos a atual (".")
    if (pasta == NULL)
        pasta = ".";

    // Tenta abrir a pasta
    DIR *dir = opendir(pasta);
    if (!dir) {
        perror(pasta);
        return;
    }

    struct dirent *entry;
    struct stat st;
    char caminho[PATH_MAX];

    printf(CYAN "%-30s %-12s %-10s %-24s\n" RESET, "Nome", "ID Interno", "Tamanho", "Última Modificação");
    
    // Passa por todos os ficheiros ou pastas lá dentro
    while ((entry = readdir(dir)) != NULL) {
        snprintf(caminho, sizeof(caminho), "%s/%s", pasta, entry->d_name);
        if (stat(caminho, &st) == 0) {
            char *modtime = ctime(&st.st_mtime);
            if (modtime) {
                modtime[strcspn(modtime, "\n")] = 0; // Tira o '\n' que vem por defeito
            }
            printf("%-30s %-12lu %-10ld %-24s\n",
                   entry->d_name,
                   (unsigned long)entry->d_ino,
                   (long)st.st_size,
                   modtime ? modtime : "Desconhecido");
        }
    }
    // No fim, fecha a pasta
    closedir(dir);
}