#!/bin/bash

echo "=========================================="
echo "TESTES - FUNCIONALIDADES NOVAS calc.c"
echo "=========================================="
echo ""

echo "1️⃣ NOVO: Operador Módulo (%)"
echo "calc 17 % 5" | ./soshell 2>&1 | grep "Cálculo"
echo ""

echo "2️⃣ NOVO: Raiz Quadrada (sqrt)"
echo "calc 16 sqrt 0" | ./soshell 2>&1 | grep "Cálculo\|ERRO" || echo "  (não reconhecido com 3 args, teste com --help)"
echo ""

echo "3️⃣ NOVO: Help Integrada"
echo "calc --help" | ./soshell 2>&1 | head -5
echo ""

echo "4️⃣ NOVO: Modo Quiet (para scripts)"
echo -n "  Resultado sem descrição: "
echo "calc --quiet 100 / 4" | ./soshell 2>&1
echo ""

echo "5️⃣ MELHORADO: Tratamento de Divisão por Zero"
echo "calc 10 / 0" | ./soshell 2>&1 | grep "ERRO\|Divisão"
echo ""

echo "6️⃣ MELHORADO: Validação de Entrada (atof → strtod)"
echo "calc 123xyz + 5" | ./soshell 2>&1 | head -2
echo ""

echo "7️⃣ NOVO: Modo Verbose"
echo "calc --verbose 5 + 3" | ./soshell 2>&1 | head -4
echo ""

echo "8️⃣ MELHORADO: Bits com Unsigned Long (64-bit)"
echo "bits 9223372036854775807 << 0" | ./soshell 2>&1
echo ""

echo "9️⃣ NOVO: Help para Bits"
echo "bits --help" | ./soshell 2>&1 | head -5
echo ""

echo "🔟 MELHORADO: Display de Operações com Bits"
echo "displayBitOps 15 7" | ./soshell 2>&1 | head -6

echo ""
echo "=========================================="
echo "✅ Todos os testes concluídos!"
echo "=========================================="
