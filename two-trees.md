# 2. Exact small deficits for two edge-disjoint spanning trees

A simple graph is admissible if no subgraph on at least two vertices contains two edge-disjoint spanning trees. A completion is a set of edges on the same labelled vertices bringing an admissible graph to $2n-3$ edges while preserving admissibility. We count final sets, ignoring insertion order.

By the spanning-tree packing criterion, admissibility is exactly $(2,3)$-sparsity. More generally, excluding $r\ge2$ edge-disjoint spanning trees in every nontrivial subgraph is equivalent to $(r,r+1)$-sparsity. One direction counts the edges of the trees. Conversely, if some $X$ spans at least $r(|X|-1)$ edges, choose such an $X$ of least size at least two. In any partition into $j$ nonempty parts, the internal edges of all parts together number at most $r(|X|-j)$ by minimality, including zero for singleton parts. At least $r(j-1)$ edges cross. The Nash-Williams–Tutte theorem gives the trees on $X$.

Write $C(G)$ for the number of completions and $t=2n-3-|G|$ for the deficit. If $t>0$, then

$$
tC(G)=\sum_{e\text{ legal}}C(G+e).\tag{1}
$$

Each final set contributes once per possible first edge.

**Theorem 2.** For $n\ge6$ the following minima and all equality cases hold. A core in the table can be any tight subgraph on the indicated number of vertices.

| $t$ | Minimum legal first moves | Minimum completions | Structure minimizing completions |
|---|---:|---:|---|
| 1 | $n-2$ | $n-2$ | Core of order $n-1$, plus one pendant vertex |
| 2 | $n-1$ | $\binom{n-1}{2}$ | Core of order $n-1$, plus one isolate |
| 3 | $2n-4$ | $n\binom{n-2}{2}$ | Core of order $n-2$, plus a pendant vertex and an isolate |
| 4 | $2n-3$ | $(n-2)^2(n-3)(n+1)/4$ | Core of order $n-2$, plus two isolates |

**Deficits 1 and 2.** Theorem 1 gives all entries for first moves. At deficit 1 every legal move completes. At deficit 2 use (1) and the two first-move minima. The lower bound is attained by joining the isolate to any two core vertices. Equality requires first-move equality, hence the stated structure.

**Deficit 3 with a tight core.** Put $s=n-2\ge4$. A tight core of order $s$ leaves exactly one other edge, either a link to the core or the edge between the two outside vertices $x,y$. The core cannot take any new internal edge. At most two links can run from either outside vertex to the core. Within these limits any simple choice reaching four edges outside the core is valid. For a subset meeting the core in at least two vertices, use the core bound and the allowance of two per added vertex. For smaller intersections there are at most three vertices, where simplicity suffices.

With an existing link at $x$, the three possibilities for final link counts at $(x,y)$ are $(2,2)$, $(1,2)$ and $(2,1)$. Only the first omits $xy$. This gives

$$
(s-1)\binom{s}{2}+\binom{s}{2}+(s-1)s
=(s+2)\binom{s}{2}.
$$

If the existing edge is $xy$, the count is $2s\binom{s}{2}$, strictly larger. Both inputs minimize first moves. At $n=9$ these counts are 189 and 294, with 14 legal first edges each.

**Deficit 3 without such a core.** Here $H(a)=\binom{a-2}{2}$ for $a\ge3$. The gap bound at the end of Theorem 1 gives at least $3s-3$ legal moves, by subtracting $H(s-1)$ and the $2s-2$ existing edges from $\binom{s+2}{2}$.

If there is no isolate, none can appear after an insertion. Hence at deficit 2 there can be no tight set of size $s+1$, which would leave an isolate. The gap bound gives at least $2s-1$ second moves. At deficit 1 there are at least $s$ choices. Therefore

$$
C(G)\ge (3s-3)(2s-1)s/6>(s+2)\binom{s}{2}
$$

since $s>3$.

If an isolate exists, delete one. The remaining graph on $s+1$ vertices has deficit 1 and no tight $s$-set, so it has at least $2s-4$ completions by the gap bound. For each, attach the removed isolate to any two of the $s+1$ vertices. These are distinct completions, and

$$
(2s-4)\binom{s+1}{2}>(s+2)\binom{s}{2}
$$

because $s^2-3s-2>0$ for $s\ge4$.

**Deficit 4.** A tight $s$-set leaves two isolates. The same link count gives

$$
\binom{s}{2}^2+2s\binom{s}{2}=s^2(s-1)(s+3)/4.
$$

Without that set, the gap bound gives at least $3s-2$ first moves. By (1) and the just-proved deficit 3 result, the number of completions is at least

$$
(3s-2)(s+2)\binom{s}{2}/4 >s^2(s-1)(s+3)/4,
$$

where the last inequality is $s^2-2s-4>0$. This proves the theorem.
