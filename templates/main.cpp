#include <iostream>
#include <numeric>

#include "trie.cpp"

using namespace std;

int main() {
    Trie<int> trie;
    trie.set("ciao", 5);
    cout << trie.has_prefix("ci") << endl; // 1 (true)
    cout << trie.contains("casa") << endl; // 0 (false)
    auto ptr = trie.find("monte");
    if (ptr) cout << *ptr << endl;
    else cout << "valore non salvato" << endl; // <=
    trie.set("monte", 7);
    cout << *trie.find("monte") << endl; // 7
    trie.set("monte", 19);
    cout << *trie.find("monte") << endl; // 19
    return 0;
}
