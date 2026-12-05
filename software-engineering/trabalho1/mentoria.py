from abc import ABC, abstractmethod
from database import JsonDatabase
from usuario import TipoUsuario


class Mentoria:
    def __init__(self, mentoria_id, mentor_id, equipe_id, comentario):
        self.mentoria_id = str(mentoria_id)
        self.mentor_id = str(mentor_id)
        self.equipe_id = str(equipe_id)
        self.comentario = str(comentario)

    def to_dict(self):
        return {
            "mentoria_id": self.mentoria_id,
            "mentor_id": self.mentor_id,
            "equipe_id": self.equipe_id,
            "comentario": self.comentario
        }

    def from_dict(dados):
        return Mentoria(
            dados["mentoria_id"],
            dados["mentor_id"],
            dados["equipe_id"],
            dados["comentario"]
        )


class MentoriaRepository(ABC):
    @abstractmethod
    def buscarPorId(self, mentoriaId):
        pass

    @abstractmethod
    def salvar(self, mentoria):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonMentoriaRepository(MentoriaRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, mentoriaId):
        dados = self.db.ler_tudo()
        for item in dados.get("mentorias", []):
            if item.get("mentoria_id") == str(mentoriaId):
                return Mentoria.from_dict(item)
        return None

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("mentorias", []):
            resultado.append(Mentoria.from_dict(item))
        return resultado

    def salvar(self, mentoria):
        dados = self.db.ler_tudo()
        mentorias = dados.get("mentorias", [])
        atualizado = False
        for i in range(len(mentorias)):
            if mentorias[i].get("mentoria_id") == mentoria.mentoria_id:
                mentorias[i] = mentoria.to_dict()
                atualizado = True
                break
        if not atualizado:
            mentorias.append(mentoria.to_dict())
        dados["mentorias"] = mentorias
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("mentorias", "mentoria_id")


class MentoriaService:
    def __init__(self, mentoria_repo, usuario_repo, equipe_repo):
        self.mentoria_repo = mentoria_repo
        self.usuario_repo = usuario_repo
        self.equipe_repo = equipe_repo

    def registrarMentoria(self, mentorId, equipeId, comentario):
        mentor = self.usuario_repo.buscarPorId(mentorId)
        if mentor is None:
            raise Exception("Mentor nao encontrado.")
        if mentor.tipo != TipoUsuario.MENTOR:
            raise Exception("O usuario informado nao possui papel de Mentor.")
        equipe = self.equipe_repo.buscarPorId(equipeId)
        if equipe is None:
            raise Exception("Equipe nao encontrada.")
        if comentario is None or str(comentario).strip() == "":
            raise Exception("Comentario eh campo obrigatorio.")

        novo_id = self.mentoria_repo.gerarNovoId()
        nova_mentoria = Mentoria(
            novo_id,
            str(mentorId),
            str(equipeId),
            comentario.strip()
        )
        self.mentoria_repo.salvar(nova_mentoria)
        return nova_mentoria.mentoria_id

    def buscarPorId(self, mentoriaId):
        mentoria = self.mentoria_repo.buscarPorId(mentoriaId)
        if mentoria is None:
            raise Exception("Mentoria nao encontrada com o ID fornecido.")
        return mentoria

    def listarTodos(self):
        return self.mentoria_repo.listarTodos()
