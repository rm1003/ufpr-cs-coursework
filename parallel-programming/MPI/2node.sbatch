#!/bin/sh
#SBATCH -p cpu
#SBATCH --nodes=2
#SBATCH --ntasks=6
#SBATCH --job-name=ssp_2nodes
#SBATCH --output=ssp_2nodes_phys_%j.txt
#SBATCH --error=ssp_2nodes_phys_%j.txt
#SBATCH --exclusive

make

echo "=== TESTE HÍBRIDO MPI + OpenMP - 2 NÓS (3 núcleos físicos por nó) ==="
echo "Nós alocados: $SLURM_JOB_NODELIST"
echo "Início: $(date)"
echo ""

# Lista de arquivos de entrada
INPUT_FILES="input/2.5K.txt input/5K.txt input/10K.txt input/20K.txt"

# Configurações otimizadas para núcleos físicos (6 no total)
echo "2 3" > /tmp/configs.txt    # 1 processo por nó + 3 threads (6 threads totais)
echo "6 1" >> /tmp/configs.txt   # 3 processos por nó + 1 thread (6 processos totais)
echo "2 2" >> /tmp/configs.txt   # 1 processo por nó + 2 threads (4 threads totais)
echo "4 1" >> /tmp/configs.txt   # 2 processos por nó + 1 thread (4 processos totais)
echo "2 1" >> /tmp/configs.txt   # 1 processo por nó + 1 thread (2 processos totais - baseline)

while IFS=' ' read -r num_procs num_threads; do
    processes_per_node=$((num_procs / 2))
    
    echo "=========================================="
    echo "MPI: $num_procs processos, OpenMP: $num_threads threads/processo"
    echo "Distribuição: $processes_per_node processos por nó"
    echo "Total de threads por nó: $((processes_per_node * num_threads))"
    echo "Total de threads totais: $((num_procs * num_threads))"
    echo "=========================================="
    echo ""

    for input_file in $INPUT_FILES; do
        if [ -f "$input_file" ]; then
            filename=$(basename "$input_file" .txt)
            echo "--- Arquivo: $filename ---"

            run=1
            while [ $run -le 20 ]; do
                echo "Execução $run de 20:"
                echo "Comando: mpirun -np $num_procs --map-by ppr:${processes_per_node}:node ./ssp < $input_file"

                export OMP_NUM_THREADS=$num_threads
                export OMP_PLACES=cores
                export OMP_PROC_BIND=close

                mpirun -np $num_procs --map-by ppr:${processes_per_node}:node ./ssp < "$input_file"

                if [ $? -eq 0 ]; then
                    echo "✓ Sucesso - $num_procs processos, $num_threads threads"
                else
                    echo "✗ Falha - $num_procs processos, $num_threads threads"
                    exit 1
                fi
                echo "---"
                run=$((run + 1))
            done
            echo ""
        fi
    done
done < /tmp/configs.txt

rm -f /tmp/configs.txt

echo "Fim: $(date)"
echo "=== TODOS OS TESTES CONCLUÍDOS ==="
