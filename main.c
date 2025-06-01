#include "shell.h"

char prompt[100];

int main()
{
    int len;
    char *linha;    /* um comando */
    char *args[64]; /* com um maximo de 64 argumentos */

    strcpy(prompt, "SOSHELL:|> ");
    while (1)
    {
        linha = readline(prompt);
        if (linha == NULL) // lê o input
        {
            printf("\n");
            exit(0);
        }
        len = strlen(linha);
        if (len == 0)
        {
            free(linha);
            continue; /* linha é apenas \n */
        }

        if (linha[len - 1] == '\n')
            linha[len - 1] = '\0';

        add_history(linha); /* adiciona ao histórico */

        int numargs = parse(linha, args);
        if (numargs == 0 || args[0] == NULL)
        {
            free(linha);
            continue; // ignora linha vazia ou comando inválido
        }

        if (!builtin(args, numargs)) // se não é um comando que ja conhece (return 0)
            execute(numargs, args);  /* executa o comando */

        free(linha);
    }
    return 0;
}

int builtin(char **args, int numargs)
{
    if (numargs == 0 || args[0] == NULL) // verificacao rapida se ha algum argumento
        return 0;

    /* Toda a funcionalidade embutida deverá devolver 1*/
    if (strcmp(args[0], "sair") == 0)
    {
        exit(0);
        return 1; /* funcionalidade embutida */
    }
    if (strncmp(args[0], "42", 2) == 0)
    {
        printf("42 is the answer to life the universe and everything\n");
        printf("https://pt.wikipedia.org/wiki/The_Hitchhiker's_Guide_to_the_Galaxy\n");
        return 1; /* funcionalidade embutida */
    }

    /*Obter informacao da shell*/
    if (0 == strcmp(args[0], "obterinfo"))
    {
        printf("SO Shell 2025 versão 1.0\n");
        return 1; // comando embutido
    }

    /*mudar o prompt*/
    if (strlen(args[0]) > 4 && 0 == strncmp(args[0], "PS1=", 4))
    {
        strcpy(prompt, args[0] + 4); // copia a string do argumento para a variavel prompt
        return 1;                    // comando embutido
    }

    /*info do user*/
    if (0 == strcmp(args[0], "quemsoueu"))
    {
        system("id"); // usa a funcao na shell: "id"
        return 1;     // comando embutido
    }

    if (strcmp(args[0], "cd") == 0)
    {
        char current_dir[PATH_MAX];

        if (getcwd(current_dir, sizeof(current_dir)) == NULL) //
        {
            perror("getcwd");
            return 1;
        }

        // se: cd - volta para a que estava antes
        if (args[1] != NULL && strcmp(args[1], "-") == 0)
        {
            char *prev = pop_dir();
            if (prev && chdir(prev) == 0)
            {
                printf("%s\n", prev);
            }
            else
            {
                perror("cd ..");
            }
            return 1;
        }

        // cd normal
        const char *target = NULL;

        if (args[1] == NULL || strcmp(args[1], "~") == 0 || strcmp(args[1], "$HOME") == 0)
            target = getenv("HOME");
        else
            target = args[1];

        if (chdir(target) < 0)
        {
            perror(target);
        }
        else
        {
            push_dir(current_dir); // guarda o diretório anterior
        }

        return 1;
    }

    // copiar ficheiro (se o destino n existe-> cria)
    if (0 == strcmp(args[0], "socp"))
    {
        if (args[1] != NULL && args[2] != NULL)
            socp(args[1], args[2]);
        else
            printf("Sintaxe Incorreta:\nUsage: socp [fonte] [destino]\n");
        return 1; // comando embutido
    }

    // calculadora
    if (0 == strcmp(args[0], "calc"))
    {
        if (numargs == 4)
            calc(args[1], args[2], args[3]);
        else
            printf("Sintaxe incorreta:\n Usage: calc [valor1] [operador] [valor2]\n");

        return 1; // comando embutido
    }

    // calculadora de bits
    if (0 == strcmp(args[0], "bits")) {
        if (numargs == 4) {
            bits(args[1], args[2], args[3]);
        } else if (numargs == 3 && strcmp(args[1], "~") == 0) {
            bits(args[1], args[2], NULL); // valor, "~", NULL
        } else {
            printf("Sintaxe incorreta:\nUsage: bits [valor1] [operador] [valor2] ou bits ~ [valor]\n");
        }
        return 1; // comando embutido
    }

    // tabela de resultados bits
    if (0 == strcmp(args[0], "displayBitOps"))
    {
        if (numargs == 3)
            displayBitOps(args[1], args[2]);
        else
            printf("Sintaxe incorreta:\nUsage: displayBitOps [num1] [num2]\n");
        return 1;
    }

    if (0 == strcmp(args[0], "isjpg"))
    {
        if (args[1] != NULL)
        {
            isjpg(open(args[1], O_RDONLY));
        }
        else
            printf("Sintaxe incorreta:\nUsage: isjpg [ficheiro]");

        return 1;
    }

    if (strcmp(args[0], "isValid") == 0)
    {
        if (NULL != args[1])
        {
            int fd = atoi(args[1]);
            printf("%d %s válido\n", fd, fd_is_valid(fd) ? "é" : "não é");
        }

        return 1;
    }

    if (strcmp(args[0], "closefd") == 0)
    {
        if (numargs == 2)
            closefd(atoi(args[1]));
        else
            printf("Sintaxe incorreta:\nUsage: closefd [fd]\n");
        return 1;
    }

    if (strcmp(args[0], "openfile") == 0)
    {
        if (numargs == 2)
            openfile(args[1]);
        else
            printf("Sintaxe incorreta:\nUsage: openfile [ficheiro]\n");
        return 1;
    }

    if (strcmp(args[0], "read") == 0)
    {
        if (numargs == 3)
            readfile(atoi(args[1]), atoi(args[2]));
        else
            printf("Sintaxe incorreta:\nUsage: read [fd] [nbytes]\n");
        return 1;
    }

    if (strcmp(args[0], "fileinfo") == 0)
    {
        if (numargs == 1)
            fileinfo();
        else
            printf("Sintaxe incorreta:\nUsage: fileinfo\n");
        return 1;
    }

    if (0 == strcmp(args[0], "aviso"))
    {
        if (numargs == 3)
        {
            pthread_t th;
            aviso_t *ptr = (aviso_t *)malloc(sizeof(aviso_t));
            strcpy(ptr->msg, args[1]);
            ptr->tempo = atoi(args[2]);
            pthread_create(&th, NULL, avisowrapper, (void *)ptr);
        }
        else
            printf("Sintaxe incorreta:\nUsage: aviso [mensagem] [segundos]\n");
        return 1;
    }

    if (0 == strcmp(args[0], "socpthread"))
    {
        if (numargs == 3)
        {
            pthread_t th;
            copiar_t *ptr = (copiar_t *)malloc(sizeof(copiar_t));
            strcpy(ptr->fonte, args[1]);
            strcpy(ptr->destino, args[2]);
            pthread_create(&th, NULL, socp_wrapper, (void *)ptr);
        }
        else
            printf("Sintaxe incorreta:\nUsage: socpthread [fonte] [destino]\n");

        return 1;
    }

    if (0 == strcmp(args[0], "infoCopias"))
    {
        infocopias("copias.txt");
        return 1;
    }

    if (0 == strcmp(args[0], "maior"))
    {
        if (numargs == 3)
        {
            maiorTamanho(args[1], args[2]);
        }
        else
            printf("Sintaxe incorreta:\nUsage: maior [ficheiro1] [ficheiro2]\n");

        return 1;
    }

    if (0 == strcmp(args[0], "setx"))
    {
        if (numargs == 2)
        {
            setx(args[1]);
        }
        else
            printf("Sintaxe incorreta:\nUsage: setx []\n");

        return 1;
    }

    if (0 == strcmp(args[0], "removerl"))
    {
        if (numargs == 2)
        {
            removerl(args[1]);
        }
        else
            printf("Sintaxe incorreta:\nUsage: removerl []\n");

        return 1;
    }

    if (0 == strcmp(args[0], "sols"))
    {
         if (numargs == 2)
        {
            listar(args[1]);
        }
        else if (numargs==1)
            listar(".");
        else
            printf("Sintaxe incorreta:\nUsage: listar [diretoria]\n");

        return 1;
    }

    /* IMPORTANTE :
       Devolver 0 para indicar que não existe comando embutido e que
       será executado usando exec() na função execute.c
    */
    return 0;
}
