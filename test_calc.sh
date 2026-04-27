#!/bin/bash
# Demonstração das melhorias no calc.c
# Script de teste para os novos recursos

echo "================================"
echo "Testes de calc.c - Versão 2.0"
echo "================================"
echo ""

# Cores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

cd /home/fango/SOShell

echo "=== 1. CALCULADORA BÁSICA ==="
echo "calc 10 + 5" | ./soshell | grep "Operação"
echo "calc 100 - 25" | ./soshell | grep "Operação"
echo "calc 12 * 5" | ./soshell | grep "Operação"
echo "calc 144 / 12" | ./soshell | grep "Operação"
echo ""

echo "=== 2. NOVOS OPERADORES ==="
echo "calc 17 % 5" | ./soshell | grep "Operação"
echo "calc 2 ^ 10" | ./soshell | grep "Operação"
echo ""

echo "=== 3. TRATAMENTO DE ERROS ==="
echo "Teste: Divisão por zero"
echo "calc 10 / 0 test" | ./soshell 2>&1 | grep "dividir"
echo ""

echo "Teste: Raiz de negativo"
echo "calc -5 sqrt 0" | ./soshell 2>&1 | grep -i "erro\|negativo"
echo ""

echo "=== 4. MODO QUIET (para scripts) ==="
echo "Result (sem descrição):"
echo "calc --quiet 25 + 75" | ./soshell
echo ""

echo "=== 5. AJUDA INTEGRADA ==="
echo "calc --help" | ./soshell 2>&1 | head -15
echo ""

echo "=== 6. OPERAÇÕES COM BITS ==="
echo "bits 5 & 3" | ./soshell | grep " = "
echo "bits 8 << 2" | ./soshell | grep " = "
echo "bits 32 >> 1" | ./soshell | grep " = "
echo ""

echo "=== 7. DISPLAY DE OPERAÇÕES ==="
echo "displayBitOps 15 7" | ./soshell 2>&1 | head -10
echo ""

echo "================================"
echo "Testes Completos!"
echo "================================"
