"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168
"""

class MenorCaminho:

    def __init__(self, destino, caminho, custo):
        self._destino = destino
        self._caminho = tuple(caminho)
        self._custo = float(custo)

    def destino(self):
        return self._destino

    def caminho(self):
        return self._caminho

    def custo(self):
        return self._custo

    def imprime(self):
        caminho_invertido = " <- ".join(reversed(self._caminho))
        return (f"SHORTEST PATH TO {self._destino}: "
                f"{caminho_invertido} (Distance: {self._custo:.2f})")