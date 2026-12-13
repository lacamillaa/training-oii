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
## Topological sort (`topological_sort.cpp`)
### Parametri richiesti:
* **N** (`int`): il numero di nodi presenti nel grafo
* **E** (`std::vector<std::pair<int, int>>`): la lista degli archi, dove `E[i]` rappresenta un arco monodirezionale `(x,y)` (da x si può raggiungere y, ma non viceversa)
### Output:
* **result** (`std::vector<int>`): l'ordine in cui è possibile esplorare i nodi, dove `result[i] (0 ≤ i < N)` indica il nodo `n (0 ≤ n < N)` da visitare nel momento `i`
___________