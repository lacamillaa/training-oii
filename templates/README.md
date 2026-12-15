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
___________
## Accumulazione su vettore (`accumulated_count.cpp`)
    #define ULLONG unsigned long long 
### Metodi:
* **`std::vector<std::vector<ULLONG>> accumulate(std::vector<std::vector<ULLONG>>& count_matrix, ULLONG n_rows, ULLONG n_cols)`**: costruisce una matrice `result` di `n_rows` righe e `n_cols` colonne, dove `result[r][c]` indica il conteggio accumulato nel rettangolo compreso tra `(0,0)` e `(r,c)` (inclusivo).
* **`ULLONG answer_query(std::vector<std::vector<ULLONG>>& accumulated_vec, ULLONG start_row, ULLONG n_rows, ULLONG start_col, ULLONG n_cols)`**: usa la matrice `accumulated_vec` per calcolare il conteggio accumulato nel rettangolo con vertice in alto a sinistra il riquadro di coordinate `(start_row, start_col)` formato da `n_rows` righe e `n_cols` colonne.
### Utilizzo:
#### Costruzione di vettori
    vector<vector<unsigned long long>> count = {
        {0, 1, 0, 0, 5, 1, 3},
        {0, 1, 2, 0, 4, 2, 9},
        {0, 0, 0, 0, 7, 1, 0},
        {1, 2, 6, 3, 2, 0, 1}
    };
    auto acc = accumulate(count, 4, 7);
    cout << acc[3][6] << endl; // totale del conteggio: 51
#### Query su rettangoli
Qua vogliamo fare una query sul rettangolo compreso tra `(2,1)` e `(end_row,end_col)` (inclusivo). I valori di `end_row` ed `end_col` si calcolano con la formula `end = start + n - 1`.

    // end_row = start_row + n_rows - 1 = 2 + 2 - 1 = 3;
    // end_col = start_col + n_cols - 1 = 1 + 4 - 1 = 4;
    auto res = answer_query(acc, 2, 2, 1, 4);
    cout << res << endl; // 
-----------
## Disjoint Set Union (`dsu.cpp`)
### Metodi della classe:
* **`DSU(int N)`**: costruttore, inizializza `N` set totali
* **`int find_set(int n)`**: restituisce l'elemento rappresentante (o leader) del set a cui appartiene `N`
* **`void union_set(int a, int b)`**: collega i nodi `a` e `b` e i set di cui fanno parte
### Utilizzo:
    DSU dsu = DSU(6); // inizializza 6 nodi
    dsu.union_set(3, 4); // collega i set 3 e 4
    cout << (dsu.find_set(3) == dsu.find_set(4)) << endl; // 1 (true)
    cout << (dsu.find_set(1) == dsu.find_set(4)) << endl; // 0 (false)
___________
## Movimento (`movement.cpp`)
### Metodi:
  * **`std::pair<int, int> move_coords(int X, int Y, short dir, int qt)`**: genera una nuova `pair` di coordinate in base alla direzione fornita, con spostamento di `qt` unità ma senza modificare i valori di `X` e `Y`
* **`void move_def(int* X, int* Y, short dir, int qt)`**: modifica i valori in `X` e `Y`, effettuando uno spostamento di `qt` unità in direzione `dir`
#### Sistema di riferimento:
in entrambi i metodi `dir` deve essere un numero intero compreso in `[0, 4)`, con gli spostamenti corrispondenti:
* *`dir = 0`*: spostamento **positivo** su X
* *`dir = 1`*: spostamento **positivo** su Y
* *`dir = 2`*: spostamento **negativo** su X
* *`dir = 3`*: spostamento **negativo** su Y

**!!** adattare le direzioni al sistema di riferimento richiesto dal problema
### Utilizzo:
    int X = 3;
    int Y = 4;
#### Generazione di un nuovo paio di coordinate
    auto [X1, Y1] = move_coords(X, Y, 2, 1);
    cout << X << " " << Y << endl;      // 3 4
    cout << X1 << " " << Y1 << endl;    // 2 4
#### Spostamento definitivo
    move_def(&X, &Y, 2, 2);
    cout << X << " " << Y << endl;      // 1 4
___________
## Algoritmo knapsack 0/1
Vogliamo scegliere il valore `v` massimo per un insieme di costo massimo `c`, dovendo scegliere da un insieme di `n` elementi.

    int n = 4;
    int c = 10;
    vector V = {4, 6, 8, 10}; // valori
    vector C = {5, 7, 4, 8};  // costi
### Versione base: matrice
Inizializziamo una matrice `dp[n + 1][c + 1]`, dove `dp[i][j]` indica il valore massimo ottenibile per un insieme di costo totale `j` costruito considerando i primi `i` elementi

    vector dp(n + 1, vector(c + 1, 0));
Iteriamo su ogni elemento del set:

    for (int i = 1; i <= n; i++) {
        // valutazione con aggiunta dell'inserzione i
        for (int j = 0; j <= c; j++) {
            // verifichiamo che aggiungere l'oggetto rientri nel budget
            auto t = j + C[i - 1];
            dp[i][j] = max(dp[i - 1][j], dp[i][j]);
            if (t <= c) {
                // dp[i - 1][t]: non aggiungiamo
                // dp[i - 1][j] + P[i]: aggiungiamo
                dp[i][t] = max(dp[i - 1][t], dp[i - 1][j] + V[i - 1]);
            }
        }
    }
Il risultato finale sarà in `dp[n][c]`

**Complessità**: spazio **=>** `O(n * c)` - tempo **=>** `O(n * c)`
### Ottimizzazione 1: scambio di vettori
Inizializziamo `last_dp`, corrispondente all'ultima riga calcolata, e `current_dp`, corrispondente alla riga che stiamo valutando.
Sostituiamo quindi `dp[i - 1]` con `last_dp` e `dp[i]` con `current_dp`:

    vector last_dp(c + 1, 0);
    vector current_dp = vector(last_dp);
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= c; j++) {
            auto t = j + C[i - 1];
            current_dp[j] = max(last_dp[j], current_dp[j]);
            if (t <= c) {
                current_dp[t] = max(last_dp[t], last_dp[j] + V[i - 1]);
            }
        }
        // andiamo avanti di una riga
        last_dp = current_dp;
    }
Il risultato finale sarà in `current_dp[c]`

**Complessità**: spazio **=>** `O(2 * c)` - tempo **=>**`O(n * c)`
### Ottimizzazione 2: 
Creiamo una map `dp_map` dove `dp_map[C] = V` se il valore massimo ottenibile con un costo di almeno `C` è uguale a `V`.

    map<int, int> dp_map;
    dp_map[0] = 0;
    queue<pair<int, int>> add;
    for (int i = 0; i < n; i++) {
        for (auto [cost, val] : dp_map) {
            auto t = cost + C[i];
            if (t <= c) {
                // con la coda evitiamo che la mappa si riempia mentre la scorriamo
                add.push(make_pair(t, val + V[i]));
            }
        }
        while (!add.empty()) {
            auto [cost, val] = add.front();
            add.pop();
            val = max(dp_map[cost], val);
            dp_map[cost] = val;
        }
        // pruning: rimuove i valori decrescenti dalla mappa
        int local_max = -1;
        for (auto it = dp_map.begin(); it != dp_map.end(); ) {
            auto [cost, val] = *it;
            if (val <= local_max) {
                it = dp_map.erase(it);
            }
            else {
                local_max = val;
                it++;
            }
        }
    }
Se il problema è un semplice knapsack **non 0/1**, rimuoviamo l'implementazione della coda `add`:

    for (int i = 0; i < n; i++) {
        for (auto [cost, val] : dp_map) {
            auto t = cost + C[i];
            if (t <= c) {
                dp_map[t] = max(dp_map[t], val + V[i]);
            }
        }
        ...
    }
Il risultato finale sarà in `dp_map.rbegin()->second`

**Complessità**: spazio **=>** `O(b)` - tempo **=>** `O(n * log2(b))`