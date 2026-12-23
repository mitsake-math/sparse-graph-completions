# Sources and scope of the contribution

## Starting point

1. Qinglin Wang and Yingzhi Tian, [Extremal graphs with no subgraph admitting k+1 edge-disjoint spanning trees](https://arxiv.org/abs/2606.28198), 2026, [journal DOI](https://doi.org/10.1016/j.dam.2026.11.001). See their Corollary 2.2 and Conjecture 1. Their parameter $k$ corresponds to $k-1$ in the tree-packing specialization of this note.
2. [A short proof of Wang–Tian's tree-packing conjecture](https://himbodhisattva.com/blog/wang-tian-tree-packing-conjecture/), public web note. It uses the sparsity matroid to identify maximal graphs as bases. This is prior public work, irrespective of the publication status of the original conjecture.
3. Audrey Lee and Ileana Streinu, [Pebble game algorithms and sparse graphs](https://arxiv.org/abs/math/0702129), Discrete Mathematics 308 (2008), 1425–1437, [DOI](https://doi.org/10.1016/j.disc.2007.07.104). Sparsity, tight components and the graph matroid framework.
4. Ileana Streinu and Louis Theran, [Sparse Hypergraphs and Pebble Game Algorithms](https://arxiv.org/abs/math/0703921), especially their block intersection and union theorem. We use only simple uniform families and give the short block argument directly.
5. [Laman Graph, MathWorld](https://mathworld.wolfram.com/LamanGraph.html). For a separate check on the graph enumeration, the counts of unlabelled tight $(2,3)$ graphs at orders 2 through 9 in our table agree with its list, including 70, 608 and 7,222 at the last three orders.

Hall's theorem, the Nash-Williams–Tutte tree-packing theorem, and elementary properties of acyclic orientations are standard background. The proof of the main counting results can be read purely in terms of edge counts and Hall's theorem.

## What was investigated here

The initial question was how many legal moves remain before maximality. Maximal tight sets partition the forbidden missing edges. Moving the numerical edge budget toward one large set gives the one-edge formula. The example with 189 versus 294 completions shows why this alone cannot solve the counting problem.

The next step was to assign edges to outside vertices and study their remaining capacities. Concentrating a fixed total in a few capacities increases the product of factorials, reducing the number of choices. The key difficulty is that different assignments can describe the same completion. Two devices avoid this in the lower bounds. Fresh core vertices allow the capacity vector to be recovered. Then acyclic assignments fill the original isolates with no duplication. For inputs without a large tight set the first-move count and induction already give a strict gap.

The exact optimization of one-edge moves, the finite two-tree case analysis, and the completion estimates are results proposed in this note. A targeted search on 23 December 2026 covered the Wang–Tian conjecture and its follow-ups, count and sparsity matroids, maximum flat sizes and rank reduction, Laman graph completions and the number of bases containing prescribed edges. No matching statement of the full results was located in that search. Terminology varies between rigidity, extremal graph theory and matroid theory. Search coverage is incomplete and the note has not received independent peer review.

## A finite-order conjecture

For graphs with $0\le\ell<2k$ and $t>0$, let $s=n-\lceil t/k\rceil$. Whenever $s\ge2$ and $\binom{s}{2}>ks-\ell$, the conjecture is that the models of Theorem 3 are exactly the minimizers, without condition (2). The strict surplus requirement excludes ties of other types seen in small examples. For instance, when $n=4,k=2,\ell=3,t=1$, every four-edge input has two completions, including the four-cycle.

No general proof of this finite-order conjecture is supplied. For hypergraphs another question is whether different arrangements of the $u$ specified core subsets ever give different counts in the parameter range left by Theorem 3.
