#!/bin/bash

# Script: run_tests.sh
# Descrição: Gera e executa testes para input-generator e shortest_superstring

# Compilar os programas (se necessário)
echo "Compilando os programas..."
g++ -std=c++11 -o input-generator input-generator.cc
g++ -std=c++11 -o shortest_superstring shortest_superstring.cc

# Array com as entradas para testar
inputs=("abc" "abcd" "abcde" "abcdef" "abcdefg" "abcdefgh")

# Criar diretórios separados
mkdir -p permutations
mkdir -p superstrings

echo "Executando testes..."

for input in "${inputs[@]}"; do
    echo "Processando: $input"
    
    # Arquivos de saída em diretórios separados
    generator_output="permutations/${input}_permutations.txt"
    superstring_output="superstrings/${input}_superstring.txt"
    
    # Gerar entrada temporária em memória e pipe para os programas
    echo "$input" | ./input-generator > "$generator_output"
    
    # Executar shortest_superstring com a saída do gerador
    ./shortest_superstring < "$generator_output" > "$superstring_output"
    
    echo "  - Permutações: $generator_output"
    echo "  - Superstring: $superstring_output"
    echo ""
done

echo "Todos os testes concluídos!"
echo "Arquivos salvos nos diretórios: permutations/ e superstrings/"

# Mostrar resumo dos resultados
echo ""
echo "=== RESUMO DOS RESULTADOS ==="
for input in "${inputs[@]}"; do
    superstring_output="superstrings/${input}_superstring.txt"
    if [ -f "$superstring_output" ]; then
        result=$(cat "$superstring_output")
        echo "Entrada: $input | Superstring: $result (tamanho: ${#result})"
    fi
done

# Mostrar estrutura de arquivos
echo ""
echo "=== ESTRUTURA DE ARQUIVOS ==="
echo "permutations/:"
ls -la permutations/
echo ""
echo "superstrings/:"
ls -la superstrings/
