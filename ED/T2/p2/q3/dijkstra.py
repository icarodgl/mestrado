"""
Disciplina: EDPAA 2026/2 — T2 Parte 1
Aluno: Icaro Duarte Gavazza Lima — Matrícula: 2026230168

Questão 2.3 — Max-heap pura com lógica invertida.
A distância gerenciada pela heap é D[v] = INF - dist_real[v].
A max-heap extrai o maior D[v], que corresponde ao menor custo real.
No relaxamento, subtraímos o peso (D[v] = D[u] - peso) em vez de somar.
"""

from max_heap import MaxHeap
from menor_caminho import MenorCaminho


def Dijkstra(graph, src):

    if not graph.has_node(src):
        raise ValueError(f"nó origem inexistente no grafo: {src!r}")

    nomes = list(graph.nodes())

    #INF maior que qualquer caminho possível.
    qt_vertices = len(nomes)
    max_peso = 0.0
    for u in nomes:
        for _, peso in graph.neighbors(u):
            if peso > max_peso:
                max_peso = peso
    INF = (qt_vertices + 1) * max_peso

    # Inicialmente, dist_real = infinito => D = -infinito (não descoberto).
    D = {nome: -float('inf') for nome in nomes}
    pred = {nome: None for nome in nomes}

    D[src] = INF

    #MaxHeap em vez de MinHeap.
    heap = MaxHeap()
    #a prioridade inicial é INF (não 0.0).
    heap.push(INF, src)

    finalizados = set()

    while not heap.is_empty():
        #MaxHeap extrai o máximo.
        D_atual, u = heap.pop_max()

        if u in finalizados:
            continue
        finalizados.add(u)

        for destino, peso in graph.neighbors(u):
            if destino in finalizados:
                continue

            #lógica invertida: D = INF - peso.
            nova_D = D_atual - peso

            #  comparação invertida: queremos o maior D, que corresponde ao menor custo real.
            if nova_D > D[destino]:
                D[destino] = nova_D
                pred[destino] = u
                #  push com o D invertido.
                heap.push(nova_D, destino)

    #recuperamos a distância real
    #com dist_real = INF - D.
    resultados = {}
    for destino, D_val in D.items():
        if D_val == -float('inf'):
            continue
        dist_real = INF - D_val
        caminho = []
        atual = destino
        while atual is not None:
            caminho.append(atual)
            atual = pred[atual]
        caminho.reverse()
        resultados[destino] = MenorCaminho(destino, caminho, dist_real)

    return resultados