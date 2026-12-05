#!/bin/sh
#SBATCH -p cpu
#SBATCH --nodes=1
#SBATCH --ntasks=3
#SBATCH --job-name=ssp_1node_phys
#SBATCH --output=ssp_1node_phys_%j.txt
#SBATCH --error=ssp_1node_phys_%j.txt
#SBATCH --exclusive

make

echo "=== TESTE HÍBRIDO MPI + OpenMP - 1 NÓ (3 núcleos físicos) ==="
echo "Nós alocados: $SLURM_JOB_NODELIST"
echo "Início: $(date)"
echo ""

# Lista de arquivos de entrada
INPUT_FILES="input/2.5K.txt input/5K.txt input/10K.txt input/20K.txt"

# Configurações otimizadas para núcleos físicos
echo "1 3" > /tmp/configs.txt    # 1 processo + 3 threads (máximo físico)
echo "3 1" >> /tmp/configs.txt   # 3 processos + 1 thread cada
echo "1 2" >> /tmp/configs.txt   # 1 processo + 2 threads
echo "2 1" >> /tmp/configs.txt   # 2 processos + 1 thread cada
echo "1 1" >> /tmp/configs.txt   # 1 processo + 1 thread (baseline)

while IFS=' ' read -r num_procs num_threads; do
    echo "=========================================="
    echo "MPI: $num_procs processos, OpenMP: $num_threads threads/processo"
    echo "Total de threads no nó: $((num_procs * num_threads))"
    echo "=========================================="
    echo ""

    for input_file in $INPUT_FILES; do
        if [ -f "$input_file" ]; then
            filename=$(basename "$input_file" .txt)
            echo "--- Arquivo: $filename ---"

            run=1
            while [ $run -le 20 ]; do
                echo "Execução $run de 20:"
                echo "Comando: mpirun -np $num_procs ./ssp < $input_file"

                export OMP_NUM_THREADS=$num_threads
                export OMP_PLACES=cores
                export OMP_PROC_BIND=close

                mpirun -np $num_procs ./ssp < "$input_file"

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
