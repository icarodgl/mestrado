from graph import Graph
from result import ShortestPath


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
        """Grava os ShortestPath ordenados por custo crescente."""
        if results is None:
            print("Erro no resultado")
            exit(0)
        lista = sorted(results.values(), key=lambda sp: sp.cost())

        with open(self.__output_path, "w", encoding="utf-8") as f:
            for sp in lista:
                f.write(sp.format_line() + "\n")


    def _parse_peso(self,p):
        try:
            p = float(p)
        except:
            return None # 'bomba'
        return p