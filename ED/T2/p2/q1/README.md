# Relatório 2.1

Foi alterado o `dijkstra.py` com:

Foi adicionado um dicionário `num_nos` que guarda, para cada vértice, a quantidade de nós no caminho de `src` até ele. Inicialmente, todos têm infinito, exceto `src`, que tem 1 (o próprio nó).

No relaxamento foi adicionado uma segunda condição de desempate:
Além da condição de menor custo, foi adicionado um teste para caso possua mesmo custo mas menos nós.