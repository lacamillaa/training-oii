#include <vector>
#include <functional>
#include <stdexcept>

template <typename T, typename Cmp = std::less<T>>
struct MaxOp {
    Cmp cmp{};
    T operator()(const T& a, const T& b) const { return cmp(a, b) ? b : a; }
};

template <typename T, typename Cmp = std::less<T>>
struct MinOp {
    Cmp cmp{};
    T operator()(const T& a, const T& b) const { return cmp(a, b) ? a : b; }
};

template <typename T, typename Op = std::plus<T>>
class SegmentTree {
    size_t n;
    std::vector<T> tree;
    Op op;

    void build(size_t node, size_t l, size_t r, const std::vector<T>& a) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }
        size_t m = (l + r) / 2;
        build(2 * node, l, m, a);
        build(2 * node + 1, m + 1, r, a);
        tree[node] = op(tree[2 * node], tree[2 * node + 1]);
    }

    void update(size_t node, size_t l, size_t r, size_t pos, const T& val) {
        if (l == r) { tree[node] = val; return; }
        size_t m = (l + r) / 2;
        if (pos <= m) update(2 * node, l, m, pos, val);
        else          update(2 * node + 1, m + 1, r, pos, val);
        tree[node] = op(tree[2 * node], tree[2 * node + 1]);
    }

    T query(size_t node, size_t l, size_t r, size_t ql, size_t qr) const {
        if (ql <= l && r <= qr) return tree[node];   // nodo interamente nel range
        size_t m = (l + r) / 2;
        if (qr <= m) return query(2 * node, l, m, ql, qr);
        if (ql > m)  return query(2 * node + 1, m + 1, r, ql, qr);
        return op(query(2 * node, l, m, ql, qr),
                  query(2 * node + 1, m + 1, r, ql, qr));
    }

public:
    explicit SegmentTree(const std::vector<T>& a, Op op = Op())
        : n(a.size()), tree(4 * a.size()), op(std::move(op)) {
        if (n == 0) throw std::invalid_argument("vettore vuoto");
        build(1, 0, n - 1, a);
    }

    // assegna a[pos] = val
    void update(size_t pos, const T& val) {
        if (pos >= n) throw std::out_of_range("pos");
        update(1, 0, n - 1, pos, val);
    }

    // query sull'intervallo chiuso [l, r], 0-indexed
    T query(size_t l, size_t r) const {
        if (l > r || r >= n) throw std::out_of_range("intervallo non valido");
        return query(1, 0, n - 1, l, r);
    }
};
