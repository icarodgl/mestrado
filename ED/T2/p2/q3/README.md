# Relatório 2.3

## max_heap.py

Implementação análoga ao `MinHeap`, mas extrai o **maior** elemento.
As lógicas de `_sift_up` e `_sift_down` foram invertidas (pai ≥ filhos),
o `push` atualiza a prioridade quando `nova > atual`, e `pop_min` foi
renomeado para `pop_max`.

## dijkstra.py

Usa `MaxHeap` e inverte a lógica do Dijkstra. A distância gerenciada é
`D[v] = INF - dist_real[v]`, onde `INF = (V+1) * max_peso + 1.0` é maior
que qualquer caminho possível (o caminho mais longo tem no máximo `V-1`
arestas de peso ≤ `max_peso`). A max-heap extrai o maior `D[v]`, que
corresponde ao menor custo real. No relaxamento, subtraímos o peso
(`D[v] = D[u] - peso`) em vez de somar. Ao final, recuperamos
`dist_real = INF - D[v]`; nós com `D[v] = -inf` são inalcançáveis e
omitidos da saída.

## Desempenho

- **Ordem de crescimento:** permanece **O((V + E) log V)**. Cada `push`
  e `pop_max` custa O(log n), chamados O(E) e O(V) vezes, respectivamente.

- **Troca de min-heap por max-heap:** não altera a complexidade; as
  operações básicas (swap, comparação) são as mesmas, mudando apenas a
  direção das comparações (`>` em vez de `<`). Impacto prático desprezível.

- **Lógica invertida:** adiciona uma subtração por aresta relaxada
  (`D[u] - peso`) e uma por nó na recuperação (`INF - D[v]`), ambas O(1).
  Impacto constante, não altera a ordem de crescimento.

- **Cálculo de `max_peso`:** uma passada O(V + E) para determinar o maior
  peso. É absorvida pelo termo dominante O((V + E) log V) para V ≥ 2,
  pois `log V ≥ 1`. Impacto desprezível.

- **Memória:** O(V + E), idêntica à min-heap (mesmo `_heap` e `_pos`).

- **Conclusão:** a ordem de crescimento total permanece
  **O((V + E) log V)**; as alterações adicionam apenas custos constantes
  desprezíveis.