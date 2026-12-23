import csv
import math
from statistics import median

import matplotlib
matplotlib.use("Agg")  # save to files, no window
import matplotlib.pyplot as plt

# 1 Read the CSV: list of 5 repetitions
values = {}
for row in csv.DictReader(open("results/results.csv")):
    for metric in ["insert_ns", "find_ns", "height", "cmp_find", "rot_ins", "rot_del"]:
        key = (row["structure"], row["workload"], metric)
        values.setdefault(key, {}).setdefault(int(row["n"]), []).append(float(row[metric]))


def line(structure, workload, metric):
    """Sizes n and the median over the repetitions, for one curve."""
    data = values.get((structure, workload, metric), {})
    ns = sorted(data)
    return ns, [median(data[n]) for n in ns]


def harmonic(n):
    return sum(1 / i for i in range(1, n + 1))


NS = sorted(values[("treap", "random", "height")])


def draw(filename, title, ylabel, curves, theory, log_y=False):
    """curves: list of (structure, workload, metric, label); theory: list of (function, label)."""
    plt.figure(figsize=(7, 4.5))
    for structure, workload, metric, label in curves:
        ns, ys = line(structure, workload, metric)
        plt.plot(ns, ys, marker="o", label=label)
    for (f, label), style in zip(theory, ["k:", "k--"]):
        plt.plot(NS, [f(n) for n in NS], style, label=label)
    plt.xscale("log", base=2)
    if log_y:
        plt.yscale("log")
    plt.xlabel("n (number of keys)")
    plt.ylabel(ylabel)
    plt.title(title)
    plt.grid(alpha=0.3)
    plt.legend(fontsize=8)
    plt.tight_layout()
    plt.savefig("results/" + filename, dpi=150)
    plt.close()


# 2 The five plots
draw("height.png", "Tree height", "height",
     [("treap", "random", "height", "treap, random keys"),
      ("treap", "sorted", "height", "treap, sorted keys"),
      ("bst", "random", "height", "plain BST, random keys")],
     [(lambda n: math.log2(n + 1), "log2(n+1): perfectly balanced"),
      (lambda n: 4.311 * math.log(n), "4.311 ln n: expected height (asymptotic)")])

draw("compares.png", "Key comparisons per successful find", "comparisons",
     [("treap", "random", "cmp_find", "treap, random keys"),
      ("treap", "sorted", "cmp_find", "treap, sorted keys"),
      ("bst", "random", "cmp_find", "plain BST, random keys")],
     [(lambda n: 2 * (1 + 1 / n) * harmonic(n) - 3, "theory: 2(1+1/n)H_n - 3")])

draw("rotations.png", "Treap: rotations per operation", "rotations",
     [("treap", "random", "rot_ins", "insert, random keys"),
      ("treap", "sorted", "rot_ins", "insert, sorted keys"),
      ("treap", "random", "rot_del", "erase")],
     [(lambda n: 2 - 2 * harmonic(n) / n, "theory, random keys: 2 - 2H_n/n"),
      (lambda n: 1 - 1 / n, "theory, sorted keys: 1 - 1/n")])

draw("time.png", "Time per operation, random keys", "ns per operation",
     [("treap", "random", "insert_ns", "treap insert"),
      ("bst", "random", "insert_ns", "plain BST insert"),
      ("stdmap", "random", "insert_ns", "std::map insert"),
      ("treap", "random", "find_ns", "treap find"),
      ("stdmap", "random", "find_ns", "std::map find")],
     [])

draw("sorted_worstcase.png", "Sorted keys: time per insert (log scale)", "ns per insert",
     [("bst", "sorted", "insert_ns", "plain BST"),
      ("treap", "sorted", "insert_ns", "treap"),
      ("stdmap", "sorted", "insert_ns", "std::map")],
     [], log_y=True)

# 3 Summary table (median values) for a few sizes
with open("results/summary.md", "w") as out:
    out.write("| structure | keys | n | insert ns | find ns | height | cmp/find | rot/insert |\n")
    out.write("|---|---|---|---|---|---|---|---|\n")
    for structure in ["treap", "bst", "stdmap"]:
        for workload in ["random", "sorted"]:
            for n in [2**10, 2**14, 2**17, 2**20]:
                row = [median(values.get((structure, workload, m), {}).get(n, [-1]))
                       for m in ["insert_ns", "find_ns", "height", "cmp_find", "rot_ins"]]
                if row[0] < 0:
                    continue  # this combination was not run
                cells = ["–" if v < 0 else f"{v:.0f}" if v == int(v) or v > 100 else f"{v:.2f}" for v in row]
                out.write(f"| {structure} | {workload} | {n} | " + " | ".join(cells) + " |\n")
    out.write("\n| n | cmp/find (theory) | log2(n+1) | 4.311 ln n |\n|---|---|---|---|\n")
    for n in [2**10, 2**14, 2**17, 2**20]:
        out.write(f"| {n} | {2 * (1 + 1 / n) * harmonic(n) - 3:.2f} | "
                  f"{math.log2(n + 1):.1f} | {4.311 * math.log(n):.1f} |\n")

print("plots and summary.md written to results/")