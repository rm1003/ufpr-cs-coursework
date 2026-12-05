import pandas as pd
import numpy as np

# Carregar dados do arquivo CSV
df = pd.read_csv('resultados_experimento.csv')

# Função para calcular S e P para cada execução individual
def calcular_fracoes_por_execucao(df):
    resultados_detalhados = []
    
    # Para cada caso de teste
    for caso in df['caso'].unique():
        caso_df = df[df['caso'] == caso]
        
        # Para cada número de execução (1, 2, 3)
        for execucao in caso_df['execucao'].unique():
            exec_df = caso_df[caso_df['execucao'] == execucao]
            
            # Encontrar o tempo sequencial (threads=1) para esta execução
            tempo_seq = exec_df[exec_df['threads'] == 1]['tempo_total'].values[0]
            
            # Para cada configuração de threads paralelas
            for threads in [2, 4, 8, 16]:
                tempo_par = exec_df[exec_df['threads'] == threads]['tempo_total'].values[0]
                
                # Calcular S (fração sequencial)
                S = ((tempo_par * threads / tempo_seq) - 1) / (threads - 1)
                P = 1 - S  # Fração paralela
                
                resultados_detalhados.append({
                    'caso': caso,
                    'execucao': execucao,
                    'threads': threads,
                    'tempo_sequencial': tempo_seq,
                    'tempo_paralelo': tempo_par,
                    'fracao_sequencial': S,
                    'fracao_paralela': P,
                    'fracao_sequencial_percent': round(S * 100, 4),
                    'fracao_paralela_percent': round(P * 100, 4)
                })
    
    return pd.DataFrame(resultados_detalhados)

# Calcular resultados detalhados por execução
resultados_detalhados = calcular_fracoes_por_execucao(df)

# Salvar resultados detalhados em CSV
resultados_detalhados.to_csv('fracoes_sequencial_paralela_detalhado.csv', index=False)

# Calcular médias por caso e threads para tabela resumo
resumo = resultados_detalhados.groupby(['caso', 'threads']).agg({
    'fracao_sequencial_percent': 'mean',
    'fracao_paralela_percent': 'mean'
}).reset_index()

resumo['fracao_sequencial_percent'] = resumo['fracao_sequencial_percent'].round(2)
resumo['fracao_paralela_percent'] = resumo['fracao_paralela_percent'].round(2)

# Salvar tabela resumo em CSV
resumo.to_csv('fracoes_sequencial_paralela_resumo.csv', index=False)

# Calcular speedup teórico pela Lei de Amdahl
S_media_global = resultados_detalhados['fracao_sequencial'].mean()
P_media_global = 1 - S_media_global

print(f"Fração sequencial média global: {S_media_global:.4f} ({S_media_global*100:.2f}%)")
print(f"Fração paralela média global: {P_media_global:.4f} ({P_media_global*100:.2f}%)")

# Calcular speedup teórico para diferentes números de threads
threads_config = [2, 4, 8, 16, 1000]  # 1000 representa ∞
speedup_teorico = []

for n in threads_config:
    if n == 1000:  # Speedup máximo teórico
        speedup = 1 / S_media_global
        threads_label = '∞'
    else:
        speedup = 1 / (S_media_global + (P_media_global / n))
        threads_label = str(n)
    
    speedup_teorico.append({
        'threads': threads_label,
        'speedup_teorico': round(speedup, 3)
    })

speedup_df = pd.DataFrame(speedup_teorico)
speedup_df.to_csv('speedup_teorico_amdahl.csv', index=False)

print("\nArquivos gerados:")
print("1. fracoes_sequencial_paralela_detalhado.csv - Resultados detalhados por execução")
print("2. fracoes_sequencial_paralela_resumo.csv - Tabela resumo por caso e threads")
print("3. speedup_teorico_amdahl.csv - Speedup teórico pela Lei de Amdahl")

# Mostrar preview dos resultados
print("\nPreview da tabela resumo:")
print(resumo.to_string(index=False))

print("\nPreview do speedup teórico:")
print(speedup_df.to_string(index=False))
