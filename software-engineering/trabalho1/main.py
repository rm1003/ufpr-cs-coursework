from usuario import JsonUsuarioRepository, UsuarioService
from equipe import JsonEquipeRepository, EquipeService
from hackathon import JsonHackathonRepository, HackathonService
from projeto import JsonProjetoRepository, ProjetoService
from mentoria import JsonMentoriaRepository, MentoriaService
from avaliacao import JsonAvaliacaoRepository, AvaliacaoService


class TerminalCLI:
    def __init__(self):
        self.ativo = False
        self.usuario_repo = JsonUsuarioRepository()
        self.equipe_repo = JsonEquipeRepository()
        self.hackathon_repo = JsonHackathonRepository()
        self.projeto_repo = JsonProjetoRepository()
        self.mentoria_repo = JsonMentoriaRepository()
        self.avaliacao_repo = JsonAvaliacaoRepository()
        self.usuario_service = UsuarioService(self.usuario_repo)
        self.equipe_service = EquipeService(self.equipe_repo, self.usuario_repo, self.hackathon_repo)
        self.hackathon_service = HackathonService(
            self.hackathon_repo,
            self.usuario_repo,
            self.equipe_repo,
            self.projeto_repo,
            self.avaliacao_repo,
            self.mentoria_repo
        )
        self.projeto_service = ProjetoService(self.projeto_repo, self.equipe_repo, self.hackathon_repo)
        self.mentoria_service = MentoriaService(self.mentoria_repo, self.usuario_repo, self.equipe_repo)
        self.avaliacao_service = AvaliacaoService(self.avaliacao_repo, self.usuario_repo, self.projeto_repo)

    def iniciar(self):
        self.ativo = True
        while self.ativo:
            self.exibirMenu()
            entrada = input("Escolha uma opcao: ").strip()
            try:
                opcao = int(entrada)
                self.processarOpcao(opcao)
            except ValueError:
                print("\nPor favor digite um numero valido.")
            if self.ativo:
                input("\nPressione ENTER para voltar ao menu...")

    def exibirMenu(self):
        print("\n" + "=" * 60)
        print("         SISTEMA DE GERENCIAMENTO DE HACKATHONS")
        print("=" * 60)
        print(" 1.  Cadastrar Usuario")
        print(" 2.  Criar Hackathon")
        print(" 3.  Criar Equipe")
        print(" 4.  Inscrever Equipe")
        print(" 5.  Registrar Projeto")
        print(" 6.  Registrar Mentoria")
        print(" 7.  Avaliar Projeto")
        print(" 8.  Gerar Ranking Final")
        print(" 9.  Consultar Dados do Evento")
        print(" 10. Listar Usuarios")
        print(" 11. Listar Hackathons")
        print(" 12. Listar Equipes")
        print(" 13. Listar Projetos")
        print(" 14. Listar Mentorias")
        print(" 15. Listar Avaliacoes")
        print(" 0.  Sair")
        print("=" * 60)

    def processarOpcao(self, opcao):
        if opcao == 1:
            self.menuCadastrarUsuario()
        elif opcao == 2:
            self.menuCriarHackathon()
        elif opcao == 3:
            self.menuCriarEquipe()
        elif opcao == 4:
            self.menuInscreverEquipe()
        elif opcao == 5:
            self.menuRegistrarProjeto()
        elif opcao == 6:
            self.menuRegistrarMentoria()
        elif opcao == 7:
            self.menuAvaliarProjeto()
        elif opcao == 8:
            self.menuGerarRankingFinal()
        elif opcao == 9:
            self.menuConsultarDados()
        elif opcao == 10:
            self.menuListarUsuarios()
        elif opcao == 11:
            self.menuListarHackathons()
        elif opcao == 12:
            self.menuListarEquipes()
        elif opcao == 13:
            self.menuListarProjetos()
        elif opcao == 14:
            self.menuListarMentorias()
        elif opcao == 15:
            self.menuListarAvaliacoes()
        elif opcao == 0:
            print("\n Tchau!")
            self.ativo = False
        else:
            print("\nOpcao invalida. Tente novamente.")

    def menuCadastrarUsuario(self):
        print("\n--- CADASTRAR USUARIO ---")
        nome = input("Informe o nome: ")
        email = input("Informe o email: ")
        print("Tipos validos: PARTICIPANTE, ORGANIZADOR, MENTOR, JURADO")
        tipo = input("Informe o tipo: ")
        try:
            uid = self.usuario_service.cadastrarUsuario(nome, email, tipo)
            print("\nUsuario cadastrado com sucesso! ID gerado: " + str(uid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuCriarHackathon(self):
        print("\n--- CRIAR HACKATHON ---")
        organizadorId = input("Informe o ID do organizador: ")
        nome = input("Informe o nome do evento: ")
        dataInicio = input("Informe a data de inicio (ex: DD/MM/AAAA HH:MM): ")
        dataTermino = input("Informe a data de termino (ex: DD/MM/AAAA HH:MM): ")
        maxEquipes = input("Informe o numero maximo de equipes: ")
        try:
            hid = self.hackathon_service.criarHackathon(organizadorId, nome, dataInicio, dataTermino, maxEquipes)
            print("\nHackathon criado com sucesso! ID gerado: " + str(hid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuCriarEquipe(self):
        print("\n--- CRIAR EQUIPE ---")
        nome = input("Informe o nome da equipe: ")
        membros_str = input("Informe os IDs dos participantes separados por virgula (ex: 1, 2): ")
        partes = membros_str.split(",")
        membros_ids = []
        for p in partes:
            item = p.strip()
            if item != "":
                membros_ids.append(item)
        try:
            eid = self.equipe_service.criarEquipe(nome, membros_ids)
            print("\nEquipe criada com sucesso! ID gerado: " + str(eid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuInscreverEquipe(self):
        print("\n--- INSCREVER EQUIPE NO HACKATHON ---")
        hackathonId = input("Informe o ID do hackathon: ")
        equipeId = input("Informe o ID da equipe: ")
        try:
            self.equipe_service.inscreverEquipe(hackathonId, equipeId)
            print("\nEquipe inscrita com sucesso no hackathon!")
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuRegistrarProjeto(self):
        print("\n--- REGISTRAR PROJETO ---")
        hackathonId = input("Informe o ID do hackathon: ")
        equipeId = input("Informe o ID da equipe: ")
        titulo = input("Informe o titulo do projeto: ")
        descricao = input("Informe a descricao do projeto: ")
        areaTematica = input("Informe a area tematica: ")
        try:
            pid = self.projeto_service.registrarProjeto(hackathonId, equipeId, titulo, descricao, areaTematica)
            print("\nProjeto registrado com sucesso! ID gerado: " + str(pid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuRegistrarMentoria(self):
        print("\n--- REGISTRAR MENTORIA ---")
        mentorId = input("Informe o ID do mentor: ")
        equipeId = input("Informe o ID da equipe: ")
        comentario = input("Comentario: ")
        try:
            mid = self.mentoria_service.registrarMentoria(mentorId, equipeId, comentario)
            print("\nMentoria registrada com sucesso! ID gerado: " + str(mid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuAvaliarProjeto(self):
        print("\n--- AVALIAR PROJETO ---")
        juradoId = input("Informe o ID do jurado: ")
        projetoId = input("Informe o ID do projeto: ")
        nota = input("Informe a nota (0.0 a 10.0): ")
        comentario = input("Informe a avaliacao: ")
        try:
            aid = self.avaliacao_service.avaliarProjeto(juradoId, projetoId, nota, comentario)
            print("\nAvaliacao registrada com sucesso! ID gerado: " + str(aid))
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuGerarRankingFinal(self):
        print("\n--- GERAR RANKING FINAL ---")
        hackathonId = input("Informe o ID do hackathon: ")
        try:
            projetos_ordenados = self.hackathon_service.gerarRankingFinal(hackathonId)
            print("\nRanking gerado com sucesso!")
            print("-" * 65)
            print(f"{'Posicao':<10}{'Projeto ID':<15}{'Equipe ID':<15}{'Nota Final':<15}{'Titulo'}")
            print("-" * 65)
            for proj in projetos_ordenados:
                pos = str(proj.posicao_ranking) + "o"
                print(f"{pos:<10}{proj.projeto_id:<15}{proj.equipe_id:<15}{proj.pontuacao_final:<15.2f}{proj.titulo}")
            print("-" * 65)
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuConsultarDados(self):
        print("\n--- CONSULTAR DADOS DO EVENTO ---")
        organizadorId = input("Informe o ID do organizador: ")
        hackathonId = input("Informe o ID do hackathon: ")
        print("Filtros disponiveis: TODOS, EQUIPES, PROJETOS, AVALIACOES, MENTORIAS")
        tipoFiltro = input("Informe o filtro desejado: ")
        if tipoFiltro.strip() == "":
            tipoFiltro = "TODOS"
        try:
            rel = self.hackathon_service.consultarDados(organizadorId, hackathonId, tipoFiltro)
            h = rel.hackathon
            print("\n" + "=" * 60)
            print("                 RELATORIO DO HACKATHON")
            print("=" * 60)
            print("ID: " + h.hackathon_id)
            print("Nome do Evento: " + h.nome)
            print("Data de Inicio: " + h.data_inicio)
            print("Data de Termino: " + h.data_termino)
            print("Capacidade: " + str(len(h.equipes_ids)) + "/" + str(h.max_equipes) + " equipes inscritas")
            print("Total de Projetos Submetidos: " + str(len(h.projetos_ids)))

            if rel.tipo_filtro in ["TODOS", "EQUIPES"]:
                print("\n[EQUIPES INSCRITAS]:")
                if len(rel.equipes) == 0:
                    print("  Nenhuma equipe inscrita.")
                else:
                    for eq in rel.equipes:
                        print("  * Equipe ID: " + eq.equipe_id + " | Nome: " + eq.nome + " | Membros IDs: " + ", ".join(eq.membros_ids))

            if rel.tipo_filtro in ["TODOS", "PROJETOS"]:
                print("\n[PROJETOS REGISTRADOS]:")
                if len(rel.projetos) == 0:
                    print("  Nenhum projeto registrado.")
                else:
                    for p in rel.projetos:
                        pos = "Nao classificado"
                        if p.posicao_ranking is not None:
                            pos = str(p.posicao_ranking) + " lugar"
                        print("  * Projeto ID: " + p.projeto_id + " | Titulo: " + p.titulo + " | Equipe ID: " + p.equipe_id + " | Area: " + p.area_tematica + " | Nota: " + str(p.pontuacao_final) + " | Posicao: " + pos)

            if rel.tipo_filtro in ["TODOS", "AVALIACOES"]:
                print("\n[AVALIACOES REALIZADAS]:")
                if len(rel.avaliacoes) == 0:
                    print("  Nenhuma avaliacao realizada.")
                else:
                    for av in rel.avaliacoes:
                        print("  * Avaliacao ID: " + av.avaliacao_id + " | Projeto ID: " + av.projeto_id + " | Jurado ID: " + av.jurado_id + " | Nota: " + str(av.nota) + " | Parecer: " + av.comentario)

            if rel.tipo_filtro in ["TODOS", "MENTORIAS"]:
                print("\n[MENTORIAS REALIZADAS]:")
                if len(rel.mentorias) == 0:
                    print("  Nenhuma mentoria registrada.")
                else:
                    for m in rel.mentorias:
                        print("  * Mentoria ID: " + m.mentoria_id + " | Equipe ID: " + m.equipe_id + " | Mentor ID: " + m.mentor_id + " | Orientacao: " + m.comentario)
            print("=" * 60)
        except Exception as e:
            print("\n[ERRO]: " + str(e))

    def menuListarUsuarios(self):
        print("\n--- LISTAGEM DE USUARIOS ---")
        usuarios = self.usuario_service.listarTodos()
        if len(usuarios) == 0:
            print("Nenhum usuario cadastrado no sistema.")
            return
        print("-" * 65)
        print(f"{'ID':<10}{'Nome':<25}{'Tipo':<15}{'Email'}")
        print("-" * 65)
        for u in usuarios:
            print(f"{u.usuario_id:<10}{u.nome:<25}{u.tipo:<15}{u.email}")
        print("-" * 65)

    def menuListarHackathons(self):
        print("\n--- LISTAGEM DE HACKATHONS ---")
        hackathons = self.hackathon_service.listarTodos()
        if len(hackathons) == 0:
            print("Nenhum hackathon cadastrado no sistema.")
            return
        print("-" * 75)
        print(f"{'ID':<6}{'Nome':<22}{'Inicio':<17}{'Termino':<17}{'Equipes'}")
        print("-" * 75)
        for h in hackathons:
            vagas = str(len(h.equipes_ids)) + "/" + str(h.max_equipes)
            print(f"{h.hackathon_id:<6}{h.nome:<22}{h.data_inicio:<17}{h.data_termino:<17}{vagas}")
        print("-" * 75)

    def menuListarEquipes(self):
        print("\n--- LISTAGEM DE EQUIPES ---")
        equipes = self.equipe_service.listarTodos()
        if len(equipes) == 0:
            print("Nenhuma equipe cadastrada no sistema.")
            return
        print("-" * 65)
        print(f"{'ID':<10}{'Nome da Equipe':<30}{'Membros (IDs)'}")
        print("-" * 65)
        for eq in equipes:
            membros_str = ", ".join(eq.membros_ids)
            print(f"{eq.equipe_id:<10}{eq.nome:<30}{membros_str}")
        print("-" * 65)

    def menuListarProjetos(self):
        print("\n--- LISTAGEM DE PROJETOS ---")
        projetos = self.projeto_service.listarTodos()
        if len(projetos) == 0:
            print("Nenhum projeto cadastrado no sistema.")
            return
        print("-" * 75)
        print(f"{'ID':<6}{'Titulo':<22}{'Equipe':<10}{'Hackathon':<12}{'Area':<15}{'Nota'}")
        print("-" * 75)
        for p in projetos:
            print(f"{p.projeto_id:<6}{p.titulo:<22}{p.equipe_id:<10}{p.hackathon_id:<12}{p.area_tematica:<15}{p.pontuacao_final:.2f}")
        print("-" * 75)

    def menuListarMentorias(self):
        print("\n--- LISTAGEM DE MENTORIAS ---")
        mentorias = self.mentoria_service.listarTodos()
        if len(mentorias) == 0:
            print("Nenhuma mentoria cadastrada no sistema.")
            return
        print("-" * 70)
        print(f"{'ID':<8}{'Mentor ID':<12}{'Equipe ID':<12}{'Comentarios'}")
        print("-" * 70)
        for m in mentorias:
            print(f"{m.mentoria_id:<8}{m.mentor_id:<12}{m.equipe_id:<12}{m.comentario}")
        print("-" * 70)

    def menuListarAvaliacoes(self):
        print("\n--- LISTAGEM DE AVALIACOES ---")
        avaliacoes = self.avaliacao_service.listarTodos()
        if len(avaliacoes) == 0:
            print("Nenhuma avaliacao cadastrada no sistema.")
            return
        print("-" * 75)
        print(f"{'ID':<8}{'Jurado ID':<12}{'Projeto ID':<12}{'Nota':<8}{'Comentarios'}")
        print("-" * 75)
        for av in avaliacoes:
            print(f"{av.avaliacao_id:<8}{av.jurado_id:<12}{av.projeto_id:<12}{av.nota:<8.2f}{av.comentario}")
        print("-" * 75)


if __name__ == "__main__":
    sistema = TerminalCLI()
    sistema.iniciar()
