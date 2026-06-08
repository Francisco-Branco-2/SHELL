#include "shell.h"

char prompt[100]; // Texto que aparece no início de cada linha à espera de comandos (ex: SOSHELL:|>)

int main()
{
    int len;
    char *linha;    /* Onde vamos guardar o comando escrito pelo utilizador */
    char *args[64]; /* Array para guardar as várias palavras do comando (até 64 no máximo) */

    // Preparar o ficheiro onde o histórico vai ser guardado (normalmente ~/.soshell_history)
    char hist_file[PATH_MAX];
    const char *home = getenv("HOME");
    if (home) {
        snprintf(hist_file, sizeof(hist_file), "%s/.soshell_history", home);
    } else {
        strcpy(hist_file, ".soshell_history"); // Alternativa se a pasta HOME não for encontrada
    }
    
    // Carrega o histórico da sessão anterior, se existir
    read_history(hist_file);

    strcpy(prompt, CYAN "SOSHELL:|>" RESET " ");
    
    // Ciclo principal que fica sempre à espera de novos comandos
    while (1)
    {
        // Lê o comando escrito pelo utilizador
        linha = readline(prompt);
        if (linha == NULL) // Se o utilizador fechar o programa (Ctrl-D ou fim de ficheiro)
        {
            printf("\n");
            exit(0);
        }
        
        len = strlen(linha);
        if (len == 0)
        {
            free(linha); // Limpa a memória se o utilizador apenas carregou no Enter sem escrever nada
            continue; 
        }

        // Tira o "enter" (\n) do fim do comando, se houver
        if (linha[len - 1] == '\n')
            linha[len - 1] = '\0';

        add_history(linha); /* Guarda o comando no histórico (para podermos usar as setas do teclado) */
        write_history(hist_file); /* Grava imediatamente no ficheiro para não perdermos o comando se a shell fechar */

        // Divide o comando nas várias palavras (ex: "ls -l" -> ["ls", "-l"])
        int numargs = parse(linha, args);
        if (numargs == 0 || args[0] == NULL)
        {
            free(linha);
            continue; // Se não houver palavras válidas, pede novo comando
        }

        // Verifica primeiro se é um comando interno da nossa shell (ex: sair, cd, etc.)
        if (!builtin(args, numargs)) 
            execute(numargs, args);  /* Se não for interno, tenta executar como um programa do Linux */

        free(linha); // Limpa a memória da linha para não acumular lixo
    }
    return 0;
}

// Função que trata dos comandos que a nossa própria shell sabe executar
int builtin(char **args, int numargs)
{
    // Se não há comando, não faz nada
    if (numargs == 0 || args[0] == NULL) 
        return 0;

    /* A função devolve 1 se conseguir executar um comando interno, e 0 se não conseguir */
    
    // Comando para sair da shell
    if (strcmp(args[0], "sair") == 0)
    {
        exit(0);
        return 1; 
    }
    
    // Comando de brincadeira (easter egg)
    if (strncmp(args[0], "42", 2) == 0)
    {
        printf(MAGENTA "42 é a reposta ao sentido da vida, do universo e de tudo o mais\n" RESET);
        printf(BLUE "https://pt.wikipedia.org/wiki/The_Hitchhiker's_Guide_to_the_Galaxy\n" RESET);
        return 1;
    }

    /* Mostra informações sobre a versão da nossa shell */
    if (0 == strcmp(args[0], "obterinfo"))
    {
        printf(CYAN "SO Shell 2025 versão 1.0\n" RESET);
        return 1; 
    }

    /* Muda o texto que aparece à espera de comandos (o prompt) */
    if (strlen(args[0]) > 4 && 0 == strncmp(args[0], "PS1=", 4))
    {
        strcpy(prompt, args[0] + 4); // Guarda apenas a parte depois do "PS1="
        return 1;                    
    }

    /* Comando para mostrar qual é o utilizador que está a usar o sistema */
    if (0 == strcmp(args[0], "quemsoueu"))
    {
        system("id"); 
        return 1;     
    }

    // Mostra todos os comandos disponíveis na shell
    if (strcmp(args[0], "ajuda") == 0)
    {
        printf(CYAN "\n=== COMANDOS DA SOSHELL ===\n\n" RESET);

        printf(YELLOW "  Navegação e Shell:\n" RESET);
        printf("    %-20s %s\n", "cd [pasta]",       "Muda para outra pasta (cd - volta à anterior)");
        printf("    %-20s %s\n", "sols [pasta]",      "Lista os ficheiros de uma pasta");
        printf("    %-20s %s\n", "sair / EX",         "Sai da shell");
        printf("    %-20s %s\n", "PS1=<texto>",       "Muda o texto do prompt");
        printf("    %-20s %s\n", "limpar",             "Limpa o ecrã (ANSI escape)");
        printf("    %-20s %s\n", "historico",         "Mostra o histórico de comandos");
        printf("    %-20s %s\n", "data",              "Mostra a data e hora atual");
        printf("    %-20s %s\n", "quemsoueu",         "Mostra informações do utilizador");
        printf("    %-20s %s\n", "obterinfo",         "Mostra a versão da shell");

        printf(YELLOW "\n  Ficheiros:\n" RESET);
        printf("    %-20s %s\n", "socp <orig> <dest>",     "Copia um ficheiro");
        printf("    %-20s %s\n", "socpth <o> <d>",         "Copia um ficheiro numa thread");
        printf("    %-20s %s\n", "openfile <fich>",        "Abre um ficheiro para leitura");
        printf("    %-20s %s\n", "read <fd> <bytes>",      "Lê bytes de um ficheiro aberto");
        printf("    %-20s %s\n", "closefd <fd>",           "Fecha um ficheiro aberto");
        printf("    %-20s %s\n", "fileinfo",               "Mostra ficheiros abertos pela shell");
        printf("    %-20s %s\n", "isValid <fd>",           "Verifica se um descritor é válido");
        printf("    %-20s %s\n", "isjpg/isjpeg <fich>",    "Verifica se o ficheiro é JPEG");
        printf("    %-20s %s\n", "tipo <fich>",            "Tipo do ficheiro (regular/link/dir/outro)");
        printf("    %-20s %s\n", "maior <f1> <f2>",        "Compara o tamanho de dois ficheiros");
        printf("    %-20s %s\n", "setx <fich>",            "Dá permissão de execução");
        printf("    %-20s %s\n", "removerl <fich>",        "Tira permissão de leitura");
        printf("    %-20s %s\n", "infoCopias",             "Mostra histórico de cópias");

        printf(YELLOW "\n  Calculadora:\n" RESET);
        printf("    %-20s %s\n", "calc <n1> <op> <n2>",    "Calculadora aritmética (+,-,*,/,%%,^)");
        printf("    %-20s %s\n", "bits <n1> <op> <n2>",    "Calculadora de bits (&,|,^,<<,>>,~)");
        printf("    %-20s %s\n", "displayBitOps <a> <b>",  "Tabela completa de operações de bits");

        printf(YELLOW "\n  Processos e Threads:\n" RESET);
        printf("    %-20s %s\n", "aviso <msg> <seg>",      "Mostra um aviso após N segundos");
        printf("    %-20s %s\n", "cria_ints",              "Gera ficheiro com números aleatórios");
        printf("    %-20s %s\n", "NG <A> <B> [fich]",      "Lê ints.bin em background");
        printf("    %-20s %s\n", "NE <A> <B> [fich]",      "Lê ints.bin em foreground");

        printf(YELLOW "\n  Dicas:\n" RESET);
        printf("    %-20s %s\n", "comando &",              "Executa em segundo plano");
        printf("    %-20s %s\n", "cmd1 | cmd2",            "Liga a saída de cmd1 à entrada de cmd2");
        printf("    %-20s %s\n", "> >> < 2>",              "Redirecionamento de entrada/saída");
        printf("    %-20s %s\n", "SAIDA / ENTRADA",        "Aliases para > e < (Exercício SO)");
        printf("    %-20s %s\n", "42",                     "Easter egg");

        printf("\n");
        return 1;
    }

    // Mostra o histórico de comandos usados nesta sessão
    if (strcmp(args[0], "historico") == 0)
    {
        HIST_ENTRY **lista = history_list();
        if (lista == NULL)
        {
            printf(YELLOW "O histórico está vazio.\n" RESET);
            return 1;
        }
        printf(CYAN "=== Histórico de Comandos ===\n" RESET);
        for (int i = 0; lista[i] != NULL; i++)
        {
            printf(YELLOW "  %4d" RESET "  %s\n", i + 1, lista[i]->line);
        }
        return 1;
    }

    /* Limpa o ecrã usando a sequência de escape ANSI: cursor ao início + apaga tudo */
    if (strcmp(args[0], "limpar") == 0)
    {
        write(STDOUT_FILENO, "\033[H\033[2J", 7);
        return 1;
    }

    // Mostra a data e hora atual do sistema
    if (strcmp(args[0], "data") == 0)
    {
        time_t agora = time(NULL);
        struct tm *info = localtime(&agora);

        // Formato: "Domingo, 27 de Abril de 2026 - 01:38:44"
        // strftime com formato português
        char *diasSemana[] = {"Domingo", "Segunda-feira", "Terça-feira", "Quarta-feira", "Quinta-feira", "Sexta-feira", "Sábado"};
        char *meses[] = {"Janeiro", "Fevereiro", "Março", "Abril", "Maio", "Junho",
                         "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};

        printf(CYAN "%s, %d de %s de %d - %02d:%02d:%02d\n" RESET,
               diasSemana[info->tm_wday],
               info->tm_mday,
               meses[info->tm_mon],
               info->tm_year + 1900,
               info->tm_hour,
               info->tm_min,
               info->tm_sec);
        return 1;
    }

    // Comando para mudar de pasta ('cd')
    if (strcmp(args[0], "cd") == 0)
    {
        char current_dir[PATH_MAX];

        // Guarda a pasta onde estamos antes de mudar
        if (getcwd(current_dir, sizeof(current_dir)) == NULL) 
        {
            perror("Erro ao tentar descobrir a pasta atual");
            return 1;
        }

        // Se o utilizador escrever "cd -", volta para a pasta anterior
        if (args[1] != NULL && strcmp(args[1], "-") == 0)
        {
            char *prev = pop_dir();
            if (prev && chdir(prev) == 0)
            {
                printf(GREEN "%s\n" RESET, prev); // Mostra o nome da pasta para onde voltou
            }
            else
            {
                perror("Não foi possível voltar à pasta anterior");
            }
            return 1;
        }

        // Código normal para mudar para a pasta que o utilizador pediu
        const char *target = NULL;

        // Se escrever só "cd", vai para a pasta principal do utilizador (HOME)
        if (args[1] == NULL || strcmp(args[1], "~") == 0 || strcmp(args[1], "$HOME") == 0)
            target = getenv("HOME");
        else
            target = args[1];

        if (chdir(target) < 0)
        {
            perror(target); // Se a pasta não existir, mostra erro
        }
        else
        {
            push_dir(current_dir); // Guarda a pasta de onde saímos no histórico
        }

        return 1;
    }

    // Copia um ficheiro para outro lado
    if (0 == strcmp(args[0], "socp"))
    {
        if (args[1] != NULL && args[2] != NULL)
            socp(args[1], args[2]);
        else
            printf(RED "Faltam ficheiros." RESET YELLOW " Uso correto: socp [origem] [destino]\n" RESET);
        return 1; 
    }

    // Usa a calculadora para fazer contas
    if (0 == strcmp(args[0], "calc"))
    {
        if (numargs >= 2)
            calc(args[1], args[2] ? args[2] : NULL, args[3] ? args[3] : NULL);
        else
            printf(RED "Comando incompleto." RESET YELLOW " Uso correto: calc [número1] [operador] [número2]\n" RESET);

        return 1; 
    }

    // Usa a calculadora de bits
    if (0 == strcmp(args[0], "bits")) {
        if (numargs >= 2) {
            if (numargs == 4) {
                bits(args[1], args[2], args[3]);
            } else if (numargs == 3 && strcmp(args[1], "~") == 0) {
                bits(args[1], args[2], NULL); // Operador especial que inverte os bits (ex: bits ~ 5)
            } else if (numargs == 2) {
                bits(args[1], NULL, NULL);   // Para comandos como: bits --help
            } else {
                printf(RED "Comando incompleto." RESET YELLOW " Uso correto: bits [número1] [operador] [número2] ou bits ~ [número]\n" RESET);
            }
        } else {
            printf(RED "Comando incompleto." RESET YELLOW " Uso correto: bits [número1] [operador] [número2] ou bits ~ [número]\n" RESET);
        }
        return 1; 
    }

    // Mostra o resultado de várias operações de bits numa tabela
    if (0 == strcmp(args[0], "displayBitOps"))
    {
        if (numargs == 3)
            displayBitOps(args[1], args[2]);
        else
            printf(RED "Faltam números." RESET YELLOW " Uso correto: displayBitOps [número1] [número2]\n" RESET);
        return 1;
    }

    // Verifica se um ficheiro é mesmo uma imagem JPEG verdadeira
    /* Aceita tanto 'isjpg' como 'isjpeg' (nome do enunciado) */
    if (0 == strcmp(args[0], "isjpg") || 0 == strcmp(args[0], "isjpeg"))
    {
        if (args[1] != NULL)
        {
            int fd = open(args[1], O_RDONLY);
            if (fd >= 0) {
                isjpg(fd);
                close(fd);
            } else {
                perror("Erro ao abrir o ficheiro");
            }
        }
        else
            printf(RED "Falta o ficheiro." RESET YELLOW " Uso correto: isjpg [caminho_do_ficheiro]\n" RESET);

        return 1;
    }

    // Verifica se o ID do ficheiro (file descriptor) está válido e aberto
    if (strcmp(args[0], "isValid") == 0)
    {
        if (NULL != args[1])
        {
            int fd = atoi(args[1]);
            printf(CYAN "O identificador de ficheiro %d %s válido e aberto.\n" RESET, fd, fd_is_valid(fd) ? "é" : "NÃO é");
        }

        return 1;
    }

    // Fecha um ficheiro aberto a partir do seu número (ID)
    if (strcmp(args[0], "closefd") == 0)
    {
        if (numargs == 2)
            closefd(atoi(args[1]));
        else
            printf(RED "Falta o número." RESET YELLOW " Uso correto: closefd [número_do_ficheiro]\n" RESET);
        return 1;
    }

    // Abre um ficheiro para leitura e mostra o seu número (ID)
    if (strcmp(args[0], "openfile") == 0)
    {
        if (numargs == 2)
            openfile(args[1]);
        else
            printf(RED "Falta o ficheiro." RESET YELLOW " Uso correto: openfile [caminho_do_ficheiro]\n" RESET);
        return 1;
    }

    // Lê uma certa quantidade de bytes de um ficheiro e mostra o conteúdo
    if (strcmp(args[0], "read") == 0)
    {
        if (numargs == 3)
            readfile(atoi(args[1]), atoi(args[2]));
        else
            printf(RED "Comando incompleto." RESET YELLOW " Uso correto: read [número_do_ficheiro] [quantidade_de_bytes]\n" RESET);
        return 1;
    }

    // Mostra as estatísticas e os ficheiros que a shell tem abertos
    if (strcmp(args[0], "fileinfo") == 0)
    {
        if (numargs == 1)
            fileinfo();
        else
            printf(RED "Este comando não leva argumentos extras." RESET YELLOW " Uso correto: fileinfo\n" RESET);
        return 1;
    }

    // Cria uma tarefa secundária (thread) para mostrar um aviso após algum tempo
    if (0 == strcmp(args[0], "aviso"))
    {
        if (numargs == 3)
        {
            pthread_t th;
            aviso_t *ptr = (aviso_t *)malloc(sizeof(aviso_t));
            strcpy(ptr->msg, args[1]);
            ptr->tempo = atoi(args[2]);
            pthread_create(&th, NULL, avisowrapper, (void *)ptr); // Começa o aviso noutra thread
        }
        else
            printf(RED "Comando incompleto." RESET YELLOW " Uso correto: aviso [mensagem] [tempo_em_segundos]\n" RESET);
        return 1;
    }

    /* Copia um ficheiro numa nova thread POSIX sem bloquear a shell */
    if (0 == strcmp(args[0], "socpth"))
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
            printf(RED "Faltam ficheiros." RESET YELLOW " Uso correto: socpth [ficheiro_origem] [ficheiro_destino]\n" RESET);

        return 1;
    }

    // Regista num histórico que uma operação aconteceu com ficheiros
    if (0 == strcmp(args[0], "infoCopias"))
    {
        infocopias("copias.txt");
        return 1;
    }

    // Compara o tamanho de dois ficheiros e diz qual é o maior
    if (0 == strcmp(args[0], "maior"))
    {
        if (numargs == 3)
        {
            maiorTamanho(args[1], args[2]);
        }
        else
            printf(RED "Faltam ficheiros." RESET YELLOW " Uso correto: maior [ficheiro1] [ficheiro2]\n" RESET);

        return 1;
    }

    // Dá permissão de execução a um ficheiro
    if (0 == strcmp(args[0], "setx"))
    {
        if (numargs == 2)
        {
            setx(args[1]);
        }
        else
            printf(RED "Falta o ficheiro." RESET YELLOW " Uso correto: setx [ficheiro]\n" RESET);

        return 1;
    }

    /* Mostra o tipo do ficheiro usando lstat() para não seguir links simbólicos.
       Distingue: ficheiro regular, link simbólico, diretório, ou outro. */
    if (strcmp(args[0], "tipo") == 0)
    {
        if (args[1] == NULL)
        {
            printf(RED "Falta o ficheiro." RESET YELLOW " Uso correto: tipo [ficheiro]\n" RESET);
            return 1;
        }
        struct stat st;
        if (lstat(args[1], &st) != 0)
        {
            perror(args[1]);
        }
        else if (S_ISREG(st.st_mode))
            printf(GREEN "%s: ficheiro regular\n" RESET, args[1]);
        else if (S_ISLNK(st.st_mode))
            printf(CYAN "%s: ligação simbólica\n" RESET, args[1]);
        else if (S_ISDIR(st.st_mode))
            printf(YELLOW "%s: diretório\n" RESET, args[1]);
        else
            printf(MAGENTA "%s: outro (dispositivo, socket, pipe, etc.)\n" RESET, args[1]);
        return 1;
    }

    // Tira a permissão de leitura a um ficheiro
    if (0 == strcmp(args[0], "removerl"))
    {
        if (numargs == 2)
        {
            removerl(args[1]);
        }
        else
            printf(RED "Falta o ficheiro." RESET YELLOW " Uso correto: removerl [ficheiro]\n" RESET);

        return 1;
    }

    // Mostra todos os ficheiros dentro de uma pasta (como o 'ls')
    if (0 == strcmp(args[0], "sols"))
    {
         if (numargs == 2)
        {
            listar(args[1]);
        }
        else if (numargs == 1)
            listar("."); // Se não der pasta, mostra a pasta atual
        else
            printf(RED "Pode indicar uma pasta." RESET YELLOW " Uso correto: sols [pasta]\n" RESET);

        return 1;
    }

    // Gera um ficheiro com 100 números aleatórios
    if (strcmp(args[0], "cria_ints") == 0)
    {
        cria_ints();
        return 1;
    }

    // Outro comando para forçar a saída do programa
    if (strcmp(args[0], "EX") == 0)
    {
        exit(0);
        return 1;
    }

    // Usa processos em segundo/primeiro plano com inteiros aleatórios (como cliente-servidor)
    if (strcmp(args[0], "NG") == 0 || strcmp(args[0], "NE") == 0)
    {
        servidor_ng_ne(numargs, args);
        return 1;
    }

    /* 
       SE NÃO FOR NENHUM COMANDO INTERNO:
       Retorna 0. Assim, a função principal percebe que tem de tentar correr o comando 
       como um programa normal do sistema (através do execute() / execvp()).
    */
    return 0;
}

