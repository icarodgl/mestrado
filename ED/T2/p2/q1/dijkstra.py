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

    # guardar os numeros de caminho até o destino
    num_nos = {nome: float('inf') for nome in graph.nodes()}

    pred = {nome: None for nome in graph.nodes()}
    menor[src] = 0.0

    # 1 para o prórpio src
    num_nos[src] = 1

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
            novo_num_nos = num_nos[u] + 1

            # custo menor
            if nova_dist < menor[destino]:
                menor[destino] = nova_dist
                num_nos[destino] = novo_num_nos
                pred[destino] = u
                heap.push(nova_dist, destino)

            # mesmo custo, mas menos nós
            elif nova_dist == menor[destino] and novo_num_nos < num_nos[destino]:
                num_nos[destino] = novo_num_nos
                pred[destino] = u
            # não precisa push o custo não mudou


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