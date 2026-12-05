from abc import ABC, abstractmethod
from database import JsonDatabase
from usuario import TipoUsuario


class Equipe:
    def __init__(self, equipe_id, nome, membros_ids=None):
        self.equipe_id = str(equipe_id)
        self.nome = str(nome)
        if membros_ids is None:
            self.membros_ids = []
        else:
            self.membros_ids = [str(m) for m in membros_ids]

    def adicionarMembro(self, membro_id):
        membro_id_str = str(membro_id)
        if membro_id_str not in self.membros_ids:
            self.membros_ids.append(membro_id_str)

    def possuiProjeto(self, lista_projetos):
        for projeto in lista_projetos:
            if projeto.equipe_id == self.equipe_id:
                return True
        return False

    def to_dict(self):
        return {
            "equipe_id": self.equipe_id,
            "nome": self.nome,
            "membros_ids": self.membros_ids
        }

    def from_dict(dados):
        return Equipe(
            dados["equipe_id"],
            dados["nome"],
            dados.get("membros_ids", [])
        )


class EquipeRepository(ABC):
    @abstractmethod
    def buscarPorId(self, equipeId):
        pass

    @abstractmethod
    def salvar(self, equipe):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonEquipeRepository(EquipeRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, equipeId):
        dados = self.db.ler_tudo()
        for item in dados.get("equipes", []):
            if item.get("equipe_id") == str(equipeId):
                return Equipe.from_dict(item)
        return None

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("equipes", []):
            resultado.append(Equipe.from_dict(item))
        return resultado

    def salvar(self, equipe):
        dados = self.db.ler_tudo()
        equipes = dados.get("equipes", [])
        atualizado = False
        for i in range(len(equipes)):
            if equipes[i].get("equipe_id") == equipe.equipe_id:
                equipes[i] = equipe.to_dict()
                atualizado = True
                break
        if not atualizado:
            equipes.append(equipe.to_dict())
        dados["equipes"] = equipes
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("equipes", "equipe_id")


class EquipeService:
    def __init__(self, equipe_repo, usuario_repo, hackathon_repo):
        self.equipe_repo = equipe_repo
        self.usuario_repo = usuario_repo
        self.hackathon_repo = hackathon_repo

    def criarEquipe(self, nome, membrosIds):
        if nome is None or str(nome).strip() == "":
            raise Exception("Nome da equipe eh obri8gatorio.")
        if membrosIds is None or len(membrosIds) == 0:
            raise Exception("A equipe deve possuir um ou mais integrantes.")
        todas_equipes = self.equipe_repo.listarTodos()
        membros_validados = []
        for mid in membrosIds:
            mid_str = str(mid).strip()
            usuario = self.usuario_repo.buscarPorId(mid_str)
            if usuario is None:
                raise Exception("Usuario participante nao encontrado: " + mid_str)
            if usuario.tipo != TipoUsuario.PARTICIPANTE:
                raise Exception("Usuario informado nao ehh participante: " + usuario.nome)
            for eq in todas_equipes:
                if mid_str in eq.membros_ids:
                    raise Exception("O participantef " + usuario.nome + " ja possui vinculo com outra equipe.")
            if mid_str not in membros_validados:
                membros_validados.append(mid_str)

        novo_id = self.equipe_repo.gerarNovoId()
        nova_equipe = Equipe(novo_id, nome.strip(), membros_validados)
        self.equipe_repo.salvar(nova_equipe)
        return nova_equipe.equipe_id

    def inscreverEquipe(self, hackathonId, equipeId):
        hackathon = self.hackathon_repo.buscarPorId(hackathonId)
        if hackathon is None:
            raise Exception("Hackathon nao encontrado!!!.")
        equipe = self.equipe_repo.buscarPorId(equipeId)
        if equipe is None:
            raise Exception("Equipe nao encontrada.")
        if str(equipeId) in hackathon.equipes_ids:
            raise Exception("A equipe indicada ja esta inscrita neste hackathon.")
        if not hackathon.temVagas():
            raise Exception("Sem vagas nesse hackathonm.")
        hackathon.equipes_ids.append(str(equipeId))
        self.hackathon_repo.salvar(hackathon)

    def buscarPorId(self, equipeId):
        equipe = self.equipe_repo.buscarPorId(equipeId)
        if equipe is None:
            raise Exception("Equipe nao encontrada com o ID fornecido.")
        return equipe

    def listarTodos(self):
        return self.equipe_repo.listarTodos()
