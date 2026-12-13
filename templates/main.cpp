#include <iostream>
#include <numeric>

#include "segment_tree.cpp"

using namespace std;

int main() {
    vector a = {5, 2, 8, 1, 9, 3};

    // dichiarazione di un segment tree per eseguire somme
    SegmentTree<int> somma(a);
    cout << somma.query(1, 4) << endl; // 2 + 8 + 1 + 9 = 20
    somma.update(2, 3);
    cout << somma.query(1, 4) << endl; // 2 + 3 + 1 + 9 = 15

    // operazione: minimo
    // N.B.: i valori di a non vengono modificati da update
    // a = {5, 2, 8, 1, 9, 3}
    SegmentTree<int, MinOp<int>> min(a);
    cout << min.query(0, 2) << endl; // 2
    min.update(2, 1);
    cout << min.query(0, 2) << endl; // 1

    // operazione: massimo (confronto tra stringhe)
    vector<string> str = {"cane", "gatto", "serpente", "delfino", "lucertola"};
    SegmentTree<string, MaxOp<string>> maxStr(str);
    cout << maxStr.query(2, 4) << endl; // serpente
    maxStr.update(2, "elefante");
    cout << maxStr.query(2, 4) << endl; // lucertola

    // definizione di lambda personalizzata
    auto mcd = [](int x, int y) { return gcd(x, y); };
    SegmentTree<int, decltype(mcd)> g({45, 10, 90, 2}, mcd);
    cout << g.query(0, 2) << endl; // 5
    cout << g.query(0, 3) << endl; // 1
    return 0;
}
