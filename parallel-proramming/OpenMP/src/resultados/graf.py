import matplotlib.pyplot as plt
import numpy as np

# Configurações dos gráficos
plt.rcParams['font.size'] = 10
plt.rcParams['figure.autolayout'] = True

# Dados das tabelas
casos = ['5K', '10K', '20K', '40K']
threads = [1, 2, 4, 8, 16]
cores = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728']

# Dados de speedup experimental (médias)
speedup_exp = {
    '5K': [1.0, 1.8471, 3.4284, 3.4565, 3.1141],
    '10K': [1.0, 1.8601, 3.4695, 3.3634, 3.4232],
    '20K': [1.0, 1.8515, 3.4458, 3.3483, 3.3556],
    '40K': [1.0, 1.8559, 3.4514, 3.4624, 3.6110]
}

# Dados de eficiência experimental (médias)
eficiencia_exp = {
    '5K': [1.0, 0.9235, 0.8571, 0.4321, 0.1946],
    '10K': [1.0, 0.9300, 0.8674, 0.4204, 0.2140],
    '20K': [1.0, 0.9257, 0.8615, 0.4185, 0.2097],
    '40K': [1.0, 0.9280, 0.8628, 0.4328, 0.2257]
}

# Dados de speedup teórico
speedup_teorico = {
    '5K': [1.0, 1.738, 2.755, 3.894, 4.909],
    '10K': [1.0, 1.751, 2.804, 4.011, 5.110],
    '20K': [1.0, 1.745, 2.782, 3.958, 5.019],
    '40K': [1.0, 1.759, 2.837, 4.089, 5.246]
}

# Dados de frações sequenciais
fracoes_sequenciais = {
    '5K': [100.0, 8.28, 5.56, 18.78, 27.62],
    '10K': [100.0, 7.52, 5.10, 19.69, 24.52],
    '20K': [100.0, 8.02, 5.36, 19.85, 25.12],
    '40K': [100.0, 7.76, 5.30, 18.73, 22.87]
}

# GRÁFICO 1: Speedup Experimental
plt.figure(figsize=(8, 6))
for i, caso in enumerate(casos):
    plt.plot(threads[1:], speedup_exp[caso][1:], marker='o', linewidth=2, 
             label=f'{caso}', color=cores[i], markersize=6)

# Linha ideal
plt.plot(threads[1:], threads[1:], 'k--', label='Ideal (Linear)', alpha=0.7, linewidth=1.5)

plt.xlabel('Número de Threads')
plt.ylabel('Speedup')
plt.title('Speedup Experimental vs Número de Threads')
plt.legend()
plt.grid(True, alpha=0.3)
plt.xticks(threads[1:])
plt.ylim(0, 6)
plt.savefig('speedup_experimental.png', dpi=300, bbox_inches='tight')
plt.close()

# GRÁFICO 2: Eficiência Experimental
plt.figure(figsize=(8, 6))
for i, caso in enumerate(casos):
    plt.plot(threads[1:], eficiencia_exp[caso][1:], marker='s', linewidth=2, 
             label=caso, color=cores[i], markersize=6)

plt.axhline(y=1, color='k', linestyle='--', alpha=0.7, linewidth=1.5, label='Ideal (100%)')
plt.xlabel('Número de Threads')
plt.ylabel('Eficiência')
plt.title('Eficiência Experimental vs Número de Threads')
plt.legend()
plt.grid(True, alpha=0.3)
plt.xticks(threads[1:])
plt.ylim(0, 1.1)
plt.savefig('eficiencia_experimental.png', dpi=300, bbox_inches='tight')
plt.close()

# GRÁFICO 3: Comparação Speedup Teórico vs Experimental
fig, axes = plt.subplots(2, 2, figsize=(12, 10))
axes = axes.flatten()

for i, caso in enumerate(casos):
    ax = axes[i]
    
    # Speedup teórico (excluindo thread 1)
    ax.plot(threads[1:], speedup_teorico[caso][1:], 'b--', label='Teórico', linewidth=2, markersize=5)
    
    # Speedup experimental (excluindo thread 1)
    ax.plot(threads[1:], speedup_exp[caso][1:], 'r-', label='Experimental', linewidth=2, markersize=5, marker='o')
    
    # Linha ideal
    ax.plot(threads[1:], threads[1:], 'k:', label='Ideal', alpha=0.7, linewidth=1)
    
    ax.set_xlabel('Número de Threads')
    ax.set_ylabel('Speedup')
    ax.set_title(f'Caso {caso} - Speedup Teórico vs Experimental')
    ax.legend()
    ax.grid(True, alpha=0.3)
    ax.set_xticks(threads[1:])
    ax.set_ylim(0, 6)

plt.tight_layout()
plt.savefig('comparacao_teorico_experimental.png', dpi=300, bbox_inches='tight')
plt.close()

# GRÁFICO 4: Fração Sequencial vs Número de Threads
plt.figure(figsize=(8, 6))
for i, caso in enumerate(casos):
    plt.plot(threads[1:], fracoes_sequenciais[caso][1:], marker='^', linewidth=2, 
             label=caso, color=cores[i], markersize=6)

plt.xlabel('Número de Threads')
plt.ylabel('Fração Sequencial (%)')
plt.title('Fração Sequencial vs Número de Threads')
plt.legend()
plt.grid(True, alpha=0.3)
plt.xticks(threads[1:])
plt.ylim(0, 35)
plt.savefig('fracao_sequencial.png', dpi=300, bbox_inches='tight')
plt.close()

# GRÁFICO 5: Comparação Consolidada Teórico vs Experimental
plt.figure(figsize=(10, 7))
for i, caso in enumerate(casos):
    # Speedup teórico (linha tracejada)
    plt.plot(threads[1:], speedup_teorico[caso][1:], '--', color=cores[i], 
             linewidth=1.5, label=f'{caso} (Teórico)', alpha=0.8)
    # Speedup experimental (linha sólida)
    plt.plot(threads[1:], speedup_exp[caso][1:], '-', color=cores[i], 
             linewidth=2, label=f'{caso} (Experimental)', marker='o', markersize=4)

plt.plot(threads[1:], threads[1:], 'k-', label='Ideal', alpha=0.5, linewidth=1)
plt.xlabel('Número de Threads')
plt.ylabel('Speedup')
plt.title('Comparação Consolidada: Speedup Teórico vs Experimental')
plt.legend(fontsize=9, ncol=2)
plt.grid(True, alpha=0.3)
plt.xticks(threads[1:])
plt.ylim(0, 6)
plt.savefig('comparacao_consolidada.png', dpi=300, bbox_inches='tight')
plt.close()

print("Gráficos gerados com sucesso!")
print("1. speedup_experimental.png")
print("2. eficiencia_experimental.png") 
print("3. comparacao_teorico_experimental.png")
print("4. fracao_sequencial.png")
print("5. comparacao_consolidada.png")
