# Template per le OIS
___________
## Dijkstra (`dijkstra.cpp`)
### Parametri richiesti:
* **start_node** (`int`): il numero che identifica il nodo iniziale
* **N** (`int`): il numero di nodi presenti nel grafo
* **E** (`std::vector<std::pair<int, int>>`): la lista di archi, dove `E[i]` rappresenta una coppia di nodi collegati tra loro
* **D** (`std::vector<unsigned long long>`): la lista dei costi degli archi (`D[i]` rappresenta il peso dell'arco `E[i]`)
### Output:
* **result** (`std::vector<std::pair<int, unsigned long long>>`): un vettore lungo N elementi, dove `result[i] (0 ≤ i < N)` rappresenta la coppia (ultimo elemento, distanza dal nodo iniziale)
___________