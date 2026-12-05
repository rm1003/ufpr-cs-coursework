from abc import ABC, abstractmethod
from database import JsonDatabase

class TipoUsuario:
    PARTICIPANTE = "PARTICIPANTE"
    ORGANIZADOR = "ORGANIZADOR"
    MENTOR = "MENTOR"
    JURADO = "JURADO"

    @classmethod
    def todos_tipos(cls):
        return [cls.PARTICIPANTE, cls.ORGANIZADOR, cls.MENTOR, cls.JURADO]


class Usuario:
    def __init__(self, usuario_id, nome, email, tipo):
        self.usuario_id = str(usuario_id)
        self.nome = str(nome)
        self.email = str(email)
        self.tipo = str(tipo)

    def estaEmEquipe(self, lista_equipes):
        for equipe in lista_equipes:
            if self.usuario_id in equipe.membros_ids:
                return True
        return False

    def to_dict(self):
        return {
            "usuario_id": self.usuario_id,
            "nome": self.nome,
            "email": self.email,
            "tipo": self.tipo
        }

    def from_dict(dados):
        return Usuario(
            dados["usuario_id"],
            dados["nome"],
            dados["email"],
            dados["tipo"]
        )


class UsuarioRepository(ABC):
    @abstractmethod
    def buscarPorId(self, usuarioId):
        pass

    @abstractmethod
    def buscarPorTipo(self, tipo):
        pass

    @abstractmethod
    def salvar(self, usuario):
        pass

    @abstractmethod
    def buscarPorEmail(self, email):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonUsuarioRepository(UsuarioRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, usuarioId):
        dados = self.db.ler_tudo()
        for item in dados.get("usuarios", []):
            if item.get("usuario_id") == str(usuarioId):
                return Usuario.from_dict(item)
        return None

    def buscarPorEmail(self, email):
        dados = self.db.ler_tudo()
        email_busca = email.strip().lower()
        for item in dados.get("usuarios", []):
            if item.get("email", "").strip().lower() == email_busca:
                return Usuario.from_dict(item)
        return None

    def buscarPorTipo(self, tipo):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("usuarios", []):
            if item.get("tipo") == tipo:
                resultado.append(Usuario.from_dict(item))
        return resultado

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("usuarios", []):
            resultado.append(Usuario.from_dict(item))
        return resultado

    def salvar(self, usuario):
        dados = self.db.ler_tudo()
        usuarios = dados.get("usuarios", [])
        atualizado = False
        for i in range(len(usuarios)):
            if usuarios[i].get("usuario_id") == usuario.usuario_id:
                usuarios[i] = usuario.to_dict()
                atualizado = True
                break
        if not atualizado:
            usuarios.append(usuario.to_dict())
        dados["usuarios"] = usuarios
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("usuarios", "usuario_id")


class UsuarioService:
    def __init__(self, usuario_repo):
        self.usuario_repo = usuario_repo

    def cadastrarUsuario(self, nome, email, tipo):
        if nome is None or str(nome).strip() == "":
            raise Exception("Nome eh campo obrigatorio.")
        if email is None or str(email).strip() == "":
            raise Exception("Email eh campo obrigatorio.")
        tipo_str = str(tipo).strip().upper()
        if tipo_str not in TipoUsuario.todos_tipos():
            raise Exception("Tipo de usuario invalido.")
        usuario_existente = self.usuario_repo.buscarPorEmail(email)
        if usuario_existente is not None:
            raise Exception("Email ja cadastrado no sistema.")
        novo_id = self.usuario_repo.gerarNovoId()
        novo_usuario = Usuario(novo_id, nome.strip(), email.strip(), tipo_str)
        self.usuario_repo.salvar(novo_usuario)
        return novo_usuario.usuario_id

    def buscarPorId(self, usuarioId):
        usuario = self.usuario_repo.buscarPorId(usuarioId)
        if usuario is None:
            raise Exception("Usuario nao encontrado com o ID fornecido.")
        return usuario

    def buscarPorTipo(self, tipo):
        tipo_str = str(tipo).strip().upper()
        return self.usuario_repo.buscarPorTipo(tipo_str)

    def listarTodos(self):
        return self.usuario_repo.listarTodos()
