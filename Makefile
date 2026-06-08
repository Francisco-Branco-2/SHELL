# A Simple Example Makefile for soshell
#
# Syntax:
# Alvo: Dependencias
# [tab] Action 1
# [tab] Action 2
#
# Variaveis: compiler, compiler flags, libraries to link, names of the object files for the executable.
#

CC=cc
FLAGS=-c -Wall -Wextra
LIBS=-lm -lreadline -lpthread
OBS=main.o execute.o parse.o socp.o calc.o redirects.o files.o threads.o isjpg.o cd_stack.o lerlinha.o fileutils.o servidor.o

# Alvo por defeito é o primeiro
all : soshell

main.o : shell.h main.c
	$(CC) $(FLAGS) main.c

execute.o : shell.h execute.c
	$(CC) $(FLAGS) execute.c

parse.o : shell.h parse.c
	$(CC) $(FLAGS) parse.c

socp.o : shell.h socp.c
	$(CC) $(FLAGS) socp.c

calc.o : shell.h calc.c
	$(CC) $(FLAGS) calc.c

redirects.o : shell.h redirects.c
	$(CC) $(FLAGS) redirects.c

files.o : shell.h files.c
	$(CC) $(FLAGS) files.c

isjpg.o : shell.h isjpg.c
	$(CC) $(FLAGS) isjpg.c

threads.o : shell.h threads.c
	$(CC) $(FLAGS) threads.c

cd_stack.o : shell.h cd_stack.c
	$(CC) $(FLAGS) cd_stack.c

lerlinha.o : shell.h lerlinha.c
	$(CC) $(FLAGS) lerlinha.c

fileutils.o : shell.h fileutils.c
	$(CC) $(FLAGS) fileutils.c

servidor.o : shell.h servidor.c
	$(CC) $(FLAGS) servidor.c

soshell : $(OBS)
	$(CC) -o soshell $(OBS) $(LIBS)

clean limpar:
	rm -f soshell *.o
	rm -f *~
	echo "Remover: Ficheiros executáveis, objetos e temporários."
