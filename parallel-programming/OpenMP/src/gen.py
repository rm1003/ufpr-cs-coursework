import random
import sys

def gerar_strings_unicas(n, min_len=5, max_len=15):
    strings = set()
    caracteres = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
    
    while len(strings) < n:
        tamanho = random.randint(min_len, max_len)
        nova_string = ''.join(random.choices(caracteres, k=tamanho))
        strings.add(nova_string)
    
    return list(strings)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Uso: python gerador_strings.py <quantidade>")
        sys.exit(1)
    
    try:
        n = int(sys.argv[1])
    except ValueError:
        print("Erro: O número de strings deve ser um inteiro.")
        sys.exit(1)
    
    if n <= 0:
        print("Erro: O número de strings deve ser maior que zero.")
        sys.exit(1)
    
    strings = gerar_strings_unicas(n)
    
    # Imprime no formato solicitado
    print(n)
    for s in strings:
        print(s)
