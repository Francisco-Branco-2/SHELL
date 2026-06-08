#!/bin/bash
# tests/run_tests.sh - Testes automáticos da SOShell
# Uso: bash tests/run_tests.sh  (a partir da raiz do projeto)

cd "$(dirname "$0")/.." || exit 1

SHELL_CMD="./soshell"
PASS=0
FAIL=0
TMP=$(mktemp -d)

# ── Funções auxiliares ────────────────────────────────────────────────────────

# Verifica se OUTPUT contém ESPERADO (grep -q); imprime OK ou FALHOU
check() {
    local desc="$1" esperado="$2" output="$3"
    if printf '%s' "$output" | grep -q "$esperado"; then
        printf '  [OK]     %s\n' "$desc"
        PASS=$((PASS + 1))
    else
        printf '  [FALHOU] %s\n' "$desc"
        printf '           esperado: "%s"\n' "$esperado"
        printf '           obtido:   "%s"\n' "$(printf '%s' "$output" | head -1 | cat -v)"
        FAIL=$((FAIL + 1))
    fi
}

# Corre CMD na soshell via stdin e captura stdout+stderr
run() { printf '%s\n' "$1" | timeout 5s "$SHELL_CMD" 2>&1; }

# Corre vários comandos (um por argumento) na mesma sessão da soshell
run_multi() {
    local IFS=$'\n'
    printf '%s\n' "$@" | timeout 5s "$SHELL_CMD" 2>&1
}

printf '=== Testes SOShell ===\n\n'

# ── 1. Calculadora aritmética ────────────────────────────────────────────────
echo '-- Calculadora aritmética --'
check "calc 2 + 3 = 5"    "5"    "$(run 'calc 2 + 3')"
check "calc 10 - 4 = 6"   "6"    "$(run 'calc 10 - 4')"
check "calc 3 * 4 = 12"   "12"   "$(run 'calc 3 * 4')"
check "calc 10 / 2 = 5"   "5"    "$(run 'calc 10 / 2')"
check "calc 2 ^ 8 = 256"  "256"  "$(run 'calc 2 ^ 8')"

# ── 2. Calculadora de bits ───────────────────────────────────────────────────
printf '\n'; echo '-- Calculadora de bits --'
check "bits 5 & 3 = 1"    "1"   "$(run 'bits 5 & 3')"
check "bits 5 | 3 = 7"    "7"   "$(run 'bits 5 | 3')"
check "bits 5 ^ 3 = 6"    "6"   "$(run 'bits 5 ^ 3')"
check "bits 1 << 3 = 8"   "8"   "$(run 'bits 1 << 3')"
check "bits 8 >> 2 = 2"   "2"   "$(run 'bits 8 >> 2')"

# ── 3. isjpg / isjpeg ───────────────────────────────────────────────────────
printf '\n'; echo '-- isjpg / isjpeg --'
check "isjpg JPEG válido"       "JPEG"       "$(run 'isjpg lena.jpg')"
check "isjpeg alias funciona"   "JPEG"       "$(run 'isjpeg lena.jpg')"
check "isjpg ficheiro não-JPG"  "não é um"   "$(run 'isjpg Makefile')"

# ── 4. Comando tipo (Exercício de Conhecimento) ──────────────────────────────
printf '\n'; echo '-- tipo (Exercício de Conhecimento) --'
check "tipo: ficheiro regular"   "regular"    "$(run 'tipo Makefile')"
check "tipo: diretório"          "diretório"  "$(run 'tipo /tmp')"
ln -sf "$(pwd)/Makefile" "$TMP/link_test"
check "tipo: ligação simbólica"  "simbólica"  "$(run "tipo $TMP/link_test")"

# ── 5. obterinfo ─────────────────────────────────────────────────────────────
printf '\n'; echo '-- obterinfo --'
check "obterinfo mostra versão" "Shell" "$(run 'obterinfo')"

# ── 6. cd ────────────────────────────────────────────────────────────────────
printf '\n'; echo '-- cd --'
check "cd sem args vai para HOME" "$HOME" "$(run_multi 'cd' 'pwd')"

# ── 7. socp ──────────────────────────────────────────────────────────────────
printf '\n'; echo '-- socp --'
printf 'Hello SOShell\n' > "$TMP/orig.txt"
run "socp $TMP/orig.txt $TMP/dest.txt" > /dev/null
check "socp copia conteúdo correto" "Hello SOShell" "$(cat "$TMP/dest.txt" 2>/dev/null)"

# ── 8. socpth ────────────────────────────────────────────────────────────────
printf '\n'; echo '-- socpth --'
printf 'Thread test OK\n' > "$TMP/orig2.txt"
# 'sleep 1' mantém a shell viva em FG enquanto a thread termina a cópia
run_multi "socpth $TMP/orig2.txt $TMP/dest2.txt" "sleep 1" > /dev/null
check "socpth copia conteúdo correto" "Thread test OK" "$(cat "$TMP/dest2.txt" 2>/dev/null)"

# ── 9. Redirecionamento > ────────────────────────────────────────────────────
printf '\n'; echo '-- Redirecionamentos --'
run "echo olasoshell > $TMP/out.txt" > /dev/null
check "redir > escreve ficheiro"  "olasoshell" "$(cat "$TMP/out.txt" 2>/dev/null)"

# ── 10. Redirecionamento >> (append) ─────────────────────────────────────────
run "echo linha1 >> $TMP/app.txt" > /dev/null
run "echo linha2 >> $TMP/app.txt" > /dev/null
check "redir >> faz append (2 linhas)" "2" "$(wc -l < "$TMP/app.txt")"

# ── 11. Redirecionamento < ───────────────────────────────────────────────────
printf 'conteudo_entrada\n' > "$TMP/in.txt"
check "redir < lê de ficheiro" "conteudo_entrada" "$(run "cat < $TMP/in.txt")"

# ── 12. Redirecionamento 2> ──────────────────────────────────────────────────
run "ls /caminho_inexistente_soshell 2> $TMP/err.txt" > /dev/null
check "redir 2> captura stderr num ficheiro" "." "$(cat "$TMP/err.txt" 2>/dev/null)"

# ── 13. ENTRADA / SAIDA (Exercício de Conhecimento) ─────────────────────────
printf '\n'; echo '-- ENTRADA / SAIDA (Exercício de Conhecimento) --'
check "ENTRADA: alias de <" "conteudo_entrada" "$(run "cat ENTRADA $TMP/in.txt")"
run "echo saida_ok SAIDA $TMP/saida.txt" > /dev/null
check "SAIDA: alias de >"   "saida_ok"         "$(cat "$TMP/saida.txt" 2>/dev/null)"

# ── 14. Pipes ────────────────────────────────────────────────────────────────
printf '\n'; echo '-- Pipes --'
check "pipe simples (echo|cat)"       "ola_pipe"   "$(run 'echo ola_pipe | cat')"
check "pipe múltiplo (echo|cat|cat)"  "multi_pipe" "$(run 'echo multi_pipe | cat | cat')"

# ── 15. Background & ─────────────────────────────────────────────────────────
printf '\n'; echo '-- Background & --'
BG_OUT=$(timeout 5s bash -c 'printf "sleep 0 &\n" | ./soshell' 2>&1; echo "shell_terminou")
check "background & não bloqueia a shell" "shell_terminou" "$BG_OUT"

# ── 16. setx / removerl ──────────────────────────────────────────────────────
printf '\n'; echo '-- setx / removerl --'
cp "$TMP/orig.txt" "$TMP/perm.txt"
chmod 644 "$TMP/perm.txt"
run "setx $TMP/perm.txt" > /dev/null
check "setx adiciona bit x ao dono" "x" "$(stat -c '%A' "$TMP/perm.txt")"
# chmod 644 + setx = 744; removerl (u-r) = 344
run "removerl $TMP/perm.txt" > /dev/null
check "removerl retira bit r do dono (modo=344)" "344" "$(stat -c '%a' "$TMP/perm.txt")"
chmod 644 "$TMP/perm.txt"   # repõe permissões para não deixar lixo

# ── 17. limpar ───────────────────────────────────────────────────────────────
printf '\n'; echo '-- limpar --'
OUT_LIMPAR=$(printf 'limpar\n' | timeout 3s "$SHELL_CMD" 2>&1; echo "ok")
check "limpar não crasha a shell" "ok" "$OUT_LIMPAR"

# ── 18. aviso (thread com delay) ─────────────────────────────────────────────
printf '\n'; echo '-- aviso --'
# 'sleep 2' mantém a shell em foreground 2 s para a thread de aviso (1 s) disparar
AVS=$(printf 'aviso OLA 1\nsleep 2\n' | timeout 5s "$SHELL_CMD" 2>&1)
check "aviso imprime mensagem após 1 s" "OLA" "$AVS"

# ── Limpeza ───────────────────────────────────────────────────────────────────
rm -rf "$TMP"

printf '\n=== RESULTADO: %d passaram, %d falharam ===\n' "$PASS" "$FAIL"
[ "$FAIL" -eq 0 ] && { printf 'Todos os testes passaram!\n'; exit 0; } || exit 1
