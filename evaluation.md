# 4. Counting the graph models

Let $d=2$, $k\ge1$, $0\le\ell<2k$, and take a model from [Theorem 3](completions.md) whenever it exists. The next formula counts its completions for **any** such order. It is the minimum wherever the model has been proved optimal.

## A finite coefficient formula

Label the outsiders $1,\ldots,q$ with $x=1$, and label the $s=n-q$ core vertices so the first $u$ are the prescribed neighbors of $x$. For each simple graph $H$ on the outsiders satisfying $e_H(T)\le k|T|-\ell$ for $|T|\ge2$, form the family

$$
\mathcal A_H=\{J\subseteq[q]: e_H(T)+|J\cap T|\le k(|T|+1)-\ell
\text{ for all nonempty }T\subseteq[q]\}.
$$

For $z^J=\prod_{i\in J}z_i$, define polynomials

$$
P_H=\sum_{J\in\mathcal A_H}z^J,\qquad
Q_H=\sum_{J\in\mathcal A_H,\ 1\in J}z^J.
$$

The exact answer is

$$
\sum_H\ \sum_{r}\ [z_1^{r_1}\cdots z_q^{r_q}]\ Q_H^u P_H^{s-u},
$$

where the inner sum uses nonnegative integer vectors satisfying

$$
\sum_i r_i+|H|=kq,\qquad e_H(T)+\sum_{i\in T}r_i\le k|T|
\quad(T\subseteq[q]).
$$

Here $r_i$ is the **final number of core neighbors** of outsider $i$. Each factor specifies the outsider neighborhood of one labelled core vertex. The graph $H$ checks subsets containing zero core vertices. The polynomial restrictions check those with one. Sets with two or more are handled by the vector inequalities. Necessity follows by taking all core vertices together with $T$, and sufficiency by replacing all core vertices with any tested subset of them. Each completed graph has a unique $H$ and a unique ordered list of neighborhoods. This proves the formula, implemented for small $q$ in [verify.py](checks/verify.py).

For fixed $k,\ell,t$ the expression is eventually polynomial in $n$. The total degree needed from $P_H^{s-u}$ is at most $t$. Its constant term is one per factor, so one may expand in $P_H-1$ and retain only powers through $t$. The leading term also follows from the estimates below.

## A precise estimate

For fixed $k,\ell,t$ and $n\to\infty$, write $D_t=p!(k!)^{q-1}$. Then

$$
U_t=\binom{n-1-u}{p}\binom{n-1}{k}^{q-1},
\quad V=\binom{q-1}{2}k^2+(q-1)pk,
$$

$$
\min C(G)=U_t-\frac{V}{D_t}n^{t-2}+O_{k,\ell,t}(n^{t-3}).\tag{5}
$$

To see the correction, use the independent choices of Section 3.2. In a graph a two-cycle means the same edge was chosen twice, which is invalid. The expected number of such pairs is

$$
\binom{q-1}{2}\frac{k^2}{(n-1)^2}
+(q-1)\frac{pk}{(n-1-u)(n-1)}=V/n^2+O(n^{-3}).
$$

Two distinct two-cycles require four specified directed choices, an event of probability $O(n^{-4})$ for fixed parameters, even if they share a source. The probability of any longer cycle is $O(n^{-3})$. All acyclic tuples yield distinct valid completions and every completion has at least one tuple without two-cycles. These bounds sandwich the completion count to the indicated accuracy. Use $U_t=n^t/D_t+O(n^{t-1})$ and Theorem 3 to finish. With $q=1$ there are no cycles and the upper bound is exact.

Expanding the first two powers in (5) gives the shorter expression

$$
\min C(G)=\frac{n^t-\tfrac12((k+1)t+p(k-p))n^{t-1}+O_{k,\ell,t}(n^{t-2})}{p!(k!)^{q-1}}.
$$

For varying $t=o(n)$ and fixed $k,d$, Theorem 3 instead gives $\min C(G)=U_t(1+O_{k,d}((t/n)^2))$ for uniform hypergraphs. This uses the product $U_t$ itself, avoiding a fixed-deficit expansion when the deficit grows.
