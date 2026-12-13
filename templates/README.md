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
* **E** (`std::vector<std::pair<int, int>>`): la lista degli archi, dove `E[i]` rappresenta un arco monodirezionale `(x,y)` (da `x` si può raggiungere `y`, ma non viceversa)
### Output:
* **result** (`std::vector<int>`): l'ordine in cui è possibile esplorare i nodi, dove `result[i] (0 ≤ i < N)` indica il nodo `n (0 ≤ n < N)` da visitare nel momento `i`
___________
## Segment tree (`segment_tree.cpp`)
### Utilizzo:
    vector a = {5, 2, 8, 1, 9, 3};
#### Somma
    SegmentTree<int> somma(a);
    cout << somma.query(1, 4) << endl; // 20
    somma.update(2, 3);
    cout << somma.query(1, 4) << endl; // 15
#### Minimo
**!!** Ricordare che `SegmentTree.update(pos, val)` non aggiorna i valori presenti in `a`.

    SegmentTree<int, MinOp<int>> min(a);
    cout << min.query(1, 4) << endl; // 1
    min.update(3, 7);
    cout << min.query(1, 4) << endl; // 2
#### Massimo
    vector<string> animali = {
        "cane", "gatto", "serpente", 
        "delfino", "lucertola"
    };
    SegmentTree<string, MaxOp<string>> maxStr(animali);
    cout << maxStr.query(2, 4) << endl; // serpente
    maxStr.update(2, "elefante");
    cout << maxStr.query(2, 4) << endl; // lucertola
#### Operazione personalizzata
    auto mcd = [](int x, int y) { return gcd(x, y); };
    SegmentTree<int, decltype(mcd)> g({45, 10, 90, 2}, mcd);
    cout << g.query(0, 2) << endl; // 5
    cout << g.query(0, 3) << endl; // 1
___________
## Trie (`trie.cpp`)
### Metodi della classe `Trie`:
* **`void set(const std::string& key, T value)`**: associa la chiave `key` al valore `value`, sovrascrivendo se la chiave è già esistente.
* **`const T* find(const std::string& key)`**: restituisce un puntatore al valore associato alla chiave `key`. Se la chiave non è salvata restituisce `nullptr`.
* **`bool contains(const std::string& key)`**: restituisce `true` se `key` è stata salvata, `false` altrimenti.
* **`bool has_prefix(const std::string& prefix)`**: restituisce `true` se esiste almeno una chiave che inizia con `prefix`, `false` altrimenti.
### Utilizzo:
    Trie<int> trie;
    trie.set("ciao", 5);
    cout << trie.has_prefix("ci") << endl; // 1 (true)
    cout << trie.contains("casa") << endl; // 0 (false)
    auto ptr = trie.find("monte");
    if (ptr) cout << *ptr << endl;
    else cout << "valore non salvato" << endl; // <=
    trie.set("monte", 7);
    cout << *trie.find("monte") << endl; // 7
    // il valore originale viene sovrascritto
    trie.set("monte", 19);
    cout << *trie.find("monte") << endl; // 19