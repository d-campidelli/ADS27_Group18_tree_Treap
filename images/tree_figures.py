"""Draws the two tree diagrams of REPORT.md (Sections 2.2 and 3.2).

Usage: python3 tree_figures.py
Requires matplotlib. Writes tree_rotation.png and insertion_example.png
to the current directory.
"""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Circle, Polygon

INK, EDGE = "#1f2937", "#6b7280"
PLAIN, ACCENT = "#e5edf7", "#fbd38d"
SUBTREE = "#eef0f3"
R = 0.42                                     # node radius


def edge(ax, a, b):
    ax.plot([a[0], b[0]], [a[1], b[1]], color=EDGE, lw=1.6, zorder=1)


def node(ax, pos, text, sub=None, color=PLAIN):
    radius = 0.52 if sub else R
    ax.add_patch(Circle(pos, radius, facecolor=color, edgecolor=INK, lw=1.5, zorder=2))
    dy = 0.12 if sub else 0
    ax.text(pos[0], pos[1] + dy, text, ha="center", va="center",
            fontsize=14, color=INK, zorder=3,
            style="normal" if sub else "italic")
    if sub:
        ax.text(pos[0], pos[1] - 0.2, sub, ha="center", va="center",
                fontsize=9, color=INK, zorder=3)


def subtree(ax, top, text):
    x, y = top
    ax.add_patch(Polygon([(x, y), (x - 0.5, y - 1.05), (x + 0.5, y - 1.05)],
                         facecolor=SUBTREE, edgecolor=INK, lw=1.4, zorder=2))
    ax.text(x, y - 0.7, text, ha="center", va="center", fontsize=13,
            style="italic", color=INK, zorder=3)


def finish(fig, ax, name):
    ax.set_aspect("equal")
    ax.axis("off")
    fig.savefig(name, dpi=200, bbox_inches="tight", facecolor="white")
    plt.close(fig)


def rotation():
    fig, ax = plt.subplots(figsize=(9, 4))
    # left tree: y is the root
    y, x, a, b, c = (2.4, 0), (1.2, -1.3), (0.4, -2.5), (2.0, -2.5), (3.6, -1.2)
    for p, q in ((y, x), (y, c), (x, a), (x, b)):
        edge(ax, p, q)
    node(ax, y, "y")
    node(ax, x, "x")
    for p, t in ((a, "A"), (b, "B"), (c, "C")):
        subtree(ax, p, t)
    # right tree: x is the root
    x, y, a, b, c = (9.2, 0), (10.4, -1.3), (8.0, -1.2), (9.6, -2.5), (11.2, -2.5)
    for p, q in ((x, a), (x, y), (y, b), (y, c)):
        edge(ax, p, q)
    node(ax, x, "x")
    node(ax, y, "y")
    for p, t in ((a, "A"), (b, "B"), (c, "C")):
        subtree(ax, p, t)
    for x0, x1, yy, text, ty in ((4.7, 6.9, -1.35, "right rotation at y", -1.08),
                                 (6.9, 4.7, -2.0, "left rotation at x", -2.3)):
        ax.annotate("", xy=(x1, yy), xytext=(x0, yy),
                    arrowprops=dict(arrowstyle="-|>", color=INK, lw=1.7,
                                    mutation_scale=16))
        ax.text(5.8, ty, text, ha="center", va="center", fontsize=11.5, color=INK)
    ax.set_xlim(-0.3, 11.9)
    ax.set_ylim(-3.7, 0.6)
    finish(fig, ax, "tree_rotation.png")


def insertion():
    priority = {50: 90, 20: 70, 70: 80, 30: 60, 40: 85}
    steps = [
        ("(a) attached as a leaf",
         {50: (2.4, 0), 20: (1.0, -1.2), 70: (3.8, -1.2), 30: (1.7, -2.4), 40: (2.4, -3.6)},
         [(50, 20), (50, 70), (20, 30), (30, 40)]),
        ("(b) after left rotation at 30",
         {50: (2.4, 0), 20: (1.0, -1.2), 70: (3.8, -1.2), 40: (1.7, -2.4), 30: (1.0, -3.6)},
         [(50, 20), (50, 70), (20, 40), (40, 30)]),
        ("(c) after left rotation at 20",
         {50: (2.4, 0), 40: (1.0, -1.2), 70: (3.8, -1.2), 20: (0.3, -2.4), 30: (1.0, -3.6)},
         [(50, 40), (50, 70), (40, 20), (20, 30)]),
    ]
    fig, ax = plt.subplots(figsize=(12, 4.6))
    for i, (title, pos, edges) in enumerate(steps):
        dx = i * 5.2
        pos = {k: (px + dx, py) for k, (px, py) in pos.items()}
        for p, q in edges:
            edge(ax, pos[p], pos[q])
        for k, p in pos.items():
            node(ax, p, str(k), f"p = {priority[k]}", ACCENT if k == 40 else PLAIN)
        ax.text(2.3 + dx, 1.05, title, ha="center", va="center",
                fontsize=12.5, color=INK)
    ax.set_xlim(-0.3, 14.9)
    ax.set_ylim(-4.3, 1.4)
    finish(fig, ax, "insertion_example.png")


if __name__ == "__main__":
    rotation()
    insertion()
