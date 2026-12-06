"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168
"""

import math


class Graph:

    def __init__(self):
        self._adj = {}          # dict[str, list[tuple[str, float]]]
        self._nodes = []        # list[str] — ordem de inserção (iteração estável)
        self._edge_count = 0

    def add_node(self, name):

        if not isinstance(name, str) or not name:
            raise ValueError(f"nome de nó inválido: {name!r}")
        if name not in self._adj:
            self._adj[name] = []
            self._nodes.append(name)

    def add_edge(self, src, dst, weight):

        w = float(weight)
        if not math.isfinite(w) or w <= 0:
            raise ValueError(f"peso deve ser finito e > 0 (recebido: {weight!r})")

        self.add_node(src)
        self.add_node(dst)
        self._adj[src].append((dst, w))
        self._edge_count += 1

    def has_node(self, name):
        return name in self._adj

    def nodes(self):
        return iter(self._nodes)

    def neighbors(self, node):

        if node not in self._adj:
            raise KeyError(f"nó inexistente: {node!r}")
        return iter(self._adj[node])

    def size(self):
        return len(self._nodes)

    def edge_count(self):
        return self._edge_count

    def __contains__(self, name):
        return name in self._adj

    def __len__(self):
        return len(self._nodes)

    def __repr__(self):
        return f"Graph(|V|={self.size()}, |E|={self._edge_count})"

    def __str__(self):

        return self._nodes.__str__()