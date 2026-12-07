# Relatório

O trabalho implementa o algoritmo de Dijkstra para calcular caminhos de custo mínimo em um grafo direcionado com pesos positivos, a partir de um nó origem. O código é modularizado em TADs opacos: Graph , MinHeap (fila de prioridades) e MenorCaminho (lida com o resultado).

### Graph
Armazena o grafo usando dict para os nós e uma lista com os adjacentes e suas distancias.
Mantem uma lista com a ordem de inserção dos nós.

### MinHeap
O uso de heap com _pos ajudando no decrease_key, tornando-o O(log n), no algoritmo padrão é O(n).
Gerenciando melhor a heap.

### FileIO
- Lê o arquivo e trata as entradas, como "bomba" e não possuir caminhos entre nós.
- Também salva o arquivo como pedido.

### Trab2
Ponto de entrada que orquestra a leitura e validação dos arquivos, aplicação do algoritmo e escrita da saida.

### plot
Testes para  enchergar os grafos e testar visualmente ( sem desenho eu não entendo :P ).


## melhorias

- Heap do tipo lazy, iniciando somente com src e preencido apenas com os nós alcançaveis, diminuindo o uso de memória. 

- Uso de decrease_key ao adicionar o nó (push), melhorias sugeridas nas buscas na net :P.

- Tratamento das entradas como "bomba" e não caminhos (zeros) até um nó logo na leitura.

