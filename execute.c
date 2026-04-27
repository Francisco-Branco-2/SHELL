#include "shell.h"

// Verifica se o comando deve ser executado em segundo plano (background)
// Para isso, vê se o último caractere do comando é um '&'
int ultimo(int *numargs, char **args)
{
  if (args[*numargs - 1][0] == '&')
  {
    *numargs = *numargs - 1; // Retira o '&' da contagem de argumentos
    args[*numargs] = NULL; // Avisa que os argumentos acabam ali
    return BG; // Retorna BG (Background)
  }
  return FG; // Retorna FG (Foreground) - execução normal
}

// Função principal que trata de executar os comandos que o utilizador escreveu
void execute(int numargs, char **args)
{
  if (numargs == 0 || args[0] == NULL)
    return; // Se não houver comando, não faz nada

  int pid, status, code = ultimo(&numargs, args);

  // A Shell principal cria apenas um filho
  if ((pid = fork()) < 0)
  {
    perror("Erro ao criar um novo processo");
    exit(1);
  }

  if (pid == 0)
  {
    // --- Dentro do Processo Filho ---
    int num_cmds = 0;
    char **cmds[50]; // Suporta até 50 comandos encadeados
    int cmd_args_count[50];

    cmds[num_cmds] = &args[0];
    int curr_cmd_args = 0;

    // Procura por pipes '|' e separa os comandos num array
    for (int i = 0; i < numargs; i++)
    {
      if (args[i] && strcmp(args[i], "|") == 0)
      {
        args[i] = NULL;
        cmd_args_count[num_cmds] = curr_cmd_args;
        num_cmds++;
        cmds[num_cmds] = &args[i + 1];
        curr_cmd_args = 0;
      }
      else
      {
        curr_cmd_args++;
      }
    }
    cmd_args_count[num_cmds] = curr_cmd_args;
    num_cmds++;

    if (num_cmds == 1)
    {
      // --- Execução Simples (Sem Pipe) ---
      int final_numargs = redirects(cmd_args_count[0], cmds[0]); // Trata dos redirecionamentos (<, >, etc.)
      if (final_numargs < 0) exit(1);

      execvp(cmds[0][0], cmds[0]); // Executa o comando
      perror("Erro ao tentar executar o comando"); // Só chega aqui se o comando falhar
      exit(1);
    }
    else
    {
      // --- Execução com Múltiplos Pipes (|) ---
      int pipes[num_cmds - 1][2];

      // Cria todos os pipes necessários
      for (int i = 0; i < num_cmds - 1; i++)
      {
        if (pipe(pipes[i]) < 0)
        {
          perror("Erro ao criar o pipe");
          exit(1);
        }
      }

      // Cria um processo para cada comando no pipeline
      for (int i = 0; i < num_cmds; i++)
      {
        int child_pid = fork();
        if (child_pid < 0)
        {
          perror("Erro ao criar o processo no pipeline");
          exit(1);
        }

        if (child_pid == 0)
        {
          // --- Processo do Pipeline ---
          // Se não for o primeiro comando, lê do pipe anterior
          if (i > 0)
          {
            dup2(pipes[i - 1][0], STDIN_FILENO);
          }

          // Se não for o último comando, escreve para o pipe atual
          if (i < num_cmds - 1)
          {
            dup2(pipes[i][1], STDOUT_FILENO);
          }

          // Fecha todos os file descriptors dos pipes neste processo filho
          for (int j = 0; j < num_cmds - 1; j++)
          {
            close(pipes[j][0]);
            close(pipes[j][1]);
          }

          // Trata os redirecionamentos e executa o comando individual
          int final_numargs = redirects(cmd_args_count[i], cmds[i]);
          if (final_numargs < 0) exit(1);

          execvp(cmds[i][0], cmds[i]);
          perror("Erro ao executar comando do pipe");
          exit(1);
        }
      }

      // --- Processo Pai do Pipeline ---
      // Fecha todos os pipes no pai para não encravar o EOF
      for (int i = 0; i < num_cmds - 1; i++)
      {
        close(pipes[i][0]);
        close(pipes[i][1]);
      }

      // Aguarda que todos os processos filhos do pipeline terminem
      for (int i = 0; i < num_cmds; i++)
      {
        wait(NULL);
      }

      exit(0); // Termina o processo pai que coordenou os pipes
    }
  }

  // --- No Processo Pai (Shell) ---
  // Se for um comando normal (Foreground), a shell espera que o filho acabe
  if (code == FG)
    waitpid(pid, &status, 0);
}
