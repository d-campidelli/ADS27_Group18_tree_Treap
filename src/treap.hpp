#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

#include "metrics.hpp"

struct Node {
    int key, value;
    std::uint32_t priority;  // [OURS] random, drawn once at insertion
    Node* left {nullptr};
    Node* right {nullptr};
    Node* parent {nullptr};
};

class SearchTree {
public:
    // [OURS] a fixed seed gives the same priorities on every run
    explicit SearchTree(std::uint32_t seed = 42);
    ~SearchTree();

    // [OURS] no copies: two trees must never delete the same nodes
    SearchTree(const SearchTree&) = delete;
    SearchTree& operator=(const SearchTree&) = delete;

    // Required by the course interface
    void insert(int key, int val, heritage::TreeMetrics& m);
    bool find(int key, int& out, heritage::TreeMetrics& m) const;
    void inorder(int* out_buf, std::size_t cap) const;
    void clear() noexcept;

    // [OURS] deletion is in the paper but not in the course interface.
    // Returns false if the key is not in the tree.
    bool erase(int key, heritage::TreeMetrics& m);

    // [OURS] for the tests and the benchmark
    std::size_t height() const;     // 0 for an empty tree, 1 for a single node
    bool check_invariants() const;  // key order, heap order and parent pointers

private:
    Node* root {nullptr};
    std::mt19937 gen;

    // Rotates child one level up, above its parent. child must have a parent.
    void rotate_up(Node* child, heritage::TreeMetrics& m);
};
