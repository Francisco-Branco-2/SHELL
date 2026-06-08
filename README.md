# 🐚 SOShell - Sistema Operativo Shell

Uma shell personalizada desenvolvida em **C** para a disciplina de Sistemas Operativos. Esta shell implementa várias funcionalidades essenciais do sistema operativo, desde a execução de comandos básicos até à gestão de processos, threads e manipulação avançada de ficheiros.

---

## ✨ Funcionalidades Principais

### 🧭 Navegação e Controlo da Shell
* 🚪 **`sair` / `EX`**: Termina a execução da shell.
* 📁 **`cd [pasta]`**: Navega entre diretórios. Suporta `cd -` para voltar à pasta anterior e `cd ~` para ir para a Home.
* 📜 **`sols [pasta]`**: Lista os ficheiros do diretório atual ou do especificado (semelhante ao `ls`).
* 🧹 **`limpar`**: Limpa o ecrã do terminal.
* 🕒 **`data`**: Apresenta a data e hora atual do sistema em formato amigável.
* 👤 **`quemsoueu`**: Indica qual o utilizador atual logado no sistema.
* 🎨 **`PS1=<texto>`**: Permite alterar dinamicamente o texto do prompt da shell.
* 📖 **`historico`**: Apresenta o histórico de todos os comandos utilizados na sessão.
* ℹ️ **`obterinfo`**: Mostra informações sobre a versão da SOShell.

### 🗂️ Manipulação de Ficheiros
* 📋 **`socp <origem> <destino>`**: Copia o conteúdo de um ficheiro para outro.
* 🧵 **`socpth <orig> <dest>`**: Copia um ficheiro utilizando uma **Thread POSIX**, de forma a não bloquear a linha de comandos.
* 🔓 **`openfile <fich>`**: Abre um ficheiro para leitura e retorna o seu número identificador (File Descriptor - FD).
* 📖 **`read <fd> <bytes>`**: Lê uma quantidade específica de bytes de um ficheiro previamente aberto.
* 🔒 **`closefd <fd>`**: Fecha um ficheiro aberto pelo seu FD.
* 📊 **`fileinfo`**: Apresenta uma listagem e informações sobre todos os ficheiros abertos atualmente pela shell.
* ✅ **`isValid <fd>`**: Verifica se um determinado File Descriptor é válido e se encontra aberto.
* 🖼️ **`isjpg` / `isjpeg <fich>`**: Analisa os cabeçalhos de um ficheiro e confirma se este é uma imagem JPEG autêntica.
* 🔍 **`tipo <fich>`**: Identifica as propriedades de um ficheiro (regular, diretório, ligação simbólica ou especial).
* ⚖️ **`maior <f1> <f2>`**: Compara de forma rápida o tamanho de dois ficheiros e indica qual é o maior.
* 🔐 **`setx <fich>`**: Atribui permissão de execução a um ficheiro especificado.
* 🚫 **`removerl <fich>`**: Remove a permissão de leitura de um ficheiro específico.
* 📝 **`infoCopias`**: Apresenta um histórico das operações de cópia efetuadas pela shell.

### 🧮 Calculadoras Integradas
* ➕ **`calc <n1> <op> <n2>`**: Calculadora aritmética básica com suporte para operações fundamentais (`+`, `-`, `*`, `/`, `%`, `^`).
* 💻 **`bits <n1> <op> <n2>`**: Calculadora de operações com manipulação de bits (`&`, `|`, `^`, `<<`, `>>`, `~`).
* 🔢 **`displayBitOps <a> <b>`**: Apresenta no ecrã uma tabela formatada com todas as possíveis operações binárias entre dois números.

### ⚙️ Processos, Threads e Redes
* ⏰ **`aviso <msg> <segundos>`**: Lança uma Thread em background que apresenta uma mensagem no ecrã ao fim de X segundos.
* 🎲 **`cria_ints`**: Gera um ficheiro binário (`ints.bin`) composto por números inteiros aleatórios.
* 📡 **`NG` / `NE <A> <B> [fich]`**: Sistema Cliente/Servidor para processamento e leitura de números. Suporta o modo Background (`NG`) e Foreground (`NE`).

### 🛠️ Funcionalidades Avançadas do Sistema
A shell também suporta as funcionalidades e sintaxe fundamentais dos terminais Unix (através de `fork()` e `execvp()`):
* 🔄 **Execução de Comandos Externos**: Qualquer programa binário do sistema (`cat`, `echo`, `grep`, etc.) funciona perfeitamente.
* 👻 **Processos em Background (`&`)**: Executa programas em segundo plano sem bloquear a linha de comando (ex: `gedit &`).
* 🔗 **Pipelines (`|`)**: Suporta o encadeamento complexo de múltiplos comandos, conectando a saída de um programa à entrada de outro (ex: `ls -l | grep txt`).
* 📤 **Redirecionamentos (`>`, `>>`, `<`)**: Redirecionamento total dos canais de entrada (STDIN) e saída (STDOUT) para ficheiros locais.

---

## 🚀 Como Compilar e Executar

A compilação de todo o código fonte e as suas respetivas bibliotecas foi automatizada através da inclusão de um `Makefile` configurado.

```bash
# Compilar todo o projeto e gerar o ficheiro executável
make

# Iniciar a shell:
./soshell

# Remover ficheiros objetos e o executável (Limpeza):
make clean
```

---
*Desenvolvido em C para o projeto prático de Sistemas Operativos* 💻🎓
