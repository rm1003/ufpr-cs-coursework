from datetime import datetime
from abc import ABC, abstractmethod
from database import JsonDatabase
from usuario import TipoUsuario


class Hackathon:
    def __init__(self, hackathon_id, organizador_id, nome, data_inicio, data_termino, max_equipes, equipes_ids=None, projetos_ids=None):
        self.hackathon_id = str(hackathon_id)
        self.organizador_id = str(organizador_id)
        self.nome = str(nome)
        self.data_inicio = str(data_inicio)
        self.data_termino = str(data_termino)
        self.max_equipes = int(max_equipes)
        if equipes_ids is None:
            self.equipes_ids = []
        else:
            self.equipes_ids = [str(eid) for eid in equipes_ids]
        if projetos_ids is None:
            self.projetos_ids = []
        else:
            self.projetos_ids = [str(pid) for pid in projetos_ids]

    def temVagas(self):
        if len(self.equipes_ids) < self.max_equipes:
            return True
        return False

    def estaAberto(self):
        return True

    def to_dict(self):
        return {
            "hackathon_id": self.hackathon_id,
            "organizador_id": self.organizador_id,
            "nome": self.nome,
            "data_inicio": self.data_inicio,
            "data_termino": self.data_termino,
            "max_equipes": self.max_equipes,
            "equipes_ids": self.equipes_ids,
            "projetos_ids": self.projetos_ids
        }

    def from_dict(dados):
        return Hackathon(
            dados["hackathon_id"],
            dados["organizador_id"],
            dados["nome"],
            dados["data_inicio"],
            dados["data_termino"],
            dados["max_equipes"],
            dados.get("equipes_ids", []),
            dados.get("projetos_ids", [])
        )


class Relatorio:
    def __init__(self, hackathon, equipes, projetos, avaliacoes, mentorias, tipo_filtro="TODOS"):
        self.hackathon = hackathon
        self.equipes = equipes
        self.projetos = projetos
        self.avaliacoes = avaliacoes
        self.mentorias = mentorias
        self.tipo_filtro = tipo_filtro


class HackathonRepository(ABC):
    @abstractmethod
    def buscarPorId(self, hackathonId):
        pass

    @abstractmethod
    def salvar(self, hackathon):
        pass

    @abstractmethod
    def listarTodos(self):
        pass

    @abstractmethod
    def gerarNovoId(self):
        pass


class JsonHackathonRepository(HackathonRepository):
    def __init__(self, arquivo="database.json"):
        self.arquivo = arquivo
        self.db = JsonDatabase(self.arquivo)

    def buscarPorId(self, hackathonId):
        dados = self.db.ler_tudo()
        for item in dados.get("hackathons", []):
            if item.get("hackathon_id") == str(hackathonId):
                return Hackathon.from_dict(item)
        return None

    def listarTodos(self):
        resultado = []
        dados = self.db.ler_tudo()
        for item in dados.get("hackathons", []):
            resultado.append(Hackathon.from_dict(item))
        return resultado

    def salvar(self, hackathon):
        dados = self.db.ler_tudo()
        hackathons = dados.get("hackathons", [])
        atualizado = False
        for i in range(len(hackathons)):
            if hackathons[i].get("hackathon_id") == hackathon.hackathon_id:
                hackathons[i] = hackathon.to_dict()
                atualizado = True
                break
        if not atualizado:
            hackathons.append(hackathon.to_dict())
        dados["hackathons"] = hackathons
        self.db.salvar_tudo(dados)

    def gerarNovoId(self):
        return self.db.gerar_id("hackathons", "hackathon_id")


class HackathonService:
    def __init__(self, hackathon_repo, usuario_repo, equipe_repo, projeto_repo, avaliacao_repo, mentoria_repo):
        self.hackathon_repo = hackathon_repo
        self.usuario_repo = usuario_repo
        self.equipe_repo = equipe_repo
        self.projeto_repo = projeto_repo
        self.avaliacao_repo = avaliacao_repo
        self.mentoria_repo = mentoria_repo

    def criarHackathon(self, organizadorId, nome, dataInicio, dataTermino, maxEquipes):
        organizador = self.usuario_repo.buscarPorId(organizadorId)
        if organizador is None:
            raise Exception("Organizador nao encontrado.")
        if organizador.tipo != TipoUsuario.ORGANIZADOR:
            raise Exception("O usuario informado nao ppossui papel de Organizador.")
        if nome is None or str(nome).strip() == "":
            raise Exception("Nome do hackathon eh obrigatorio.")
        try:
            limite = int(maxEquipes)
        except ValueError:
            raise Exception("O numero maximo de equipes deve ser um numero inteiro.")
        if limite <= 0:
            raise Exception("O numero maximo de equipes participantes deve ser mairo que 0.")
        dt_ini = self._converter_data(dataInicio)
        dt_term = self._converter_data(dataTermino)
        if dt_term <= dt_ini:
            raise Exception("A data de termino deve ser depois a data de inicio.")

        novo_id = self.hackathon_repo.gerarNovoId()
        novo_hackathon = Hackathon(
            novo_id,
            str(organizadorId),
            nome.strip(),
            str(dataInicio).strip(),
            str(dataTermino).strip(),
            limite
        )
        self.hackathon_repo.salvar(novo_hackathon)
        return novo_hackathon.hackathon_id

    def buscarPorId(self, hackathonId):
        hackathon = self.hackathon_repo.buscarPorId(hackathonId)
        if hackathon is None:
            raise Exception("Hackathon nao encontrado com o ID fornecido.")
        return hackathon

    def gerarRankingFinal(self, hackathonId):
        hackathon = self.hackathon_repo.buscarPorId(hackathonId)
        if hackathon is None:
            raise Exception("Hackathon nao encontrado.")

        if len(hackathon.projetos_ids) == 0:
            raise Exception("Nao ha projetos registrados para calcular o ranking deste hackathon.")

        projetos = []
        for pid in hackathon.projetos_ids:
            proj = self.projeto_repo.buscarPorId(pid)
            if proj is not None:
                projetos.append(proj)

        todas_avaliacoes = self.avaliacao_repo.listarTodos()
        for p in projetos:
            avs_do_projeto = []
            for av in todas_avaliacoes:
                if av.projeto_id == p.projeto_id:
                    avs_do_projeto.append(av)
            p.calcularMedia(avs_do_projeto)

        n = len(projetos)
        for i in range(n):
            for j in range(i + 1, n):
                if projetos[j].pontuacao_final > projetos[i].pontuacao_final:
                    temp = projetos[i]
                    projetos[i] = projetos[j]
                    projetos[j] = temp

        posicao = 1
        for p in projetos:
            p.posicao_ranking = posicao
            posicao = posicao + 1
            self.projeto_repo.salvar(p)

        return projetos

    def consultarDados(self, organizadorId, hackathonId, tipoFiltro="TODOS"):
        organizador = self.usuario_repo.buscarPorId(organizadorId)

        if organizador is None:
            raise Exception("Organizador nao encontrado.")

        if organizador.tipo != TipoUsuario.ORGANIZADOR:
            raise Exception("Apenas organizadores possuem permissao para consultar todos os dados.")
        hackathon = self.hackathon_repo.buscarPorId(hackathonId)
        if hackathon is None:
            raise Exception("Hackathon nao encontrado.")

        equipes = []
        for eid in hackathon.equipes_ids:
            eq = self.equipe_repo.buscarPorId(eid)
            if eq is not None:
                equipes.append(eq)

        projetos = []
        for pid in hackathon.projetos_ids:
            pr = self.projeto_repo.buscarPorId(pid)
            if pr is not None:
                projetos.append(pr)

        todas_avaliacoes = self.avaliacao_repo.listarTodos()
        avaliacoes_hackathon = []
        for pr in projetos:
            for av in todas_avaliacoes:
                if av.projeto_id == pr.projeto_id:
                    avaliacoes_hackathon.append(av)

        todas_mentorias = self.mentoria_repo.listarTodos()
        mentorias_hackathon = []
        for eq in equipes:
            for m in todas_mentorias:
                if m.equipe_id == eq.equipe_id:
                    mentorias_hackathon.append(m)

        filtro_upper = str(tipoFiltro).strip().upper()
        return Relatorio(hackathon, equipes, projetos, avaliacoes_hackathon, mentorias_hackathon, filtro_upper)

    def listarTodos(self):
        return self.hackathon_repo.listarTodos()

    def _converter_data(self, data_texto):
        formatos = [
            "%d/%m/%Y %H:%M",
            "%d/%m/%Y",
            "%Y-%m-%d %H:%M",
            "%Y-%m-%d"
        ]
        for formato in formatos:
            try:
                return datetime.strptime(str(data_texto).strip(), formato)
            except ValueError:
                pass
        raise Exception("Formato de data invalido. Formatos aceitos: DD/MM/AAAA HH:MM ou DD/MM/AAAA")
