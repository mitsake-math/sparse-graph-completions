# 3. A linear range for the minimum number of completions

Use the notation of [Theorem 1](one-edge.md). All counts refer to labelled, unordered sets of **new** edges. Write $C(G)$ for the number of ways to complete $G$ to a sparse family with $f(n)$ edges. Let

$$
t=f(n)-|G|>0,\quad q=\lceil t/k\rceil,\quad
s=n-q,\quad u=kq-t,\quad p=k-u.
$$

Thus $1\le p\le k$ and $t=k(q-1)+p$. A **model** has a tight core on $s$ vertices. One distinguished outside vertex $x$ has $u$ incident edges, each completed by a distinct $(d-1)$-subset of the core. All other outside vertices are isolated. When $u=0$ all $q$ outsiders are isolated.

Put $L=\binom{n-1}{d-1}$ and

$$
U_t=\binom{L-u}{p}\binom Lk^{q-1},\quad U_0=1,\qquad
\rho=\frac{kdq}{n-1},\quad B=d^2+2dt.
$$

**Theorem 3.** Suppose $d\ge2$, $k\ge1$, $0\le\ell<dk$, and

$$
n-1\ \ge\ 8 k^2 d(d-1)\big(1+(d-1)k\big) B.\tag{2}
$$

Then every model $M$ and every nonmodel $G$ of the same size satisfy

$$
\left(1-\frac{\rho^2}{1-\rho}\right)U_t
\le C(M)\le U_t,\qquad
C(G)\ge \exp(1/(4k))\,U_t.
$$

In particular the minimum is attained only within the model family. **For graphs all models attain the same minimum**, giving an exact characterization. For $d>2$ the same is true if $u\le1$ or $\ell\le (d-1)k$. In the remaining hypergraph cases this theorem leaves a minimization over the intersection patterns of the $u$ specified core subsets. The size requirement (2) is a sufficient bound, with no claim of sharpness.

For each fixed $d,k$ the deficit may grow linearly with $n$ in (2). For ordinary graphs the condition simplifies to $n-1\ge64 k^2(k+1)(t+1)$.

### 3.1 Assignments and cores

For a tight core $D$, call the vertices outside it outsiders. Every edge not internal to $D$ can be assigned to one of its outsiders, with at most $k$ edges assigned to any vertex. Indeed for any set $S$ of outsiders at most $k|S|$ edges outside the core have all their outsiders in $S$, by sparsity on $D\cup S$. Hall's theorem with $k$ copies of each outsider gives the assignment. When the overall family is tight all capacities are filled.

Conversely such an assignment verifies every sparsity test meeting $D$ in at least $d$ vertices. The core contributes at most $f(|X\cap D|)$ and other edges contribute at most $k|X\setminus D|$. Equivalently, for all these tests it suffices to check just $D\cup S$ for each $S$. Tests with fewer than $d$ core vertices see no internal core edges. It follows that replacing one tight core by any other tight core on the same vertices leaves the set of possible completions unchanged.

For graphs the permutations of the core are transitive on choices of $u$ distinct neighbors. For hypergraphs the same argument works for $u\le1$. If $\ell\le(d-1)k$, every test with exactly $d-1$ core vertices follows from the assignment too. Tests with fewer core vertices see none of the edges using $d-1$ core vertices. In this case we may biject the possible $(d-1)$-subsets for $x$ arbitrarily to transport one specified collection to another, keeping all other edges fixed.

### 3.2 Counting assignments with no directed cycles

In a completed model, the $u$ specified edges must be assigned to $x$. Each outsider chooses the remaining edges assigned to it from its incident edges. Dropping all compatibility requirements gives $U_t$ choices, an upper bound. In these choices draw an arc from each choosing vertex to every other outsider in each chosen edge. Specified edges make no arcs.

If the digraph is acyclic, two vertices cannot have chosen the same edge. Insert outsiders in an order in which all arc targets precede their sources. Each new vertex brings exactly $k$ edges to earlier vertices, preserving sparsity by the argument in Theorem 1. Moreover such an assignment is unique for its final edge set. If another assignment existed, draw one arc from the old owner to the new owner for each reassigned edge. These arcs balance at every outsider, so a nonempty collection contains a directed cycle in the original digraph.

In a uniform random choice from the product defining $U_t$, a particular arc has probability at most

$$
k\binom{n-2}{d-2}/(L-u) \le kd/(n-1).
$$

Here (2) implies $L\ge dk$, and the specified choices at $x$ touch no other outsider. Choices at distinct sources are independent. A union bound over ordered cycles of lengths $j\ge2$ gives failure probability at most $\sum_{j\ge2}\rho^j=\rho^2/(1-\rho)$. This proves the model bounds and also applies when adding any $z\le q$ isolated vertices to an arbitrary tight family on $n-z$ vertices, with $\binom Lk^z$ choices in place of $U_t$.

For use below, (2), $q\le t$ and $B\ge2dt$ give $\rho\le1/(8k)$. Consequently

$$
1-\rho^2/(1-\rho)\ge\exp(-1/(8k)).\tag{3}
$$

For instance $\rho^2/(1-\rho)\le1/(56k^2)$ and $\log(1-y)\ge-2y$ for $0\le y\le1/2$.

### 3.3 Forcing a large tight core

We prove the nonmodel bound by induction on $t$ for fixed $n,d,k,\ell$. Condition (2) is inherited by smaller deficits. At zero deficit $C(G)=U_0=1$. Since $U_t/U_{t-1}=(L-u)/p\le L$ (also when $p=1$), the identity $tC(G)=\sum_{e\text{ legal}} C(G+e)$ and (3) give

$$
C(G)\ge \frac{A(G)}{t}\exp(-1/(8k))U_{t-1}.
$$

If $A(G)\ge2tL$ this exceeds $\exp(1/(4k))U_t$.

Suppose now $A(G)<2tL$. Let $a$ be the larger of $2kd+d$ and the largest positive-surplus tight order, using $2kd+d$ if there is none. For $d+1\le y\le a$,

$$
\frac{\binom yd}{f(y)}
\le \frac{L}{kd(n-1)}\frac{y(y-1)}{y-d}
\le \frac{L}{kd(n-1)}(a+d^2-1).
$$

The first step uses $f(y)\ge k(y-d)$ and $\binom{y-1}{d-1}/L\le(y-1)/(n-1)$. The second follows by division, since $y(y-1)/(y-d)=y+d-1+d(d-1)/(y-d)$. The final bound is at least one, as is seen by taking $y=2kd+d$ on the left. Here $\binom{y-1}{d-1}\ge y-1\ge kd$.

Each maximal positive-surplus block accounts for $\binom yd$ unavailable edges at a cost of $f(y)$ existing edges. Each remaining existing edge accounts for itself. By their disjointness and $|G|\le kn$,

$$
A(G)\ge \frac{nL}{d}\frac{n-a-d^2}{n-1}.
$$

Thus $n-a\le B$. By (2), $n-B>2kd+d$. The artificial lower cutoff cannot realize $a$, so there is a largest tight core $D$ of size $n-b$ with $b\le B$. The same numerical inequalities ensure the model core of order $s$ exists by Theorem 1.

### 3.4 Filling capacities without counting the same completion twice

Fix a feasible assignment outside $D$. Its residual capacities are $r_i=k-\#\{\text{edges assigned to }i\}$, with $\sum r_i=t$. Let $z$ outsiders be isolated in the original input and put $v=t-kz$. For each nonisolated outsider $i$ add $r_i$ edges joining it to $(d-1)$-sets in $D$. Use core vertices absent from all old external edges, and never reuse any of these newly selected core vertices.

This gives a tight family on the $n-z$ nonisolated vertices. The assignment checks all sets containing at least $d$ vertices of $D$. A set with fewer than $d-1$ core vertices sees no addition. A set with exactly $d-1$ core vertices seeing a new edge sees just one, and no old edge touching those core vertices. If it has at least $d$ outsiders, apply the old bound on them and add one. Otherwise it contains just one edge, allowed since $f(d)\ge1$. The final edge count on $n-z$ is $f(n-z)$.

At each choice of a fresh $(d-1)$-set the number of excluded vertices among the $n-1$ candidates is at most $b+(d-1)kb$. Indeed the number of old external edges plus current additions is at most $kb-t+v\le kb$. The fraction of forbidden choices is at most

$$
\beta=\frac{(d-1)(1+(d-1)k)B}{n-1}\le\frac{1}{8k^2 d}.
$$

Count the choices in a fixed order and divide by $\prod_{i\text{ nonisolated}}r_i!$. Complete the $z$ original isolates by the acyclic construction. Different first-stage results remain distinguishable by restricting to the nonisolated vertices. Different residual vectors, even if certified by different assignments, lead to disjoint results because the number of first-stage edges at each outsider recovers its residual. We count each chosen vector only once.

Set $D_t=(k!)^{q-1}p!$. Since $z\le q-1$ unless $t=kz$, and $p=k$ in the latter case, we have $U_t\le\binom Lk^z L^v(k!)^z/D_t$. Thus each distinct feasible vector contributes to $C(G)/U_t$ at least

$$
\exp\left(-\frac{1}{8k}-\frac{v}{7k^2d}\right)
\frac{D_t}{\prod_{i=1}^b r_i!}.\tag{4}
$$

We used $\log(1-\beta)\ge-\beta/(1-\beta)\ge-1/(7k^2 d)$. The factorial ratio is at least one because concentrating a fixed sum in entries of size at most $k$ maximizes the product of factorials.

### 3.5 The strict gap

First let $k\ge2$. Choose an assignment minimizing $\sum_i r_i^2$. Call an outsider partial if $0<r_i<k$, full if $r_i=k$, and zero if $r_i=0$. These refer to residual capacity. Write $h$ for the number of partial vertices.

Every nonisolated full vertex belongs to an edge assigned to a different vertex $j$. Reassigning this edge to the full vertex would reduce the sum of squares if $r_j<k-1$. Hence $r_j=k-1$, and $j$ owns just this one edge. This bounds the nonisolated full vertices by $(d-1)h$ and gives $v\le kdh$.

* If $h\ge2$, pair the partial entries arbitrarily. For a pair $1\le i\le j<k$, transferring one unit from $i$ to $j$ multiplies the factorial product by $(j+1)/i\ge k/(k-1)$. Subsequent concentration cannot decrease it. The logarithm of the factorial ratio in (4) is at least $\lfloor h/2\rfloor/k\ge h/(3k)$. Consequently the log of (4) is at least $h/(3k)-h/(7k)-1/(8k)>1/(4k)$.
* If $h=1$ and an edge has two or more outsiders, a different feasible residual vector exists. Let $Z$ be the zero vertices. If $Z\ne\varnothing$, some edge assigned to $Z$ must meet an outsider outside $Z$, or $D\cup Z$ would be tight by counting its $k|Z|$ assigned edges, contradicting maximality of $D$. In this case reassign that edge to an incident outsider outside $Z$, which has positive residual capacity. If $Z$ is empty, every edge with two outsiders meets a full vertex. Move its assignment to that full vertex. The two residual vectors share $v\le kd$ and give at least $2\exp(-1/(8k)-1/(7k))>\exp(1/(4k))$ by (4). If no edge has two outsiders, no zero vertex can exist by the same tightness argument. The sole partial vertex then carries all the prescribed links, giving a model.
* If $h=0$, every full vertex is isolated. Again $D\cup Z$ would be tight if there were any zero vertices. Thus the input is a model.

Finally let $k=1$. Every nonisolated full vertex has residual one and belongs to an edge assigned to a zero vertex. Let $w=v$ be the number of such full vertices. If $w=0$ the same tightness argument gives a model. Otherwise select one incident edge per such vertex. There are at least $\lceil w/(d-1)\rceil$ distinct selected edges, with distinct owners of capacity one. Choose a distinct proposing full vertex for each such edge. Any subset of these edges may independently change owner to its proposer, yielding that many binary choices of residual vector. All factorials equal one. The log lower bound becomes

$$
\lceil w/(d-1)\rceil\log 2-w/(7d)-1/8>1/4.
$$

This proves the induction and Theorem 3.
