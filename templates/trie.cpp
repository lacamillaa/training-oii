#include <map>
#include <memory>
#include <optional>
#include <string>

template <typename T>
struct TrieNode {
    std::string key;
    std::optional<T> info;
    std::map<char, std::unique_ptr<TrieNode>> children;

    TrieNode* get_child(char c) const {
        auto it = children.find(c);
        return it == children.end() ? nullptr : it->second.get();
    }

    TrieNode* get_or_create_child(char c) {
        auto& p = children[c];
        if (!p) p = std::make_unique<TrieNode>();
        return p.get();
    }
};

template <typename T>
class Trie {
    TrieNode<T> root = TrieNode<T>("", T());

public:
    Trie() = default;

    void set(const std::string& key, T value) {
        TrieNode<T>* cur = &root;
        for (char c : key)
            cur = cur->get_or_create_child(c);
        cur->info = std::move(value);
    }

    const T* find(const std::string& key) const {
        const TrieNode<T>* cur = &root;
        for (char c : key) {
            cur = cur->get_child(c);
            if (!cur) return nullptr;
        }
        return cur->info ? &*cur->info : nullptr;
    }

    bool contains(const std::string& key) const { return find(key) != nullptr; }

    bool has_prefix(const std::string& prefix) const {
        const TrieNode<T>* cur = &root;
        for (char c : prefix) {
            cur = cur->get_child(c);
            if (!cur) return false;
        }
        return true;
    }
};
