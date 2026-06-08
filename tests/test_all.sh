#!/bin/bash

echo "================================================"
echo "      BATERIA DE TESTES GLOBAIS DA SOSHELL      "
echo "================================================"

SOSHELL="./soshell"

# Verifica se o executável existe
if [ ! -f "$SOSHELL" ]; then
    echo "Erro: O executável $SOSHELL não foi encontrado. Execute 'make' primeiro."
    exit 1
fi

echo -e "\n--- 1. Comandos Básicos (Built-ins) ---"
echo "obterinfo" | $SOSHELL | grep -i "SO Shell"
if [ $? -eq 0 ]; then echo "OK - obterinfo"; else echo "FALHA - obterinfo"; fi

echo "quemsoueu" | $SOSHELL | grep -i "uid="
if [ $? -eq 0 ]; then echo "OK - quemsoueu"; else echo "FALHA - quemsoueu"; fi

# Para testar CD, criamos uma diretoria
mkdir -p teste_cd_dir
# Mudamos para a diretoria, corremos pwd e vemos se estamos lá
echo -e "cd teste_cd_dir\npwd\nsair" | $SOSHELL | grep "teste_cd_dir"
if [ $? -eq 0 ]; then echo "OK - cd"; else echo "FALHA - cd"; fi
rm -rf teste_cd_dir


echo -e "\n--- 2. Operações de Ficheiros ---"
echo "Texto original" > origem.txt
echo -e "socp origem.txt destino.txt\nsair" | $SOSHELL
if diff origem.txt destino.txt > /dev/null; then echo "OK - socp"; else echo "FALHA - socp"; fi

# isjpg
echo "fals" > falso.jpg
echo -e "isjpg falso.jpg\nsair" | $SOSHELL | grep -i "Não é"
if [ $? -eq 0 ]; then echo "OK - isjpg (rejeição correta)"; else echo "FALHA - isjpg"; fi

# maior
echo "1" > pequeno.txt
echo "12345" > grande.txt
echo -e "maior pequeno.txt grande.txt\nsair" | $SOSHELL | grep "grande.txt"
if [ $? -eq 0 ]; then echo "OK - maior"; else echo "FALHA - maior"; fi

# setx / removerl
touch script.sh
echo -e "setx script.sh\nsair" | $SOSHELL
if [ -x script.sh ]; then echo "OK - setx"; else echo "FALHA - setx"; fi
echo -e "removerl script.sh\nsair" | $SOSHELL
if [ ! -r script.sh ]; then echo "OK - removerl"; else echo "FALHA - removerl"; fi
rm -f origem.txt destino.txt falso.jpg pequeno.txt grande.txt script.sh

echo -e "\n--- 3. Gestão de Descritores (I/O interno) ---"
echo "Teste fd" > test_fd.txt
# Vai abrir, ler e fechar. Não conseguimos capturar facilmente no shell interactivo, mas podemos verificar se não há erro.
echo -e "openfile test_fd.txt\nfileinfo\nclosefd 3\nsair" | $SOSHELL > output_fd.txt
if grep -q "Ficheiro test_fd.txt aberto" output_fd.txt; then echo "OK - openfile"; else echo "FALHA - openfile"; fi
rm test_fd.txt output_fd.txt


echo -e "\n--- 4. Orquestrador e Analisador (Parse, Execute e Redirects) ---"
echo "echo hello_world_shell" | $SOSHELL | grep "hello_world_shell"
if [ $? -eq 0 ]; then echo "OK - Execução Simples"; else echo "FALHA - Execução Simples"; fi

echo "echo pipeline_test | wc -w" | $SOSHELL | grep "1"
if [ $? -eq 0 ]; then echo "OK - Pipe (|)"; else echo "FALHA - Pipe (|)"; fi

echo "echo ficheiro_redir > redir.txt" | $SOSHELL
if grep -q "ficheiro_redir" redir.txt; then echo "OK - Redirect (>)"; else echo "FALHA - Redirect (>)"; fi

echo "echo ficheiro_append >> redir.txt" | $SOSHELL
if grep -q "ficheiro_append" redir.txt; then echo "OK - Append (>>)"; else echo "FALHA - Append (>>)"; fi

echo "wc -w < redir.txt" | $SOSHELL | grep "2"
if [ $? -eq 0 ]; then echo "OK - Input Redirect (<)"; else echo "FALHA - Input Redirect (<)"; fi

rm -f redir.txt

echo -e "\n================================================"
echo "                  TESTES FINAIS                   "
echo "================================================"
