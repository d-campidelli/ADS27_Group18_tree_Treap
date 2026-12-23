#include "treap.hpp"

// recursive for deleting children first, then the node itself.
static void delete_subtree(Node* t) noexcept {
    if (t == nullptr) {
        return;
    }
    delete_subtree(t->left);
    delete_subtree(t->right);
    delete t;
}

// Writes the keys of t in increasing order, starting at out_buf[pos], and stops at cap.
static void inorder_subtree(const Node* t, int* out_buf, std::size_t cap, std::size_t& pos) {
    if (t == nullptr || pos >= cap) {
        return;
    }
    inorder_subtree(t->left, out_buf, cap, pos);
    if (pos < cap) {
        out_buf[pos] = t->key;
        pos++;
    }
    inorder_subtree(t->right, out_buf, cap, pos);
}

static std::size_t subtree_height(const Node* t) {
    if (t == nullptr) {
        return 0;
    }
    std::size_t l = subtree_height(t->left);
    std::size_t r = subtree_height(t->right);
    return 1 + (l > r ? l : r);
}

// Every key in t must be > *low and < *high (nullptr means no limit on that side).
static bool check_subtree(const Node* t, const Node* parent, const int* low, const int* high) {
    if (t == nullptr) {
        return true;
    }
    if (t->parent != parent) {
        return false;
    }
    if (low != nullptr && t->key <= *low) {
        return false;
    }
    if (high != nullptr && t->key >= *high) {
        return false;
    }
    if (parent != nullptr && t->priority > parent->priority) {
        return false;
    }
    return check_subtree(t->left, t, low, &t->key) && check_subtree(t->right, t, &t->key, high);
}


SearchTree::SearchTree(std::uint32_t seed) : gen(seed) {}

SearchTree::~SearchTree() {
    clear();
}

//rotation involves swapping 2 nodes, achieved by changing the pointers

void SearchTree::rotate_up(Node* child, heritage::TreeMetrics& m) {
    Node* parent = child->parent;
    Node* grandparent = parent->parent;

    // give the child's inner subtree to the parent, then put the parent below the child
    if (child == parent->left) {
        parent->left = child->right;
        if (child->right != nullptr) {
            child->right->parent = parent;
        }
        child->right = parent;
    } else {
        parent->right = child->left;
        if (child->left != nullptr) {
            child->left->parent = parent;
        }
        child->left = parent;
    }
    parent->parent = child;

    // now point the grandparent at the child, "skipping" the parent.
    // child and parent have swapped levels, their priorities don't change
    child->parent = grandparent;
    if (grandparent == nullptr) {
        root = child;
    } else if (grandparent->left == parent) {
        grandparent->left = child;
    } else {
        grandparent->right = child;
    }

    m.rotations++;
}

// Insertion: attach the item as a leaf, then rotate it up as long as its parent has a smaller priority.
void SearchTree::insert(int key, int val, heritage::TreeMetrics& m) {
    // find the parent of the new leaf
    Node* parent = nullptr;
    Node* cur = root;
    std::size_t depth = 0;
    while (cur != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == cur->key) {
            return;
        }
        parent = cur;
        cur = (key < cur->key) ? cur->left : cur->right;
    }

//the paper suggest using large integers as priorities, like 2^31. we use cpp full range of unsigned integers 2^32 -1
    Node* node = new Node{key, val, static_cast<std::uint32_t>(gen())};
    m.node_allocs++;

    // attach it as a leaf
    node->parent = parent;
    if (parent == nullptr) {
        root = node;
    } else if (key < parent->key) {
        parent->left = node;
    } else {
        parent->right = node;
    }
    depth++;
    if (depth > m.max_depth) {
        m.max_depth = depth;
    }

    //while the parent priority is inferior than our node, it calls a rotate of those 2.
    //it stops when the node is in the correct priority height
    while (node->parent != nullptr && node->parent->priority < node->priority) {
        rotate_up(node, m);
    }
}

//search: the usual search in a binary search tree, priorities are ignored.
//if the key is not found, out is left unchanged.
bool SearchTree::find(int key, int& out, heritage::TreeMetrics& m) const {
    const Node* cur = root;
    std::size_t depth = 0;
    while (cur != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == cur->key) {
            out = cur->value;
            return true;
        }
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return false;
}

//deletion: the inverse of insertion: rotate the node down until it is a leaf,
//then remove it. The child with the larger priority is the one that goes up, so heap
//order still holds between the other nodes.
bool SearchTree::erase(int key, heritage::TreeMetrics& m) {
    Node* node = root;
    std::size_t depth = 0;
    while (node != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == node->key) {
            break;
        }
        node = (key < node->key) ? node->left : node->right;
    }
    if (node == nullptr) {
        return false;
    }

    //rotating a child up moves node one level down
    while (node->left != nullptr || node->right != nullptr) {
        Node* child;
        if (node->left == nullptr) {
            child = node->right;
        } else if (node->right == nullptr) {
            child = node->left;
        } else if (node->left->priority > node->right->priority) {
            child = node->left;
        } else {
            child = node->right;
        }
        rotate_up(child, m);
    }

    //node is a leaf now, unlink it from its parent and free it
    if (node->parent == nullptr) {
        root = nullptr;
    } else if (node->parent->left == node) {
        node->parent->left = nullptr;
    } else {
        node->parent->right = nullptr;
    }
    delete node;
    return true;
}

//if the tree has more than cap keys, only the smallest cap keys are written.
void SearchTree::inorder(int* out_buf, std::size_t cap) const {
    std::size_t pos = 0;
    inorder_subtree(root, out_buf, cap, pos);
}


void SearchTree::clear() noexcept {
    delete_subtree(root);
    root = nullptr;
}

std::size_t SearchTree::height() const {
    return subtree_height(root);
}

bool SearchTree::check_invariants() const {
    return check_subtree(root, nullptr, nullptr, nullptr);
}
