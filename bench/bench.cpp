#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>

#include "treap.hpp"

using heritage::ScopedTimer;
using heritage::TreeMetrics;

namespace {

constexpr int BST_SORTED_MAX_LOG2 = 15;

// Plain BST: the baseline the treap improves on
class PlainBST {
public:
    PlainBST() = default;
    ~PlainBST() { clear(); }
    PlainBST(const PlainBST&) = delete;
    PlainBST& operator=(const PlainBST&) = delete;

    void insert(int key, int val, TreeMetrics& m) {
        BNode* p = nullptr;
        BNode* c = root_;
        while (c) {
            ++m.key_compares;
            if (key == c->key) { c->value = val; return; }
            p = c;
            c = key < c->key ? c->left : c->right;
        }
        BNode* x = new BNode{key, val, nullptr, nullptr, p};
        ++m.node_allocs;
        if (!p) root_ = x;
        else if (key < p->key) p->left = x;
        else p->right = x;
    }

    bool find(int key, int& out, TreeMetrics& m) const {
        const BNode* c = root_;
        while (c) {
            ++m.key_compares;
            if (key == c->key) { out = c->value; return true; }
            c = key < c->key ? c->left : c->right;
        }
        return false;
    }

    // Iterative: a recursive version would overflow
    std::size_t height() const {
        std::size_t best = 0;
        const BNode* c = root_;
        const BNode* prev = nullptr;
        std::size_t depth = 0;
        while (c) {
            if (prev == c->parent) {
                ++depth;
                if (depth > best) best = depth;
                prev = c;
                if (c->left) c = c->left;
                else if (c->right) c = c->right;
                else { c = c->parent; --depth; }
            } else if (prev == c->left && c->right) {
                prev = c;
                c = c->right;
            } else {
                prev = c;
                c = c->parent;
                --depth;
            }
        }
        return best;
    }

    void clear() noexcept {
        BNode* c = root_;
        while (c) {
            if (c->left) c = c->left;
            else if (c->right) c = c->right;
            else {
                BNode* p = c->parent;
                if (p) { if (p->left == c) p->left = nullptr; else p->right = nullptr; }
                delete c;
                c = p;
            }
        }
        root_ = nullptr;
    }

private:
    struct BNode {
        int key, value;
        BNode* left;
        BNode* right;
        BNode* parent;
    };
    BNode* root_{nullptr};
};

// Raw heap array of keys
class KeyArray {
public:
    explicit KeyArray(std::size_t n) : n_(n), p_(new int[n]) {}
    ~KeyArray() { delete[] p_; }
    KeyArray(const KeyArray&) = delete;
    KeyArray& operator=(const KeyArray&) = delete;
    int& operator[](std::size_t i) { return p_[i]; }
    int operator[](std::size_t i) const { return p_[i]; }
    std::size_t size() const { return n_; }
    void shuffle(std::mt19937& rng) {
        for (std::size_t i = n_; i > 1; --i) {
            std::size_t j = rng() % i;
            int t = p_[i - 1]; p_[i - 1] = p_[j]; p_[j] = t;
        }
    }
private:
    std::size_t n_;
    int* p_;
};

struct Row {
    double insert_ns{0}, find_ns{0}, erase_ns{-1};
    std::size_t height{0};
    double cmp_find{0}, rot_ins{-1}, rot_del{-1};
};

std::uint64_t g_checksum = 0;

Row run_treap(const KeyArray& ins, const KeyArray& look, std::uint32_t seed) {
    const double n = static_cast<double>(ins.size());
    Row r;
    SearchTree t(seed);
    TreeMetrics mi, mf, me;
    { ScopedTimer tm(mi.elapsed_us);
      for (std::size_t i = 0; i < ins.size(); ++i) t.insert(ins[i], ins[i], mi); }
    r.height = t.height();
    { ScopedTimer tm(mf.elapsed_us);
      for (std::size_t i = 0; i < look.size(); ++i) {
          int out = 0;
          if (t.find(look[i], out, mf)) g_checksum += static_cast<std::uint32_t>(out);
      } }
    { ScopedTimer tm(me.elapsed_us);
      for (std::size_t i = 0; i < look.size(); ++i) t.erase(look[i], me); }
    r.insert_ns = mi.elapsed_us * 1000.0 / n;
    r.find_ns = mf.elapsed_us * 1000.0 / n;
    r.erase_ns = me.elapsed_us * 1000.0 / n;
    r.cmp_find = static_cast<double>(mf.key_compares) / n;
    r.rot_ins = static_cast<double>(mi.rotations) / n;
    r.rot_del = static_cast<double>(me.rotations) / n;
    return r;
}

Row run_bst(const KeyArray& ins, const KeyArray& look) {
    const double n = static_cast<double>(ins.size());
    Row r;
    PlainBST t;
    TreeMetrics mi, mf;
    { ScopedTimer tm(mi.elapsed_us);
      for (std::size_t i = 0; i < ins.size(); ++i) t.insert(ins[i], ins[i], mi); }
    r.height = t.height();
    { ScopedTimer tm(mf.elapsed_us);
      for (std::size_t i = 0; i < look.size(); ++i) {
          int out = 0;
          if (t.find(look[i], out, mf)) g_checksum += static_cast<std::uint32_t>(out);
      } }
    r.insert_ns = mi.elapsed_us * 1000.0 / n;
    r.find_ns = mf.elapsed_us * 1000.0 / n;
    r.cmp_find = static_cast<double>(mf.key_compares) / n;
    return r;
}

Row run_map(const KeyArray& ins, const KeyArray& look) {
    const double n = static_cast<double>(ins.size());
    Row r;
    std::map<int, int> t;
    double ti = 0, tf = 0, te = 0;
    { ScopedTimer tm(ti);
      for (std::size_t i = 0; i < ins.size(); ++i) t[ins[i]] = ins[i]; }
    { ScopedTimer tm(tf);
      for (std::size_t i = 0; i < look.size(); ++i) {
          auto it = t.find(look[i]);
          if (it != t.end()) g_checksum += static_cast<std::uint32_t>(it->second);
      } }
    { ScopedTimer tm(te);
      for (std::size_t i = 0; i < look.size(); ++i) t.erase(look[i]); }
    r.insert_ns = ti * 1000.0 / n;
    r.find_ns = tf * 1000.0 / n;
    r.erase_ns = te * 1000.0 / n;
    r.cmp_find = -1;
    return r;
}

void print(const char* s, const char* w, std::size_t n, int rep, const Row& r) {
    std::printf("%s,%s,%zu,%d,%.2f,%.2f,%.2f,%zu,%.3f,%.3f,%.3f\n",
                s, w, n, rep, r.insert_ns, r.find_ns, r.erase_ns, r.height,
                r.cmp_find, r.rot_ins, r.rot_del);
    std::fflush(stdout);
}

}

int main(int argc, char** argv) {
    const int reps = argc > 1 ? std::atoi(argv[1]) : 5;
    const int max_log2 = argc > 2 ? std::atoi(argv[2]) : 20;

    std::printf("structure,workload,n,rep,insert_ns,find_ns,erase_ns,"
                "height,cmp_find,rot_ins,rot_del\n");

    for (int lg = 10; lg <= max_log2; ++lg) {
        const std::size_t n = std::size_t{1} << lg;
        for (int rep = 0; rep < reps; ++rep) {
            const std::uint32_t seed = 1000u * static_cast<std::uint32_t>(lg) +
                                       static_cast<std::uint32_t>(rep);
            std::mt19937 rng(seed);

            KeyArray sorted(n), random(n), lookup(n);
            for (std::size_t i = 0; i < n; ++i) {
                sorted[i] = random[i] = lookup[i] = static_cast<int>(i);
            }
            random.shuffle(rng);
            lookup.shuffle(rng);  // finds/erases in an order independent of inserts

            print("treap", "random", n, rep, run_treap(random, lookup, seed));
            print("treap", "sorted", n, rep, run_treap(sorted, lookup, seed));
            print("bst", "random", n, rep, run_bst(random, lookup));
            if (lg <= BST_SORTED_MAX_LOG2) {
                print("bst", "sorted", n, rep, run_bst(sorted, lookup));
            }
            print("stdmap", "random", n, rep, run_map(random, lookup));
            print("stdmap", "sorted", n, rep, run_map(sorted, lookup));
        }
    }
    std::cerr << "checksum " << g_checksum << "\n";
    return 0;
}
