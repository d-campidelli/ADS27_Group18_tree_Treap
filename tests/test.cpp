// Correctness tests for the Treap (SearchTree)
// main returns 1 if any check fails, 0 otherwise

#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <random>
#include <string>

#include "treap.hpp"

using heritage::TreeMetrics;

namespace {

int g_checks = 0;
int g_failures = 0;
const char* g_current = "";

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++g_checks;                                                          \
        if (!(cond)) {                                                       \
            ++g_failures;                                                    \
            std::cerr << "  FAIL [" << g_current << "] " << __FILE__ << ":"  \
                      << __LINE__ << ": " #cond "\n";                        \
        }                                                                    \
    } while (0)

class Buffer {
public:
    explicit Buffer(std::size_t n) : n_(n), p_(new int[n]) { fill(); }
    ~Buffer() { delete[] p_; }
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;
    void fill() { for (std::size_t i = 0; i < n_; ++i) p_[i] = SENTINEL; }
    int* data() { return p_; }
    int operator[](std::size_t i) const { return p_[i]; }
    static constexpr int SENTINEL = 0x5A5A5A5A;
private:
    std::size_t n_;
    int* p_;
};

// Number of nodes in the tree, measured through inorder()
std::size_t count_nodes(const SearchTree& t, std::size_t upper_bound) {
    Buffer b(upper_bound + 1);
    t.inorder(b.data(), upper_bound + 1);
    std::size_t k = 0;
    while (k < upper_bound + 1 && b[k] != Buffer::SENTINEL) ++k;
    return k;
}

// inorder() must match the keys of the oracle, in order
bool same_keys(const SearchTree& t, const std::map<int, int>& ref) {
    Buffer b(ref.size() + 1);
    t.inorder(b.data(), ref.size() + 1);
    std::size_t i = 0;
    for (const auto& kv : ref) {
        if (b[i] != kv.first) return false;
        ++i;
    }
    return b[ref.size()] == Buffer::SENTINEL;  // nothing extra written
}

double log2d(double x) { return std::log2(x); }

//tests

void test_empty() {
    g_current = "empty tree";
    TreeMetrics m;
    SearchTree t(1);
    int out = -7;
    CHECK(!t.find(0, out, m));
    CHECK(out == -7);
    CHECK(t.height() == 0);
    CHECK(t.check_invariants());
    CHECK(!t.erase(0, m));
    Buffer b(4);
    t.inorder(b.data(), 4);
    CHECK(b[0] == Buffer::SENTINEL);
    t.clear();
    t.clear();
    CHECK(t.height() == 0);
}

void test_single() {
    g_current = "single node";
    TreeMetrics m;
    SearchTree t(1);
    t.insert(5, 50, m);
    int out = 0;
    CHECK(t.find(5, out, m) && out == 50);
    CHECK(!t.find(4, out, m));
    CHECK(!t.find(6, out, m));
    CHECK(t.height() == 1);
    CHECK(t.check_invariants());
    CHECK(m.node_allocs == 1);
    CHECK(m.rotations == 0);
    Buffer b(3);
    t.inorder(b.data(), 3);
    CHECK(b[0] == 5 && b[1] == Buffer::SENTINEL);
    CHECK(t.erase(5, m));
    CHECK(t.height() == 0);
    CHECK(!t.find(5, out, m));
    CHECK(t.check_invariants());
}

// Inserting a key that is already present leaves the treap unchanged
void test_duplicates() {
    g_current = "duplicate keys";
    TreeMetrics m;
    SearchTree t(2);
    t.insert(10, 1, m);
    t.insert(10, 2, m);
    t.insert(10, 3, m);
    int out = 0;
    CHECK(t.find(10, out, m) && out == 1);
    CHECK(count_nodes(t, 3) == 1);
    CHECK(m.node_allocs == 1);
    CHECK(t.check_invariants());
}

void test_extreme_keys() {
    g_current = "extreme and negative keys";
    TreeMetrics m;
    SearchTree t(3);
    const int keys[] = {0, -1, 1, INT_MIN, INT_MAX, INT_MIN + 1, INT_MAX - 1, -1000};
    for (int k : keys) t.insert(k, k / 2, m);
    std::map<int, int> ref;
    for (int k : keys) ref[k] = k / 2;
    CHECK(t.check_invariants());
    CHECK(same_keys(t, ref));
    for (int k : keys) {
        int out = 0;
        CHECK(t.find(k, out, m) && out == k / 2);
    }
}


void test_sorted_input(bool ascending) {
    g_current = ascending ? "ascending input" : "descending input";
    const int n = 20000;
    TreeMetrics m;
    SearchTree t(4);
    for (int i = 0; i < n; ++i) {
        int k = ascending ? i : n - 1 - i;
        t.insert(k, -k, m);
    }
    CHECK(t.check_invariants());
    CHECK(count_nodes(t, n) == static_cast<std::size_t>(n));
    // Expected height ~ 3 log2 n; a degenerate tree would have height n.
    CHECK(t.height() <= static_cast<std::size_t>(4 * log2d(n)));
    Buffer b(n);
    t.inorder(b.data(), n);
    bool sorted = true;
    for (int i = 0; i < n; ++i) if (b[i] != i) sorted = false;
    CHECK(sorted);
}

void test_inorder_cap() {
    g_current = "inorder with small cap";
    TreeMetrics m;
    SearchTree t(5);
    for (int k : {50, 20, 80, 10, 30, 70, 90}) t.insert(k, 0, m);
    Buffer b(8);
    t.inorder(b.data(), 3);
    CHECK(b[0] == 10 && b[1] == 20 && b[2] == 30);
    CHECK(b[3] == Buffer::SENTINEL);
    b.fill();
    t.inorder(b.data(), 0);
    CHECK(b[0] == Buffer::SENTINEL);
    b.fill();
    t.inorder(b.data(), 8);
    CHECK(b[6] == 90 && b[7] == Buffer::SENTINEL);
}

void test_erase_cases() {
    g_current = "erase";
    TreeMetrics m;
    SearchTree t(6);
    std::map<int, int> ref;
    for (int k = 1; k <= 15; ++k) { t.insert(k, k * 10, m); ref[k] = k * 10; }
    CHECK(!t.erase(0, m));
    CHECK(!t.erase(16, m));
    CHECK(!t.erase(100, m));
    // Erase in a mixed order: covers leaves, internal nodes and the root
    for (int k : {8, 1, 15, 4, 12, 2, 14, 6, 10}) {
        CHECK(t.erase(k, m));
        ref.erase(k);
        CHECK(t.check_invariants());
        CHECK(same_keys(t, ref));
        int out = 0;
        CHECK(!t.find(k, out, m));
        CHECK(!t.erase(k, m));
    }
    for (const auto& kv : ref) {
        int out = 0;
        CHECK(t.find(kv.first, out, m) && out == kv.second);
    }
    // Erase everything left, then the tree must be empty and reusable.
    for (const auto& kv : ref) CHECK(t.erase(kv.first, m));
    CHECK(t.height() == 0);
    CHECK(t.check_invariants());
    t.insert(42, 1, m);
    CHECK(t.height() == 1 && t.check_invariants());
}

void test_clear_and_reuse() {
    g_current = "clear and reuse";
    TreeMetrics m;
    SearchTree t(7);
    for (int i = 0; i < 1000; ++i) t.insert(i * 7 % 1000, i, m);
    t.clear();
    CHECK(t.height() == 0);
    int out = 0;
    CHECK(!t.find(3, out, m));
    for (int i = 0; i < 100; ++i) t.insert(i, i, m);
    CHECK(count_nodes(t, 100) == 100);
    CHECK(t.check_invariants());
}

// Random mix of operations, compared against std::map after every step.
void test_random_vs_map(std::uint32_t seed) {
    static std::string name;
    name = "random ops vs std::map, seed " + std::to_string(seed);
    g_current = name.c_str();
    TreeMetrics m;
    SearchTree t(seed);
    std::map<int, int> ref;
    std::mt19937 rng(seed * 7919u + 1u);
    std::uniform_int_distribution<int> key(-500, 500);
    std::uniform_int_distribution<int> op(0, 9);
    bool ok = true;
    for (int step = 0; step < 20000 && ok; ++step) {
        int k = key(rng);
        int o = op(rng);
        if (o < 5) {
            t.insert(k, step, m);
            ref.emplace(k, step);
        } else if (o < 8) {
            int out = 0;
            bool got = t.find(k, out, m);
            auto it = ref.find(k);
            if (got != (it != ref.end())) ok = false;
            if (got && out != it->second) ok = false;
        } else {
            bool got = t.erase(k, m);
            if (got != (ref.erase(k) == 1)) ok = false;
        }
        if (step % 500 == 0 && !(t.check_invariants() && same_keys(t, ref))) ok = false;
    }
    CHECK(ok);
    CHECK(t.check_invariants());
    CHECK(same_keys(t, ref));
}

// Same seed and same input must give the same tree
void test_determinism() {
    g_current = "same seed, same tree";
    TreeMetrics m1, m2;
    SearchTree a(99), b(99);
    std::mt19937 rng(123);
    for (int i = 0; i < 5000; ++i) {
        int k = static_cast<int>(rng() % 100000);
        a.insert(k, i, m1);
        b.insert(k, i, m2);
    }
    CHECK(a.height() == b.height());
    CHECK(m1.rotations == m2.rotations);
    CHECK(m1.key_compares == m2.key_compares);
}

void test_metrics() {
    g_current = "metrics";
    const int n = 50000;
    TreeMetrics m;
    SearchTree t(8);
    for (int i = 0; i < n; ++i) t.insert(i, i, m);
    CHECK(m.node_allocs == static_cast<std::uint64_t>(n));
    CHECK(m.key_compares > 0);
    // Theory (Seidel & Aragon): fewer than 2 rotations per insertion on average
    double rot_per_insert = static_cast<double>(m.rotations) / n;
    CHECK(rot_per_insert > 0.5 && rot_per_insert < 2.5);
    CHECK(m.max_depth > 0 && m.max_depth <= static_cast<std::size_t>(n));

    TreeMetrics f;
    int out = 0;
    t.find(n / 2, out, f);
    CHECK(f.key_compares >= 1);
    CHECK(f.key_compares <= t.height() * 2);

    }
}

int main() {
    test_empty();
    test_single();
    test_duplicates();
    test_extreme_keys();
    test_sorted_input(true);
    test_sorted_input(false);
    test_inorder_cap();
    test_erase_cases();
    test_clear_and_reuse();
    for (std::uint32_t s : {1u, 2u, 3u, 42u, 2026u}) test_random_vs_map(s);
    test_determinism();
    test_metrics();

    std::cout << (g_checks - g_failures) << "/" << g_checks << " checks passed\n";
    if (g_failures) {
        std::cout << g_failures << " FAILED\n";
        return 1;
    }
    std::cout << "ALL TESTS PASSED\n";
    return 0;
}
