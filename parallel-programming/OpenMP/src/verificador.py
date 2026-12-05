import sys

def main():
    if len(sys.argv) != 3:
        print("Uso: python verificador.py <arquivo_entrada> <arquivo_saida>")
        sys.exit(1)
    
    try:
        # Lê strings de entrada
        with open(sys.argv[1], 'r') as f:
            n = int(f.readline().strip())
            strings_entrada = [f.readline().strip() for _ in range(n)]
        
        # Lê apenas a primeira linha do arquivo de saída (superstring)
        with open(sys.argv[2], 'r') as f:
            superstring = f.readline().strip()
        
        # Verifica se todas as strings estão contidas
        for s in strings_entrada:
            if s not in superstring:
                sys.exit(1)  # Retorna código de erro
        
        print("OK")  # Retorna sucesso
        
    except Exception:
        sys.exit(1)  # Retorna código de erro em caso de exceção

if __name__ == "__main__":
    main()
