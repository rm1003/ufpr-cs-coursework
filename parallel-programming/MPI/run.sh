#!/bin/bash
# Script para organizar a execução dos testes

echo "=== EXECUTOR DE TESTES MPI ==="

# Compila
echo "Compilando..."
make

# Lista arquivos de input
echo "Arquivos de teste encontrados:"
ls input/*.txt

# Submete job
echo ""
echo "Submetendo job para Slurm..."
sbatch 1node.sbatch

echo ""
echo "Os resultados serão salvos em: resultados_<nome_arquivo>.txt"
