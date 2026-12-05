from abc import ABC, abstractmethod
from database import JsonDatabase
from usuario import TipoUsuario


class Avaliacao:
    def __init__(self, avaliacao_id, jurado_id, projeto_id, nota, comentario):
        self.avaliacao_id = str(avaliacao_id)
        self.jurado_id = str(jurado_id)
        self.projeto_id = str(projeto_id)
        self.nota = float(nota)
        self.comentario = str(comentario)

    def validarNota(self):
        if 0.0 <= self.nota <= 10.0:
            return True
        return False

    def to_dict(self):
        return {
            "avaliacao_id": self.avaliacao_id,
            "jurado_id": self.jurado_id,
            "projeto_id": self.projeto_id,
            "nota": self.nota,
            "comentario": self.comentario
        }

    def from_dict(dados):
        return Avaliacao(
            dados["avaliacao_id"],
            dados["jurado_id"],
            dados["projeto_id"],
            dados["nota"],
            dados["comentario"]
        )


class AvaliacaoRepository(ABC):
    @abstractmethod
    def buscarPorId(self, avaliacaoId):
        pass

    @abstractmethod
    def salvar(self, avaliacao):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonAvaliacaoRepository(AvaliacaoRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, avaliacaoId):
        dados = self.db.ler_tudo()
        for item in dados.get("avaliacoes", []):
            if item.get("avaliacao_id") == str(avaliacaoId):
                return Avaliacao.from_dict(item)
        return None

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("avaliacoes", []):
            resultado.append(Avaliacao.from_dict(item))
        return resultado

    def salvar(self, avaliacao):
        dados = self.db.ler_tudo()
        avaliacoes = dados.get("avaliacoes", [])
        atualizado = False
        for i in range(len(avaliacoes)):
            if avaliacoes[i].get("avaliacao_id") == avaliacao.avaliacao_id:
                avaliacoes[i] = avaliacao.to_dict()
                atualizado = True
                break
        if not atualizado:
            avaliacoes.append(avaliacao.to_dict())
        dados["avaliacoes"] = avaliacoes
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("avaliacoes", "avaliacao_id")


class AvaliacaoService:
    def __init__(self, avaliacao_repo, usuario_repo, projeto_repo):
        self.avaliacao_repo = avaliacao_repo
        self.usuario_repo = usuario_repo
        self.projeto_repo = projeto_repo

    def avaliarProjeto(self, juradoId, projetoId, nota, comentario):
        jurado = self.usuario_repo.buscarPorId(juradoId)
        if jurado is None:
            raise Exception("Jurado nao encontrado.")

        if jurado.tipo != TipoUsuario.JURADO:
            raise Exception("O usuario informado nao possuui papel de Jurado.")
        projeto = self.projeto_repo.buscarPorId(projetoId)

        if projeto is None:
            raise Exception("Projeto nao encontrado.")

        try:
            nota_num = float(nota)
        except ValueError:
            raise Exception("A nota informada deve ser um numero")

        if comentario is None or str(comentario).strip() == "":
            raise Exception("Comentario eh campo obrigatorio.")
        todas_avaliacoes = self.avaliacao_repo.listarTodos()
        for av in todas_avaliacoes:
            if av.projeto_id == str(projetoId) and av.jurado_id == str(juradoId):
                raise Exception("O jurado ja registrou uma avaliacao para este projeto.")

        novo_id = self.avaliacao_repo.gerarNovoId()
        nova_avaliacao = Avaliacao(
            novo_id,
            str(juradoId),
            str(projetoId),
            nota_num,
            comentario.strip()
        )

        if not nova_avaliacao.validarNota():
            raise Exception("Nota fora do intervalo permitido [0.0 a 10.0].")

        self.avaliacao_repo.salvar(nova_avaliacao)
        return nova_avaliacao.avaliacao_id

    def buscarPorId(self, avaliacaoId):
        avaliacao = self.avaliacao_repo.buscarPorId(avaliacaoId)
        if avaliacao is None:
            raise Exception("Avaliacao nao encontrada com o ID fornecido.")
        return avaliacao

    def listarTodos(self):
        return self.avaliacao_repo.listarTodos()
