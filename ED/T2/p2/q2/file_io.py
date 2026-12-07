import math

from graph import Graph
from menor_caminho import MenorCaminho as mc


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

        nomes = [nome for nome, _ in registros]
        n = len(nomes)

        graph = Graph()
        for nome in nomes:
            graph.add_node(nome)

        for i, (nome_origem, pesos) in enumerate(registros):
            if len(pesos) != n - 1:
                raise ValueError(
                    f"linha de {nome_origem!r}: esperados {n-1} pesos, "
                    f"recebidos {len(pesos)}"
                )
            destinos = nomes[:i] + nomes[i+1:]
            for j, peso in enumerate(pesos):
                if peso is None:
                    continue      # 0, bomba e inf
                graph.add_edge(nome_origem, destinos[j], peso)
        return src, graph

    def write_results(self, results):
        # ordena também pelo destino.
        lista = sorted(results.values(), key=lambda mc: (mc.custo(),mc.destino()))
        with open(self.__output_path, "w", encoding="utf-8") as f:
            for mc in lista:
                f.write(mc.imprime() + "\n")

    def _parse_peso(self, p):
        try:
            valor = float(p)
        except ValueError:
            return None          # bomba
        if not math.isfinite(valor) or valor <= 0:
            return None          # 0 / sem aresta
        return valor