from graph import Graph
from result import MenorCaminho as mc

class FileIO:

    def __init__(self, input, output):
        self.__input_path = input
        self.__output_path = output

    def read_graph(self):
        with open(self.__input_path, "r", encoding="utf-8") as f:
            linhas = [linha.strip() for linha in f if linha.strip()]

        if not linhas:
            raise ValueError("arquivo de entrada vazio")

        src = linhas[0]

        registros = []
        for linha in linhas[1:]:
            partes = [p.strip() for p in linha.split(",")]

            nome = partes[0]
            pesos = [self._parse_peso(p) for p in partes[1:]]
            registros.append((nome, pesos))

        graph = Graph()
        nomes = [nome for nome, _ in registros]

        for nome in nomes:
            graph.add_node(nome)

        for i, (nome_origem, pesos) in enumerate(registros):
            for j, peso in enumerate(pesos):
                if i == j:
                    continue
                if peso is None:
                    continue      # 'bomba'
                if peso <= 0:
                    continue      # peso 0 ou negativo: sem aresta
                graph.add_edge(nome_origem, nomes[j], peso)

        return src, graph

    def write_results(self, results):


        lista = sorted(results.values(), key=lambda mc: mc.custo())

        with open(self.__output_path, "w", encoding="utf-8") as f:
            for mc in lista:
                f.write(mc.imprime() + "\n")


    def _parse_peso(self, p):
        try:
            valor = float(p)
        except ValueError:
            return None          # 'bomba'
        if valor == 0:
            return None
        return valor
