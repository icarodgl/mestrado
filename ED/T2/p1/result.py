"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168
"""



class ShortestPath:
    """Caminho mínimo da origem até `destination`."""

    def __init__(self, destination, path, cost):
        self._destination = destination
        self._path = tuple(path)
        self._cost = float(cost)

    def destination(self):
        return self._destination

    def path(self):
        return self._path

    def cost(self):
        return self._cost

    def format_line(self):
        # Caminho é origem -> ... -> destino; impressão é destino <- ... <- origem
        caminho_invertido = " <- ".join(reversed(self._path))
        return (f"SHORTEST PATH TO {self._destination}: "
                f"{caminho_invertido} (Distance: {self._cost:.2f})")