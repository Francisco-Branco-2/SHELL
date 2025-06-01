#include "shell.h"

// Verifica se o comando deve ser executado em background (se termina com &)
int ultimo(int *numargs, char **args)
{
  if (args[*numargs - 1][0] == '&')
  {
    *numargs = *numargs - 1;
    args[*numargs] = NULL;
    return BG; // background se no fim tem &
  }
  return FG;
}

// Executa o comando passado por args
void execute(int numargs, char **args)
{
  if (numargs == 0 || args[0] == NULL)
    return;

  int pid, status, code = ultimo(&numargs, args);

  int pipe_pos = -1; // inicializar a posicao do pipe

  for (int i = 0; i < numargs; i++)
  {
    if (args[i] && strcmp(args[i], "|") == 0)
    {
      pipe_pos = i;
      break;
    }
  }

  if (pipe_pos == -1)
  {
    // Sem pipes
    if ((pid = fork()) < 0)
    {
      perror("fork failed");
      exit(1);
    }

    if (pid == 0)
    {
      numargs = redirects(numargs, args); // para os redirects

      execvp(args[0], args);
      perror("execvp failed");
      exit(1);
    }

    if (code == FG)
      waitpid(pid, &status, 0);
  }
  else
  {
    // Com pipes (pipe entre args[0..pipe_pos-1] e args[pipe_pos+1..numargs-1])
    args[pipe_pos] = NULL;
    char **left_cmd = args;
    char **right_cmd = &args[pipe_pos + 1];

    int fd[2];
    if (pipe(fd) < 0)
    {
      perror("pipe failed");
      return;
    }

    if ((pid = fork()) < 0)
    {
      perror("fork failed");
      return;
    }

    if (pid == 0)
    {
      // Processo filho: escreve para pipe
      close(fd[0]);
      dup2(fd[1], STDOUT_FILENO);
      close(fd[1]);
      int left_numargs = pipe_pos;
      left_numargs = redirects(left_numargs, left_cmd); // aplica redirects no comando da esquerda
      execvp(left_cmd[0], left_cmd);
      perror("execvp left failed");
      exit(1);
    }

    if ((pid = fork()) < 0)
    {
      perror("fork failed");
      return;
    }

    if (pid == 0)
    {
      // Processo filho: lê do pipe
      close(fd[1]);
      dup2(fd[0], STDIN_FILENO);
      close(fd[0]);
      int right_numargs = numargs - pipe_pos - 1;
      right_numargs = redirects(right_numargs, right_cmd); // aplica redirects no comando da direita
      execvp(right_cmd[0], right_cmd);
      perror("execvp right failed");
      exit(1);
    }

    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
  }
}
