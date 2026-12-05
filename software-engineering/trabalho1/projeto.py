from abc import ABC, abstractmethod
from database import JsonDatabase


class Projeto:
    def __init__(self, projeto_id, equipe_id, hackathon_id, titulo, descricao, area_tematica, pontuacao_final=0.0, posicao_ranking=None):
        self.projeto_id = str(projeto_id)
        self.equipe_id = str(equipe_id)
        self.hackathon_id = str(hackathon_id)
        self.titulo = str(titulo)
        self.descricao = str(descricao)
        self.area_tematica = str(area_tematica)
        self.pontuacao_final = float(pontuacao_final)
        self.posicao_ranking = posicao_ranking

    def calcularMedia(self, lista_avaliacoes):
        if len(lista_avaliacoes) == 0:
            self.pontuacao_final = 0.0
            return 0.0
        soma = 0.0

        for avaliacao in lista_avaliacoes:
            soma = soma + avaliacao.nota

        media = soma / len(lista_avaliacoes)
        self.pontuacao_final = round(media, 2)
        return self.pontuacao_final

    def to_dict(self):
        return {
            "projeto_id": self.projeto_id,
            "equipe_id": self.equipe_id,
            "hackathon_id": self.hackathon_id,
            "titulo": self.titulo,
            "descricao": self.descricao,
            "area_tematica": self.area_tematica,
            "pontuacao_final": self.pontuacao_final,
            "posicao_ranking": self.posicao_ranking
        }

    def from_dict(dados):
        return Projeto(
            dados["projeto_id"],
            dados["equipe_id"],
            dados["hackathon_id"],
            dados["titulo"],
            dados["descricao"],
            dados["area_tematica"],
            dados.get("pontuacao_final", 0.0),
            dados.get("posicao_ranking", None)
        )


class ProjetoRepository(ABC):
    @abstractmethod
    def buscarPorId(self, projetoId):
        pass

    @abstractmethod
    def salvar(self, projeto):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonProjetoRepository(ProjetoRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, projetoId):
        dados = self.db.ler_tudo()
        for item in dados.get("projetos", []):
            if item.get("projeto_id") == str(projetoId):
                return Projeto.from_dict(item)

        return None

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()

        for item in dados.get("projetos", []):
            resultado.append(Projeto.from_dict(item))

        return resultado

    def salvar(self, projeto):
        dados = self.db.ler_tudo()
        projetos = dados.get("projetos", [])
        atualizado = False

        for i in range(len(projetos)):
            if projetos[i].get("projeto_id") == projeto.projeto_id:
                projetos[i] = projeto.to_dict()
                atualizado = True
                break

        if not atualizado:
            projetos.append(projeto.to_dict())

        dados["projetos"] = projetos
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("projetos", "projeto_id")


class ProjetoService:
    def __init__(self, projeto_repo, equipe_repo, hackathon_repo):
        self.projeto_repo = projeto_repo
        self.equipe_repo = equipe_repo
        self.hackathon_repo = hackathon_repo

    def registrarProjeto(self, hackathonId, equipeId, titulo, descricao, areaTematica):
        hackathon = self.hackathon_repo.buscarPorId(hackathonId)
        if hackathon is None:
            raise Exception("Hackathon nao encontrado.")

        equipe = self.equipe_repo.buscarPorId(equipeId)
        if equipe is None:
            raise Exception("Equipe nao encontrada.")

        if str(equipeId) not in hackathon.equipes_ids:
            raise Exception("A equipe nao esta inscrita neste hackathon.")

        for pid in hackathon.projetos_ids:
            proj = self.projeto_repo.buscarPorId(pid)
            if proj is not None and proj.equipe_id == str(equipeId):
                raise Exception("A equipe ja possui um projeto registrado neste hackathon.")

        if titulo is None or str(titulo).strip() == "":
            raise Exception("Titulo eh campo obrigatorio.")

        if descricao is None or str(descricao).strip() == "":
            raise Exception("Descricao ehh campo obrigatorio.")

        if areaTematica is None or str(areaTematica).strip() == "":
            raise Exception("Areaa tematica e campo obrigatorio.")

        novo_id = self.projeto_repo.gerarNovoId()
        novo_projeto = Projeto(
            novo_id,
            str(equipeId),
            str(hackathonId),
            titulo.strip(),
            descricao.strip(),
            areaTematica.strip(),
            0.0,
            None
        )

        self.projeto_repo.salvar(novo_projeto)
        hackathon.projetos_ids.append(novo_id)
        self.hackathon_repo.salvar(hackathon)
        return novo_projeto.projeto_id

    def buscarPorId(self, projetoId):
        projeto = self.projeto_repo.buscarPorId(projetoId)
        if projeto is None:
            raise Exception("Projeto nao encontrado com o ID fornecido.")

        return projeto

    def listarTodos(self):
        return self.projeto_repo.listarTodos()
