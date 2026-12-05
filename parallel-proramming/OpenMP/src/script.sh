#!/bin/bash

# Programas

make ssp
make openmp

# Programas
SEQ_PROG="./s_ssp"
PAR_PROG="./p_ssp"
INPUT_DIR="./input"
VERIFICADOR="python verificador.py"
OUTPUT_FILE="resultados_pilheira1.csv"

# Verifica se os programas existem
if [ ! -f "$SEQ_PROG" ] || [ ! -f "$PAR_PROG" ]; then
    echo "ERRO: Programas s_ssp ou p_ssp não encontrados!"
    exit 1
fi

# Verifica se o diretório de input existe
if [ ! -d "$INPUT_DIR" ]; then
    echo "ERRO: Diretório $INPUT_DIR não encontrado!"
    exit 1
fi

# Casos de teste
CASOS=("5K" "10K" "20K" "40K")
THREADS=(1 2 4 8 16)
REPS=20

# Cabeçalho do CSV
echo "caso,tipo,threads,execucao,superstring,tempo1,tempo2,tempo_paralelo,tempo_total,valido" > $OUTPUT_FILE

echo "Iniciando testes..."
echo "Resultados serão salvos em: $OUTPUT_FILE"

# Teste sequencial
for caso in "${CASOS[@]}"; do
    input_file="$INPUT_DIR/$caso.txt"
    
    # Verifica se o arquivo de input existe
    if [ ! -f "$input_file" ]; then
        echo "ERRO: Arquivo $input_file não encontrado! Pulando caso..."
        continue
    fi
    
    echo "=== Caso: $caso (Sequencial) ==="
    for ((i=1; i<=REPS; i++)); do
        echo -n "Execução $i/$REPS... "
        
        # Executa programa sequencial
        $SEQ_PROG < "$input_file" > saida_temp.txt 2>/dev/null
        
        # Verifica se a execução foi bem sucedida
        if [ $? -ne 0 ] || [ ! -f "saida_temp.txt" ]; then
            echo "ERRO"
            echo "$caso,sequencial,1,$i,,0,0,0,0,ERRO_EXECUCAO" >> $OUTPUT_FILE
            continue
        fi
        
        # Extrai resultados de forma segura
        superstring=$(head -n 1 saida_temp.txt 2>/dev/null || echo "")
        tempo1=$(sed -n '2p' saida_temp.txt 2>/dev/null || echo "0")
        tempo2=$(sed -n '3p' saida_temp.txt 2>/dev/null || echo "0")
        tempo_paralelo=$(sed -n '4p' saida_temp.txt 2>/dev/null || echo "0")
        tempo_total=$(sed -n '5p' saida_temp.txt 2>/dev/null || echo "0")
        
        # Verifica se está correto (sem imprimir na tela)
        if $VERIFICADOR "$input_file" saida_temp.txt > /dev/null 2>&1; then
            valido="OK"
            echo "concluído"
        else
            valido="ERRO"
            echo "ERRO"
        fi
        
        # Salva no CSV (incluindo a superstring completa)
        echo "$caso,sequencial,1,$i,\"$superstring\",$tempo1,$tempo2,$tempo_paralelo,$tempo_total,$valido" >> $OUTPUT_FILE
    done
    echo
done

# Teste paralelo
for threads in "${THREADS[@]}"; do
    for caso in "${CASOS[@]}"; do
        input_file="$INPUT_DIR/$caso.txt"
        
        # Verifica se o arquivo de input existe
        if [ ! -f "$input_file" ]; then
            echo "ERRO: Arquivo $input_file não encontrado! Pulando caso..."
            continue
        fi
        
        echo "=== Caso: $caso - Threads: $threads ==="
        for ((i=1; i<=REPS; i++)); do
            echo -n "Execução $i/$REPS... "

            export OMP_NUM_THREADS=$threads
            
            # Executa programa paralelo
            $PAR_PROG $threads < "$input_file" > saida_temp.txt 2>/dev/null
            
            # Verifica se a execução foi bem sucedida
            if [ $? -ne 0 ] || [ ! -f "saida_temp.txt" ]; then
                echo "ERRO"
                echo "$caso,paralelo,$threads,$i,,0,0,0,0,ERRO_EXECUCAO" >> $OUTPUT_FILE
                continue
            fi
            
            # Extrai resultados de forma segura
            superstring=$(head -n 1 saida_temp.txt 2>/dev/null || echo "")
            tempo1=$(sed -n '2p' saida_temp.txt 2>/dev/null || echo "0")
            tempo2=$(sed -n '3p' saida_temp.txt 2>/dev/null || echo "0")
            tempo_paralelo=$(sed -n '4p' saida_temp.txt 2>/dev/null || echo "0")
            tempo_total=$(sed -n '5p' saida_temp.txt 2>/dev/null || echo "0")
            
            # Verifica se está correto (sem imprimir na tela)
            if $VERIFICADOR "$input_file" saida_temp.txt > /dev/null 2>&1; then
                valido="OK"
                echo "concluído"
            else
                valido="ERRO"
                echo "ERRO"
            fi
            
            # Salva no CSV (incluindo a superstring completa)
            echo "$caso,paralelo,$threads,$i,\"$superstring\",$tempo1,$tempo2,$tempo_paralelo,$tempo_total,$valido" >> $OUTPUT_FILE
        done
        echo
    done
done

# Limpeza
rm -f saida_temp.txt
echo "Todos os testes concluídos!"
echo "Resultados salvos em: $OUTPUT_FILE"
