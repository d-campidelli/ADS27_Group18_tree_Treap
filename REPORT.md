# Treaps

**Group 18**: *Dante Campidelli, Silvia Ianni, Filippo Nassini*

## 1. Historical Sources

The primary source of this report is the paper in which the treap was proposed as a balanced search tree:

> C. R. Aragon and R. G. Seidel, "Randomized Search Trees", *Proc. 30th Annual Symposium on Foundations of Computer Science (FOCS)*, IEEE, 1989, pp. 540–545 [1].

It is an extended abstract. It defines the treap, describes its operations in words, states the bounds on their expected cost, and sketches the proofs. In 1996, the same authors published a longer version in *Algorithmica*, with complete proofs and recursive pseudocode [2]. We use it to clarify the points on which the original paper is silent, and we always indicate when this occurs.

The remaining sources have a supporting role. The works on the precursors of the treap [4, 5, 13] and on its descendants [6–8] are used to reconstruct its history, while its current uses are documented by source code and official documentation [9–12]. CLRS [3] is used only for standard terminology.

## 2. Historical context 

### 2.1 The problem: keeping a search tree balanced

A *dictionary* is a structure that maintains a set of items, each identified by a *key*, and supports search, insertion and deletion. A classical implementation is the *binary search tree* (BST), in which, for every node, the keys in the left subtree are smaller than its own key and those in the right subtree are larger [3, Ch. 12]. Every operation follows a path from the *root*, so its cost is proportional to the *depth* of the node it reaches. The efficiency of a BST therefore depends entirely on its shape.

The shape, in turn, depends on the order of the updates. If the $n$ keys are inserted in random order, the expected depth of a node is logarithmic. If they arrive in sorted order, however, each new node becomes the child of the previous one, and the tree degenerates into a chain in which operations take linear time. Random order cannot be taken for granted, because real inputs often contain long sorted runs. Moreover, the usual deletion algorithms do not preserve the randomness of the tree, even if it was initially built in random order [6].

If all the keys are known in advance, it is easy to build a tree in which no node has depth greater than $\log_2(n+1)$ [1, Sec. 1]. The difficulty is to maintain a small depth while items are inserted and deleted unpredictably, without rebuilding the tree after each update.

### 2.2 Earlier approaches

The solutions available in 1989 restructured the tree by means of *rotations*. A rotation moves a child above its parent by changing a constant number of pointers, and preserves the left-to-right order of the keys [3, Sec. 13.2]. In the following figure, $x$ and $y$ are nodes, while $A$, $B$ and $C$ are subtrees:

![Right and left rotation](images/tree_rotation.png)

In both configurations the keys appear in the same left-to-right order: $A$, $x$, $B$, $y$, $C$. A rotation therefore changes the depth of the nodes without violating the search rule, and a suitable sequence of rotations can shorten a branch that has become too long.

The remaining question is when to rotate, and in which direction. The earliest answer was given by Adel'son-Vel'skii and Landis in 1962, with the structure now known as the AVL tree [1, Sec. 1]. It requires that, at every node, the heights of the two subtrees differ by at most one. Each node stores information about this difference, and whenever an update violates the condition, rotations are applied to restore it. Several later structures follow the same scheme with a different balance condition:
 
| Structure | Authors and year | Balance condition |
|---|---|---|
| AVL trees | Adel'son-Vel'skii and Landis, 1962 | The heights of the two subtrees of a node differ by at most one |
| (*a*, *b*)-trees | Bayer and McCreight, 1972 | Each internal node, except possibly the root, has between *a* and *b* children, and all leaves have the same depth |
| BB(α)-trees | Nievergelt and Reingold, 1973 | The sizes of the two subtrees of a node remain within a fixed proportion, determined by α |
| Red-black trees | Guibas and Sedgewick, 1978 | Nodes are coloured red or black, and rules on the colours limit the length of every path |

These structures guarantee $O(\log n)$ time per operation in the worst case, but they must store balance information in the nodes, and their restructuring algorithms are relatively complex [1, Sec. 1].

Splay trees, introduced by Sleator and Tarjan in 1985, avoid both disadvantages. They store no balance information and follow a very simple rule, which moves every accessed item to the root. Their $O(\log n)$ bound is amortized, that is, it holds on average over a sequence of operations. The tree, however, is restructured at every access, including searches. Aragon and Seidel observe that this is unsuitable in two situations [1, Sec. 1]:

1. **When rotations are expensive.** Some structures used in computational geometry, such as *range trees*, attach to each node a second structure that describes the items in its subtree. Since a rotation changes the content of the subtrees involved, these secondary structures must be completely recomputed. A method that performs many rotations is then unusable.
2. **When writing to memory is expensive.** In a system with a cache or with paging, data are transferred between a fast memory and a slower one. A block of data that has been modified must eventually be written back to the slower memory, whereas an unmodified one need not be. A search that modifies the tree therefore causes additional transfers.

These observations define the objective of the 1989 paper: an algorithm as simple as that of splay trees, but with few rotations per update and with searches that do not modify the tree.

### 2.3 The idea of Aragon and Seidel

#### Trees and heap
A binary search tree built by inserting the keys in random order has, on average, a small depth. The obstacle is that the order of arrival is determined by the user and may be unfavourable. Aragon and Seidel overcame this obstacle by separating the shape of the tree from the order of arrival. When an item is inserted, the algorithm assigns it a random number, called its *priority*. The tree is then always kept in the shape that it would have if the items had been inserted in order of decreasing priority.

As the priorities are random, this imaginary order is random as well, even when the real one is sorted. The randomness is therefore no longer expected from the input, but supplied by the algorithm. In such a tree, every node has a lower priority than its parent, because the parent would have been inserted first. In computer science, this property is the *heap order*. A tree in which no node has a higher priority than its parent is called a *max-heap*, and its root contains the highest priority [3, Sec. 6.1]. 

The name reflects this double nature, since it combines the words *tree* and *heap*.

### 2.4 Rediscovery and terminology

Although the method was new, the structure on which it is based was not. Aragon and Seidel acknowledge this in a footnote: Herbert Edelsbrunner had pointed out to them that the same data structure had been introduced in 1980 by Jean Vuillemin, under the name *Cartesian tree* [1, footnote 1].

A Cartesian tree stores items that have two values. It is a binary search tree with respect to the first value and a heap with respect to the second [13]. An ordinary binary search tree can also be regarded as a Cartesian tree in which the second value is the time of insertion, because every node is inserted after its parent [13]. In their work, Aragon and Seidel replaced the time of insertion, which the algorithm cannot control, with a random number, which it can. 

The word "treap" also has an earlier history. According to the same footnote, it was first used by Edward McCreight for a different structure, which he later renamed *priority search tree*. That structure also combines search order and heap order, but both values belong to the data and are used to answer geometric queries [5]. In the treap of Aragon and Seidel, instead, the priority has no meaning for the user and serves only to balance the tree.

### 2.5 Unusual design choices

- **The priorities must remain hidden.** A user who knew them could construct a highly unbalanced tree with a polynomial number of updates. The bounds therefore assume that they are concealed [1, Sec. 3].
- **Very few random bits are needed.** The bits of a priority can be generated one at a time, only when a comparison requires them. An insertion then needs fewer than 12 random bits on average, and a deletion fewer than 8 [1, Sec. 3].
- **The priorities need not be stored.** Following a suggestion by Daniel Sleator, the authors note that a priority can be recomputed from the item by a hash function whenever it is needed, which saves space [1, Sec. 3].
- **A parallel development.** In the same period, William Pugh proposed skip lists, which also replace balancing rules with random choices. The 1996 version describes the performance of the two structures as virtually identical [2, Sec. 8].

## 3. Algorithm Reconstruction and Pseudocode

The 1989 paper contains no pseudocode. It defines the treap precisely, but describes the operations on it only in words [1, Sec. 2]. The reconstruction therefore consists in translating this description into explicit procedures. Such a translation requires some details that the description leaves open. When this occurs, we refer to the 1996 version, in which the same authors provide recursive pseudocode for the elementary operations [2, Fig. 3]. When neither paper provides an answer, the choice is ours.

Section 3.4 summarises the origin of each element.

### 3.1 Definition and representation

A treap is a binary tree in which each node has a key and a priority, and every node $x$ satisfies two conditions [1, Sec. 2]:

- **in-order:** the keys in the left subtree of $x$ are smaller than `x.key`, and those in the right subtree are larger;
- **heap-order:** if $x$ is not the root, `x.priority` is not greater than `x.parent.priority`.

If all keys and priorities are distinct, there is exactly one treap for a given set of items. The item with the highest priority must be the root, the keys determine which items belong to each subtree, and the same argument applies recursively. Each node has the following fields:
 
| Field | Content | Origin |
|---|---|---|
| `key` | The value that identifies the item | [1, Sec. 2] |
| `priority` | The random value that determines the shape of the tree | [1, Sec. 2] |
| `left`, `right` | Pointers to the two children, or `NIL` | Binary tree structure in [1, Sec. 2] |
| `parent` | Pointer to the parent, or `NIL` for the root | Required by the project interface |
| `value` | The data associated with the key | Required by the project interface |
 
>The `parent` field deserves a comment. The 1996 pseudocode does not use it, because its procedures are recursive and return to the parent when each call ends [2, Fig. 3]. The 1989 text, instead, describes insertion as a movement from a leaf towards the root, in which each node is compared with its parent. With a `parent` field, this description can be translated directly into a loop. We therefore adopt the iterative form, which is closer to the wording of the primary source.

In the procedures below, `NIL` denotes the absence of a node and corresponds to `nullptr` in C++.

### 3.2 Pseudocode

**Rotations.** They implement the transformation shown in Section 2.2. A right rotation at $y$ moves its left child above it; a left rotation at $x$ moves its right child above it.

```text
ROTATE-RIGHT(T, y)                       // requires y.left ≠ NIL
    x ← y.left
    y.left ← x.right
    if x.right ≠ NIL: x.right.parent ← y
    x.parent ← y.parent
    if y.parent = NIL:            T.root ← x
    else if y = y.parent.left:    y.parent.left ← x
    else:                         y.parent.right ← x
    x.right ← y
    y.parent ← x

ROTATE-LEFT(T, x)                        // requires x.right ≠ NIL
    y ← x.right
    x.right ← y.left
    if y.left ≠ NIL: y.left.parent ← x
    y.parent ← x.parent
    if x.parent = NIL:            T.root ← y
    else if x = x.parent.left:    x.parent.left ← y
    else:                         x.parent.right ← y
    y.left ← x
    x.parent ← y
```

**Search.** It is identical to search in an ordinary BST. The priorities are ignored and the tree is not modified.

**Insertion.** The paper divides it into two phases. The new item is first attached as a leaf in the position determined by its key. It is then rotated upwards "as long as it has a parent with smaller priority", or until it becomes the root [1, Sec. 2].

```text
INSERT(T, k, v, pr = RANDOM())
    p ← NIL;  x ← T.root                 // phase 1: attach as a leaf
    while x ≠ NIL
        p ← x
        if k < x.key:       x ← x.left
        else if k > x.key:  x ← x.right
        else:               return       // key already present
    z ← NEW-NODE(k, v, pr);  z.parent ← p
    if p = NIL:             T.root ← z
    else if k < p.key:      p.left ← z
    else:                   p.right ← z

    while z.parent ≠ NIL and z.parent.priority < z.priority    // phase 2: rotate up
        if z = z.parent.left:  ROTATE-RIGHT(T, z.parent)
        else:                  ROTATE-LEFT(T, z.parent)
```

The following example inserts key 40 with priority 85. Each node shows its key and its priority p; the new node is highlighted.

![Insertion of key 40 with priority 85](images/insertion_example.png)

The new item is rotated above 30 and 20, whose priorities are lower, and stops below 50, whose priority is higher.

**Deletion.** The paper obtains it by "inverting" the insertion. The node is rotated downwards until it becomes a leaf, and is then removed. At each step the child with the higher priority moves up, because it will become the parent of the other.

```text
DELETE(T, k)
    x ← SEARCH(T, k)                     // standard BST search
    if x ≠ NIL: SINK-AND-REMOVE(T, x)

SINK-AND-REMOVE(T, x)
    while x.left ≠ NIL or x.right ≠ NIL  // rotate down to a leaf
        if x.right = NIL or (x.left ≠ NIL and x.left.priority > x.right.priority)
            ROTATE-RIGHT(T, x)
        else
            ROTATE-LEFT(T, x)
    if x.parent = NIL:          T.root ← NIL
    else if x = x.parent.left:  x.parent.left ← NIL
    else:                       x.parent.right ← NIL
    free x
```

**Split and join.** The paper shows that these operations can be derived from the previous ones. To split a treap at a value $a$, an item with key $a$ and infinite priority is inserted. By heap-order it becomes the root, and by in-order its two subtrees contain exactly the keys smaller and larger than $a$. To join two treaps, they are attached to a temporary root, which is then deleted.

```text
SPLIT(T, a)                              // requires that a is not a key of T
    INSERT(T, a, –, +∞)                  // the new node becomes the root
    r ← T.root
    (T1.root, T2.root) ← (r.left, r.right), with parent pointers set to NIL
    free r
    return (T1, T2)                      // keys < a, keys > a

JOIN(T1, T2)                             // requires keys of T1 < keys of T2
    T.root ← r ← temporary node with subtrees T1 and T2
    SINK-AND-REMOVE(T, r)
    return T
```

These two operations complete the reconstruction, although the project interface does not require them.

### 3.3 Correctness

In-order is preserved because a new key is attached in the position reached by a search, and because neither rotations nor the removal of a leaf alter the order of the other keys. Only heap-order must therefore be verified.

After the first phase of the insertion, the only possible violation is between the new node $z$ and its parent, since the rest of the tree was already a valid treap. If $z$ has a higher priority, a rotation moves it above its parent. All the nodes now below $z$ are its former parent and descendants of that parent, so none of them has a higher priority than $z$. The only possible violation is now between $z$ and its new parent. Since $z$ rises by one level at each step, the procedure terminates, and at that point heap-order holds everywhere.

In a deletion, the child that moves up has the higher priority and can correctly be the parent of the other. Any violation therefore involves only the node to be deleted, and disappears when it is removed.

By the uniqueness property of Section 3.1, the final tree depends only on the items and on their priorities, and not on the order of the operations.

### 3.4 What comes from the paper and what does not

| Element | Origin |
|---|---|
| Definition, rotations, two-phase insertion, deletion by downward rotations, split and join | [1, Sec. 2 and Fig. 1] |
| Behaviour when an existing key is inserted; choice of the right child when priorities are equal in a deletion | [2, Fig. 3] |
| Update of the parent pointers in a rotation | Standard procedure [3, Sec. 13.2] |
| Iterative form, tests for a missing child, detachment and release of the removed node | Ours |
| Type and generator of the priorities, fixed seed, `erase` as an additional function | Ours |

The tests for a missing child are necessary because a node may have only one child, a case that the 1989 text does not discuss. The 1996 version avoids them by representing every missing child with a special node of priority $-\infty$.

**Implementation choices.** Some decisions concern the C++ program and do not derive from the paper. The required `Node` has no priority, so we added a 32-bit unsigned field. Priorities are generated by `std::mt19937`, with a seed passed to the constructor so that every run can be reproduced. We also added `erase`, which implements the deletion described in the paper but is not required by the interface. `inorder` and `clear` are recursive, so their stack depth equals the height of the tree, which is logarithmic in expectation.

### 3.5 Ambiguities in the source

1. **Equal keys.** The definition in [1] admits equal keys in the left subtree, but the paper then assumes that all keys are distinct, and does not specify what happens when an existing key is inserted. We follow the 1996 version, which uses strict inequalities and leaves the treap unchanged.
2. **Equal priorities.** The theory assumes continuous random priorities, for which ties have probability zero. The paper adds that random integers from a large range, such as 0 to $2^{31}$, are adequate in practice [1, Sec. 3], but does not discuss the ties that may then occur. We apply the text literally and rotate upwards only if the parent has a strictly *smaller* priority. Heap-order is preserved, although the treap is no longer unique.
3. **Split at an existing key.** The paper does not specify the result when $a$ is already in the treap. In the 1996 pseudocode, inserting an existing key has no effect, so the node with infinite priority would never reach the root. We therefore require that $a$ is not a key of the treap.
4. **Two possible implementations.** The main text derives split and join from insertion and deletion. Footnote 2 states that the opposite is preferable in practice, with split and join as iterative top-down procedures, and that the two forms are operationally equivalent. Since it gives no further details, we reconstruct the version in the main text.

## 4. Correctness and testing

The tests (`tests/test.cpp`, 136 checks) run with AddressSanitizer, so leaks and memory
errors also make them fail. They use three oracles: `std::map` as a reference
implementation, small cases checked by hand, and `check_invariants()` (key order, heap
order, parent pointers) after the operations.

Covered cases: empty tree, single node, duplicate keys (the treap is left unchanged,
Sec. 3.5), `INT_MIN`/`INT_MAX`, 20 000 sorted keys (height must stay ≤ 4 log₂ n),
`inorder` with a small `cap`, erase of leaves, internal nodes and the root, clear and
reuse, 20 000 random operations compared with `std::map` (5 seeds), same seed giving the
same tree, and plausible metrics.

To check the tests themselves, we ran them on three broken treaps (no rotations, no
`delete` in `clear`, a wrong `parent` pointer): all three were caught.


## 5. Complexity and performance analysis

### 5.1 Why a treap behaves like a random BST

With distinct priorities, a treap is the BST obtained by inserting its keys in order of decreasing priority (Section 2.3). Since the priorities are random, all insertion orders are equally likely. The treap therefore always has the shape of a randomly built BST, even when the keys actually arrive in sorted order. All the bounds in this section follow from this property.

The expected values are taken over the random choice of the priorities. No assumption is made about the keys, provided that the operations requested do not depend on the priorities. Depth is counted in nodes, so the root has depth 1 and the depth of a key is also the number of nodes visited to find it.

### 5.2 Expected depth and cost of a search

Consider the item of rank $k$, that is, the *k*-th smallest key among $n$. Its expected depth is [1, Lemma 2; 2, Theorem 4.7]

$$H_k + H_{n-k+1} - 1 < 1 + 2\ln n,$$

where $H_m = 1 + \frac{1}{2} + \dots + \frac{1}{m}$. The average of this expression over all the ranks gives the expected number of nodes visited, which we call comparisons, in a successful search for a key chosen at random:

$$2\left(1 + \frac{1}{n}\right)H_n - 3.$$

This exact value is the one compared with the measurements in Section 6. For large $n$ it grows as $2\ln n$, or about $1.39\log_2 n$ [8], while no node of a perfectly balanced tree has depth greater than $\log_2(n+1)$ [1, Sec. 1]. On average, a treap is therefore somewhat deeper than an ideal tree, but its depth grows at the same logarithmic rate.

### 5.3 Expected cost of an update

An insertion or a deletion consists of a path in the tree, whose expected length is logarithmic, followed by some rotations. The expected number of rotations for the item of rank $k$ is [1, Lemma 2]

$$2 - \frac{1}{k} - \frac{1}{n-k+1} < 2.$$

It is thus bounded by a constant, whatever the size of the tree. If the keys are inserted in increasing order, each new key has rank $k = n$ and the value becomes $1 - \frac{1}{n}$, that is, about one rotation per insertion. If they are inserted in random order, the average approaches 2.

Search, insertion and deletion therefore take expected time $O(\log n)$, and split and join are also logarithmic in the sizes of the treaps involved [1, Theorem 1]. The expected time of an update remains $O(\log n)$ even if rotating a subtree of size $s$ costs $O(s)$ [1, Theorem 1]. This answers the first objection to splay trees in Section 2.2, which concerned expensive rotations. The second is answered by the fact that searches do not write to memory.

### 5.4 Worst case and its probability

The results presented so far concern average behaviour. Unlike AVL or red-black trees, a treap offers no guarantee for a single operation: if the priorities are particularly unfavourable, the tree may still become a chain of height $n$, and an operation may take linear time. An average alone does not exclude that this occurs frequently. The 1996 paper shows that it does not, because the depth of a node is tightly concentrated around its expected value [2, Sec. 4.1].

The authors first give an extreme example. The probability that the node with the smallest key has depth $n$, which means that all the other nodes lie on the path between it and the root, is only $1/n!$ [2, Sec. 4.1]. Since the factorial grows very rapidly, this event is extremely unlikely even for moderate values of $n$.

They then prove a more general result, which concerns any node and any large depth. If $D(x)$ is the depth of a node $x$, then for $n > 1$ and any $c > 1$ [2, Lemma 4.8]

$$\Pr[D(x) \ge 1 + 2c\ln n] < 2\left(\frac{n}{e}\right)^{-c\ln(c/e)}.$$

The parameter $c$ indicates how far the depth exceeds its typical value: the larger $c$ is, the smaller the bound on the probability. From this lemma the authors conclude that a height more than logarithmic is exceedingly unlikely, and that the expected height of the whole tree is also logarithmic. They also recall a result by Devroye, according to which the ratio between the height and $\ln n$ converges to about 4.311 as $n$ increases [2, Sec. 4.1]. This is an asymptotic value: for $n = 2^{20}$ it would give a height of about 60, whereas the height measured in Section 6 is 50.

The worst case is thus possible in theory, but very unlikely when $n$ is large. This is the sense in which the treap replaces a certain guarantee with a probabilistic one.

### 5.5 Space and summary

The space required is $\Theta(n)$. In our implementation each node occupies 40 bytes, which contain the key, the value, three pointers and the priority. The priority is the only field that an ordinary BST with parent pointers would not need.

| Quantity | Expected | Worst case |
|---|---|---|
| Comparisons per successful search | $2(1 + 1/n)H_n - 3$, about $1.39\log_2 n$ for large $n$ | $n$ |
| Height | $\approx 4.311\ln n$ (asymptotic) | $n$ |
| Rotations per insertion or deletion | less than 2 (about 1 for insertions in sorted order) | $O(n)$ |
| `find`, `insert`, `erase` | $O(\log n)$ | $O(n)$ |
| Space | $\Theta(n)$, 40 bytes per node | $\Theta(n)$ |

These quantities count comparisons and rotations, and not the time needed to access memory. The effect of the latter is examined in Section 6.

## 6. Experimental evaluation

**Method.** `bash bench/run_bench.sh` compares the treap with a plain BST (same nodes, no
priorities) and `std::map`, on random and sorted keys, for n = 2¹⁰ … 2²⁰, 5 repetitions
with different seeds (median reported). Machine: see `results/environment.txt`.

| structure | keys | n | insert ns | find ns | height | cmp/find | rot/insert |
|---|---|---|---|---|---|---|---|
| treap | random | 2²⁰ | 1894 | 1905 | 50 | 25.60 | 2.00 |
| treap | sorted | 2²⁰ | 266 | 2080 | 50 | 25.44 | 1.00 |
| plain BST | random | 2²⁰ | 2150 | 2273 | 49 | 25.93 | – |
| plain BST | sorted | 2¹⁴ | 63 777 | 64 100 | 16 384 | 8192.50 | – |
| std::map | random | 2²⁰ | 1746 | 1637 | – | – | – |

Theory at n = 2²⁰: 25.88 comparisons per search.

![Height](results/height.png)
![Comparisons](results/compares.png)
![Rotations](results/rotations.png)
![Time](results/time.png)
![Sorted keys](results/sorted_worstcase.png)

**Results.**

- **Shape:** the treap has the same height on sorted and random keys. The plain BST on
  sorted keys becomes a list and is about 1 200× slower at n = 2¹⁴.
- **Comparisons and rotations** match the theory: within 4% of 2(1+1/n)H_n − 3, and
  2.00 rotations per insertion (1.00 on sorted keys).
- **Time does not follow log n:** above about 2¹⁷ nodes (5 MB) the tree no longer fits
  in the cache, so each step down the tree is a slow memory access. Theory counts
  comparisons; the machine pays for memory.
- **Treap vs `std::map`:** similar times, so the 1989 idea is still competitive.

**Limitations.** One shared virtual machine, so times are noisy; heights, comparisons and
rotations do not depend on the machine.

## 7. Evolution and legacy

### 7.1 Evolution

The main developments after 1989 modified the components of the original proposal, or completed it:

- **Randomized binary search trees** (Martínez and Roura, 1998) base the random choices on the sizes of the subtrees instead of priorities. The resulting trees have the same distribution as treaps, and the sizes also support access by rank [6].
- **Parallel set operations** (Blelloch and Reid-Miller, 1998) use treaps to compute unions, intersections and differences. The same study provides the experimental comparison that was missing in 1989. Aragon and Seidel had only stated that their algorithms "should be fast in practice"; the experiments found them to perform about as well as splay trees, red-black trees and skip lists [7].
- **Zip trees** (Tarjan, Levy and Timmel, 2019) are essentially treaps in which the priorities follow a geometric distribution, and rotations are replaced by operations that separate or merge entire paths. They need fewer random bits and pointer changes, at the cost of an average depth about 8% greater [8].

### 7.2 Use in current systems

Treaps are used in several widely distributed software projects.

#### Go language
The clearest example is the runtime of the Go language, which uses a treap to record the goroutines waiting for a resource, indexed by its memory address. Insertion and deletion are based on rotations, as in the 1989 paper, to which a comment in the source code refers. The only relevant difference is that the root has the lowest priority instead of the highest [9].

#### Bitcoin
A second example is btcd, an implementation of a Bitcoin node, whose database component keeps in two treaps the changes not yet written to disk. These treaps are immutable: an update copies the nodes on the search path instead of modifying them, so a reader can obtain a consistent view of the data simply by keeping a pointer to the root [10].

#### Libraries
Finally, treaps are available as generic containers in the C++ library Boost.Intrusive. The priority is supplied by the user, and can be either stored or computed by hashing, as already suggested in 1989 [11]. They were also included in the LEDA library in the 1990s [2, Sec. 8].

### 7.3 Limitations

#### Linux kernel
Despite the previous examples, treaps have not replaced deterministic balancing. The Linux kernel, for example, uses red-black trees, and its documentation stresses their bounded worst case, with at most two rotations per insertion and three per deletion [12]. A treap cannot offer such a bound for a single operation, which is a disadvantage when response times must be predictable.

### 7.4 What remains relevant today
Two ideas of the original paper nevertheless remain relevant. The first is that random choices made by the algorithm can replace complex balancing rules, without any assumption about the input. The second is that the shape of a structure can be independent of the history of its updates, which simplifies both its analysis and its testing.

## References

1. C. R. Aragon and R. G. Seidel, "Randomized Search Trees", *Proc. 30th FOCS*, IEEE, 1989, pp. 540–545. [doi:10.1109/SFCS.1989.63531](https://doi.org/10.1109/SFCS.1989.63531)
2. R. Seidel and C. R. Aragon, "Randomized Search Trees", *Algorithmica*, vol. 16, 1996, pp. 464–497. [doi:10.1007/BF01940876](https://doi.org/10.1007/BF01940876)
3. T. H. Cormen, C. E. Leiserson, R. L. Rivest and C. Stein, *Introduction to Algorithms*, 4th ed., MIT Press, 2022.
4. J. Vuillemin, "A Unifying Look at Data Structures", *Communications of the ACM*, vol. 23, no. 4, 1980, pp. 229–239. [doi:10.1145/358841.358852](https://doi.org/10.1145/358841.358852). Cited through [1].
5. E. M. McCreight, "Priority Search Trees", *SIAM Journal on Computing*, vol. 14, no. 2, 1985, pp. 257–276. [doi:10.1137/0214021](https://doi.org/10.1137/0214021)
6. C. Martínez and S. Roura, "Randomized Binary Search Trees", *Journal of the ACM*, vol. 45, no. 2, 1998, pp. 288–323. [doi:10.1145/274787.274812](https://doi.org/10.1145/274787.274812)
7. G. E. Blelloch and M. Reid-Miller, "Fast Set Operations Using Treaps", *Proc. 10th ACM SPAA*, 1998, pp. 16–26. [doi:10.1145/277651.277660](https://doi.org/10.1145/277651.277660)
8. R. E. Tarjan, C. C. Levy and S. Timmel, "Zip Trees", 2019. [arXiv:1806.06726](https://arxiv.org/abs/1806.06726)
9. The Go Authors, [`runtime/sema.go`](https://go.dev/src/runtime/sema.go) and [issue 35112](https://go.dev/issue/35112), "Scaling the Go page allocator", 2019. 
10. The btcsuite developers, btcd, [`dbcache.go`](https://github.com/btcsuite/btcd/blob/master/database/ffldb/dbcache.go) and [`immutable.go`](https://github.com/btcsuite/btcd/blob/master/database/internal/treap/immutable.go). Accessed 22 December 2026.
11. [Boost.Intrusive documentation](https://www.boost.org/doc/libs/1_85_0/doc/html/intrusive/treap_set_multiset.html), version 1.85, "Intrusive treap based associative containers".
12. [The Linux Kernel documentation](https://docs.kernel.org/core-api/rbtree.html), "Red-black Trees (rbtree) in Linux".
13.  L. Devroye, "On Random Cartesian Trees", *Random Structures and Algorithms*, vol. 5, no. 2, 1994, pp. 305–327. [Author's copy](https://luc.devroye.org/Devroye-RandomCartesianTrees-1994.pdf)
