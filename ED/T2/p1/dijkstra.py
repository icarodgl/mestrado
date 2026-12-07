"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168
"""

from min_heap import MinHeap
from menor_caminho import MenorCaminho


def Dijkstra(graph, src):

    if not graph.has_node(src):
        raise ValueError(f"nó origem inexistente no grafo: {src!r}")

    # menor custo conhecido de src até destino
    menor = {nome: float('inf') for nome in graph.nodes()}
    pred = {nome: None for nome in graph.nodes()}
    menor[src] = 0.0

    heap = MinHeap()
    heap.push(0.0, src)

    finalizados = set()

    while not heap.is_empty():
        d_atual, u = heap.pop_min()

        if u in finalizados:
            continue
        finalizados.add(u)

        for destino, peso in graph.neighbors(u):
            if destino in finalizados:
                continue  # destino já tem caminho mínimo definitivo
            nova_dist = d_atual + peso
            if destino not in menor or nova_dist < menor[destino]:
                menor[destino] = nova_dist
                pred[destino] = u
                heap.push(nova_dist, destino)


    resultados = {}
    for destino, custo in menor.items():
        if custo == float('inf'):
            continue 
        caminho = []
        atual = destino
        while atual is not None:
            caminho.append(atual)
            atual = pred[atual]
        caminho.reverse()
        resultados[destino] = MenorCaminho(destino, caminho, custo)

    return resultados