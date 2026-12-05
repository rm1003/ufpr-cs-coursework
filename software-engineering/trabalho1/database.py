import json
import os

class JsonDatabase:
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.inicializar()

    def inicializar(self):
        if not os.path.exists(self.arquivo):
            dados = {
                "usuarios": [],
                "hackathons": [],
                "equipes": [],
                "projetos": [],
                "mentorias": [],
                "avaliacoes": []
            }
            self.salvar_tudo(dados)

    def ler_tudo(self):
        self.inicializar()
        with open(self.arquivo, "r", encoding="utf-8") as arq:
            try:
                return json.load(arq)
            except json.JSONDecodeError:
                return {
                    "usuarios": [],
                    "hackathons": [],
                    "equipes": [],
                    "projetos": [],
                    "mentorias": [],
                    "avaliacoes": []
                }

    def salvar_tudo(self, dados):
        with open(self.arquivo, "w", encoding="utf-8") as arq:
            json.dump(dados, arq, indent=4)

    def gerar_id(self, tabela, campo_id):
        dados = self.ler_tudo()
        lista = dados.get(tabela, [])
        maior = 0
        for item in lista:
            valor = item.get(campo_id, "0")
            try:
                numero = int(valor)
                if numero > maior:
                    maior = numero
            except ValueError:
                pass
        return str(maior + 1)
