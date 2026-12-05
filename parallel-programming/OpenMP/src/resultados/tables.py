import pandas as pd
import numpy as np

# === 1. Carregar o CSV original ===
df = pd.read_csv('resultados_experimento.csv')

# === 2. Garantir que threads seja numérico ===
df['threads'] = pd.to_numeric(df['threads'], errors='coerce')

# === 3. Substituir "sequencial" por 0 threads ===
df.loc[df['tipo'] == 'sequencial', 'threads'] = 0

# === 4. Calcular speedup individual para cada execução ===

# Obter tempos sequenciais médios por caso
tempos_seq = df[df['threads'] == 0].groupby('caso')['tempo_total'].mean().reset_index()
tempos_seq = tempos_seq.rename(columns={'tempo_total': 'tempo_seq'})

# Juntar com DataFrame principal
df_completo = df.merge(tempos_seq, on='caso', how='left')

# Calcular speedup individual
df_completo['speedup'] = df_completo['tempo_seq'] / df_completo['tempo_total']
df_completo.loc[df_completo['threads'] == 0, 'speedup'] = 1.0

# Calcular eficiência individual
df_completo['eficiencia'] = df_completo['speedup'] / df_completo['threads']
df_completo.loc[df_completo['threads'] == 0, 'eficiencia'] = 1.0

# === 5. Agrupar por caso e threads para estatísticas ===
stats = df_completo.groupby(['caso', 'threads']).agg(
    media_total=('tempo_total', 'mean'),
    desvio_total=('tempo_total', 'std'),
    media_speedup=('speedup', 'mean'),
    desvio_speedup=('speedup', 'std'),
    media_eficiencia=('eficiencia', 'mean'),
    desvio_eficiencia=('eficiencia', 'std')
).reset_index()

# === 6. Formatar como string "media ± desvio" ===

# Tempo total
stats['total_formatado'] = stats['media_total'].round(4).astype(str) + " ± " + stats['desvio_total'].round(4).astype(str)

# Speedup
stats['speedup_formatado'] = stats['media_speedup'].round(4).astype(str) + " ± " + stats['desvio_speedup'].round(4).astype(str)

# Eficiência
stats['eficiencia_formatada'] = stats['media_eficiencia'].round(4).astype(str) + " ± " + stats['desvio_eficiencia'].round(4).astype(str)

# === 7. Pivotar tabelas ===

# Tempo total
tabela_total = stats.pivot(index='caso', columns='threads', values='total_formatado')
tabela_total = tabela_total.rename(columns={0: 'sequencial', 1: '1', 2: '2', 4: '4', 8: '8', 16: '16'})
tabela_total = tabela_total[['sequencial', '1', '2', '4', '8', '16']]
tabela_total.to_csv('tabela_tempo_total.csv')

# Speedup
tabela_speedup = stats.pivot(index='caso', columns='threads', values='speedup_formatado')
tabela_speedup = tabela_speedup.rename(columns={0: 'sequencial', 1: '1', 2: '2', 4: '4', 8: '8', 16: '16'})
tabela_speedup = tabela_speedup[['sequencial', '1', '2', '4', '8', '16']]
tabela_speedup.to_csv('tabela_speedup.csv')

# Eficiência
tabela_eficiencia = stats.pivot(index='caso', columns='threads', values='eficiencia_formatada')
tabela_eficiencia = tabela_eficiencia.rename(columns={0: 'sequencial', 1: '1', 2: '2', 4: '4', 8: '8', 16: '16'})
tabela_eficiencia = tabela_eficiencia[['sequencial', '1', '2', '4', '8', '16']]
tabela_eficiencia.to_csv('tabela_eficiencia.csv')

print("✅ Arquivos gerados: tabela_tempo_total.csv, tabela_speedup.csv, tabela_eficiencia.csv")
