# Navigator
Um sistema em C/CPP que usa estruturas de grafos ponderados e algoritmo de Dijkstra para mapear e navegar pelo mapa do jogo Star Citzen.

Estrutura Implementadas:
	struct Nodo: é a estrutura abstrata que representa um nó do grafo. Armazena seu índice, seu nome, o endereço de seus adjacentes e o peso de cada aresta.
	struct Grafo: estrutura que representa o grafo, contém um valor inteiro que representa a quantidade máxima de vértices e um vetor de ponteiros, cada um apontando para uma lista de adjacência.
	struct nodoHeap: estrutura que representará um elemento da árvore min-heap, implementada para gerenciar uma fila de prioridade usada no algoritmo de Dijkstra.
	struct minHeap: essa estrutura armazena um array de nodos heap, que será a o vetor ordenado seguindo a lógica de uma min-heap e usado com fila de prioridade. Além disso armazena o tamanho do vetor e a capacidade total. 
A capacidade é definida inicialmente para inicializar o vetor dinamicamente, porém ele pode ser redefinido usando relloc, caso seja necessário.

Funções implementadas:
	addVertice; essa função recebe como parâmetros o ponteiro que representa o grafo, os índices dos vértices de origem e destino, o peso da aresta e o nome do vértice de destino. Essa função é chamada inúmera vezes na função principal para adicionar todas as estações do jogo com vértice.
	heapfyUp: reordena o vetor da heap, de baixo para cima, sempre que um novo elemento é adicionado (após a chamada de addHeap).
	heapfyDown: reordena o vetor da heap, de cima para baixo, sempre que um elemento é removido (após a chamada de removeHeap).
	dijkstra: implementação do algoritmo de dijkstra, recebe como parâmetros dois vetores de inteiros, “dist” e “pai”, que armazenam as distâncias para os próximos vértices e os nós pai de cada caminho a percorrer.
Na função principal foi implementado um menu interativo para que o usuário possa escolher as operações que deseja realizar. As opções são imprimir o grafo no formato de listas de adjacência, mostrar os caminhos mínimos partido de uma fonte fixa, mostrar o caminho entre Centauri e Terra e encerra o programa.
O grafo foi construído através de uma série de chamadas da função addVertice com seus parâmetros pré-estabelecidos de acordo com o arquivo CSV passado. 
Ao encerra a memória adicional ocupada pelo sistema é liberada.
