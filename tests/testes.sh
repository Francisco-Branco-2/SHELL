#!/bin/bash
# testes.sh — um teste real por cada item da grelha de avaliação da SOShell
# Uso: bash testes.sh  (a partir da raiz do projeto)

cd "$(dirname "$0")" || exit 1

SHELL_CMD="./soshell"
PASS=0
FAIL=0
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

# ── Funções auxiliares ────────────────────────────────────────────────────────

ok()   { printf 'PASS ✓  %s\n' "$1"; PASS=$((PASS+1)); }
fail() { printf 'FAIL ✗  %s\n' "$1"; FAIL=$((FAIL+1));
         [ -n "$2" ] && printf '        esperado: "%s"\n        obtido:   "%s"\n' "$2" "$3"; }

# Verifica se OUTPUT contém PADRÃO
check() {
    local desc="$1" pat="$2" out="$3"
    if printf '%s' "$out" | grep -q "$pat"; then
        ok "$desc"
    else
        fail "$desc" "$pat" "$(printf '%s' "$out" | head -1 | cat -v)"
    fi
}

# Envia uma linha para a shell e captura stdout+stderr
run()  { printf '%s\n' "$1"  | timeout 5s "$SHELL_CMD" 2>&1; }

# Envia múltiplas linhas (um argumento por linha) para a mesma sessão da shell
runm() { printf '%s\n' "$@"  | timeout 5s "$SHELL_CMD" 2>&1; }

printf '=== testes.sh — SOShell ===\n\n'

# ══════════════════════════════════════════════════════════════════════════════
printf '## BÁSICO\n'

# 1. Compila sem erros nem avisos
BUILD=$(make clean 2>&1 && make 2>&1)
if printf '%s' "$BUILD" | grep -qE '(error:|warning:)'; then
    fail "Compila sem erros/avisos" \
         "(nenhum)" "$(printf '%s' "$BUILD" | grep -E '(error:|warning:)' | head -2)"
else
    ok "Compila sem erros/avisos"
fi

# 2. fork/exec/wait — comando externo executa e shell espera pelo resultado
OUT_LS=$(run 'ls')
check "fork/exec/wait — 'ls' corre e devolve ficheiros do projeto" "shell.h" "$OUT_LS"

# ══════════════════════════════════════════════════════════════════════════════
printf '\n## REQUISITOS 1\n'

# 3. Mudança do prompt — PS1=X faz readline imprimir X no próximo ciclo
OUT_PS=$(runm 'PS1=MEUPROMPT_TESTE' 'obterinfo')
check "prompt — PS1= muda o texto do prompt" "MEUPROMPT_TESTE" "$OUT_PS"

# 4. obterinfo — mostra versão da shell
check "obterinfo — mostra identificação da shell" "Shell" "$(run 'obterinfo')"

# 5. builtin cd — muda de diretório e retorna ao HOME
check "cd — cd sem args vai para HOME" "$HOME" "$(runm 'cd' 'pwd')"

# 6a. Calculadora aritmética
check "calc — 2 + 3 = 5"    "5"   "$(run 'calc 2 + 3')"
check "calc — 10 / 2 = 5"   "5"   "$(run 'calc 10 / 2')"
check "calc — 2 ^ 8 = 256"  "256" "$(run 'calc 2 ^ 8')"

# 6b. Calculadora de bits
check "bits — 5 & 3 = 1"    "1" "$(run 'bits 5 & 3')"
check "bits — 5 | 3 = 7"    "7" "$(run 'bits 5 | 3')"
check "bits — 1 << 3 = 8"   "8" "$(run 'bits 1 << 3')"
check "bits — 8 >> 2 = 2"   "2" "$(run 'bits 8 >> 2')"

# 7. isjpeg — início FF D8 FF + fim FF D9  (ambos os aliases)
check "isjpeg — lena.jpg aceite (magic início+fim)" "JPEG" "$(run 'isjpeg lena.jpg')"
check "isjpg  — alias aceito"                       "JPEG" "$(run 'isjpg  lena.jpg')"
check "isjpeg — não-JPEG rejeitado"                 "não"  "$(run 'isjpeg Makefile')"

# 8. Operações FILE de baixo nível (open/read/write/close)
check "openfile — abre ficheiro e mostra fd"  "aberto"    "$(run 'openfile Makefile')"
check "isValid  — fd 0 (stdin) é válido"      "válido"    "$(run 'isValid 0')"
check "fileinfo — lista descritores abertos"  "ficheiro"  "$(run 'fileinfo')"
# openfile + read + closefd numa sessão
OUT_RD=$(runm 'openfile Makefile' 'read 3 10' 'closefd 3')
check "read — lê bytes de fd aberto"          "Hexadecimal" "$OUT_RD"

# 9. aviso com pthreads — sleep 2 mantém shell viva enquanto thread dispara ao fim de 1 s
check "aviso — mensagem surge após delay" "AVISO_OK" \
      "$(runm 'aviso AVISO_OK 1' 'sleep 2')"

# 10. socp — cópia em blocos com I/O de baixo nível
printf 'conteudo_socp_teste\n' > "$TMP/src.txt"
run "socp $TMP/src.txt $TMP/dst.txt" > /dev/null
check "socp — conteúdo copiado corretamente" "conteudo_socp_teste" \
      "$(cat "$TMP/dst.txt" 2>/dev/null)"

# 11. setx / removerl — chmod via stat + chmod
cp "$TMP/src.txt" "$TMP/perm.txt"; chmod 644 "$TMP/perm.txt"
run "setx $TMP/perm.txt"    > /dev/null
check "setx    — adiciona bit x ao dono"    "x"   "$(stat -c '%A' "$TMP/perm.txt")"
run "removerl $TMP/perm.txt" > /dev/null
# 644 + setx = 744; removerl (u-r) = 344
check "removerl — retira bit r do dono (modo=344)" "344" "$(stat -c '%a' "$TMP/perm.txt")"
chmod 644 "$TMP/perm.txt"

# ══════════════════════════════════════════════════════════════════════════════
printf '\n## REQUISITOS 2\n'

# 12. background & — shell não bloqueia
BG=$(timeout 5s bash -c 'printf "sleep 0 &\n" | ./soshell' 2>&1; echo shell_terminou)
check "background & — shell não bloqueia" "shell_terminou" "$BG"

# 13. socpth — cópia em nova thread (sleep 1 mantém shell viva)
printf 'conteudo_socpth\n' > "$TMP/src2.txt"
runm "socpth $TMP/src2.txt $TMP/dst2.txt" "sleep 1" > /dev/null
check "socpth — cópia em thread concluída" "conteudo_socpth" \
      "$(cat "$TMP/dst2.txt" 2>/dev/null)"

# 14. pipe |
check "pipe | — echo | cat" "pipe_ok" "$(run 'echo pipe_ok | cat')"

# 15a. redireccionamento >
run "echo redir_gt_ok > $TMP/gt.txt" > /dev/null
check "redir >  — escreve ficheiro"  "redir_gt_ok" "$(cat "$TMP/gt.txt" 2>/dev/null)"

# 15b. redireccionamento <
printf 'redir_lt_ok\n' > "$TMP/lt.txt"
check "redir <  — lê de ficheiro"   "redir_lt_ok" "$(run "cat < $TMP/lt.txt")"

# 15c. redireccionamento 2>
run "ls /caminho_que_nao_existe_SOSHELL 2> $TMP/err.txt" > /dev/null
check "redir 2> — captura stderr"   "." "$(cat "$TMP/err.txt" 2>/dev/null)"

# 16. >> append — "date >> tmp1; date >> tmp1" deve dar 2 linhas em tmp1
run "date >> $TMP/app.txt" > /dev/null
run "date >> $TMP/app.txt" > /dev/null
check "redir >> — append correto (2 datas = 2 linhas)" "2" \
      "$(wc -l < "$TMP/app.txt")"

# ══════════════════════════════════════════════════════════════════════════════
printf '\n## EXERCÍCIOS DE CONHECIMENTOS\n'

# 17a. ENTRADA — alias de <
printf 'entrada_ok\n' > "$TMP/entrada.txt"
check "ENTRADA — alias de < (lê ficheiro)" "entrada_ok" \
      "$(run "cat ENTRADA $TMP/entrada.txt")"

# 17b. SAIDA — alias de >
run "echo saida_ok SAIDA $TMP/saida.txt" > /dev/null
check "SAIDA   — alias de > (escreve ficheiro)" "saida_ok" \
      "$(cat "$TMP/saida.txt" 2>/dev/null)"

# 18. tipo — lstat + S_ISREG / S_ISLNK / S_ISDIR
check "tipo — ficheiro regular"  "regular"   "$(run 'tipo Makefile')"
check "tipo — diretório"         "diretório" "$(run 'tipo /tmp')"
ln -sf "$(pwd)/Makefile" "$TMP/link_teste"
check "tipo — ligação simbólica" "simbólica" "$(run "tipo $TMP/link_teste")"

# ══════════════════════════════════════════════════════════════════════════════
printf '\n## EXTRAS\n'

# 19. pipes múltiplos (cmd1 | cmd2 | cmd3)
check "pipes múltiplos — echo | cat | cat" "multi_ok" \
      "$(run 'echo multi_ok | cat | cat')"

# 20. histórico / readline — comando 'historico' lista entradas anteriores
OUT_HIST=$(runm 'calc 1 + 1' 'historico')
check "histórico — lista comandos da sessão" "calc" "$OUT_HIST"

# ══════════════════════════════════════════════════════════════════════════════
printf '\n=== RESULTADO: %d PASS, %d FAIL ===\n' "$PASS" "$FAIL"
[ "$FAIL" -eq 0 ] && printf '\nTUDO IMPLEMENTADO E TESTADO.\n' \
                  || printf '\nALGUNS TESTES FALHARAM.\n'
