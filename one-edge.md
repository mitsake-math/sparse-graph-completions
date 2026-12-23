# 1. The exact number of legal next edges

Let $d\ge2$, $k\ge1$ and $0\le\ell<dk$ be integers. The ground set consists of the $d$-subsets of a fixed set of $n\ge d$ vertices. All hypergraphs are simple. Write

$$
f(x)=kx-\ell,\qquad H(x)=\binom{x}{d}-f(x)\quad(x\ge d).
$$

A family $G$ is sparse if $e_G(X)\le f(|X|)$ for every $|X|\ge d$, where $e_G(X)$ counts edges wholly inside $X$. Equality defines a tight set. The family itself is tight if it is sparse with $f(n)$ edges. A legal move inserts one absent edge and preserves sparsity. Let $A(G)$ count legal moves.

For a feasible edge count $m$ put

$$
s=\left\lfloor\frac{m+\ell}{k}\right\rfloor,\qquad
B(s)=\begin{cases}\max(0,H(s))&s\ge d,\\0&s<d.\end{cases}
$$

**Theorem 1.** For every $0\le m\le\min\{\binom nd,f(n)\}$,

$$
\min_{|G|=m} A(G)=\binom nd-m-B(s).
$$

If $B(s)=0$ every sparse input attains equality. If $B(s)>0$ equality holds precisely for inputs containing a tight set of size $s$.

### Tight sets and blocked moves

A missing edge is forbidden precisely when it lies in a tight set. Two tight sets $X,Y$ with at least $d$ common vertices have tight union and intersection, since

$$
f(|X|)+f(|Y|)=e_G(X)+e_G(Y)
\le e_G(X\cup Y)+e_G(X\cap Y)
\le f(|X\cup Y|)+f(|X\cap Y|).
$$

Both ends of this chain are equal. Distinct inclusion-maximal tight sets share no potential edge. In particular, if $a_i$ are the orders of the maximal tight sets with positive surplus, then

$$
\binom nd-m-A(G)=\sum_i H(a_i),\qquad \sum_i f(a_i)\le m.
$$

These standard block facts are also found in the sparsity literature. They describe which moves are blocked. We next optimize how many can be blocked.

### Concentrating the surplus

We have $H(d)\le0$ and $H(x+1)-H(x)=\binom{x}{d-1}-k$ is strictly increasing for $x\ge d$. Thus positive surplus begins at an order $s_0\ge d+1$ and strictly increases from there. Every positive term costs at least $f(d+1)\ge k+1$.

For two positive orders $a\ge b$, increase $a$ by one and decrease $b$ by one. Drop the second term if its new surplus is nonpositive. The cost cannot increase, since the transfer costs exactly $k$ and discarding the smaller order frees at least $k$. The total surplus strictly increases by strict convexity, even before dropping a nonpositive term. This is a numerical operation on the list of sizes. It need not be realizable by modifying the graph.

Continue until at most one term remains. Its size is at most $s$, proving the bound. Strict improvement at every transfer and strict growth in the positive range give the equality conditions. Conversely an $s$-vertex tight set with $B(s)>0$ already accounts for the full allowance.

### Existence

If $n<s_0$, every family is sparse. At $s_0$ take any $f(s_0)$ edges. Every proper subset is automatically safe. Since $H(s_0)>H(s_0-1)$, more than $k$ distinct $(d-1)$-sets are available on $s_0-1$ vertices. Each new vertex can now be joined to $k$ distinct $(d-1)$-sets of old vertices. A tested set containing the new vertex and at least $d$ old vertices gains at most $k$ edges. A tested set containing just $d-1$ old vertices has at most one edge, and $f(d)\ge1$. This constructs tight families at all larger orders and taking subsets covers all feasible sizes.

For $B(s)>0$ start with a tight core on $s$ vertices. The remaining $u=m-f(s)$ edges satisfy $0\le u<k$. If $u>0$, necessarily $s<n$. Attach one extra vertex by $u$ edges to the core. This is sparse by the same argument and realizes equality.

### Two consequences

**Rank.** In the simple $(k,\ell)$ sparsity matroid the largest cardinality of a set of rank $m$ is $m+B(s)$. Indeed, take a maximal independent subset of that set. Every other member must lie in its closure. Conversely the closure of an extremal independent family realizes the bound. The matroid exchange axiom here follows directly by covering the edges of a larger sparse family that cannot be inserted into a smaller one by the smaller family's maximal tight sets. Inside each such set the larger family has no more edges, and outside them it can have no new edges if no insertion is possible.

**A gap in the graph case.** For $d=2$, $k\ge2$, $H(3)\le0$, so every positive order costs at least $4k-\ell\ge2k+1$. If $B(s)>0$ and no $s$-vertex tight set occurs, then the number of blocked missing edges is at most $B(s-1)$. Indeed, the preceding transfer process cannot increase an order from $s-1$ to $s$ in the presence of a second positive term. The available cost after $f(s-1)$ is at most $2k-1$. The same argument works if the initial cost ceiling is any $m$ for which $m-f(s-1)<2k+1$ and all positive orders initially have size at most $s-1$.

### A full-completion consequence for small deficits

For $n-1\ge s_0$ and $1\le t=f(n)-m\le k$ the minimum number of completions is

$$
\binom{\binom{n-1}{d-1}-k+t}{t}.
$$

Precisely the inputs with a tight $(n-1)$-set attain it. At every remaining deficit $j$ from $t$ down to one the minimum number of first moves is $\binom{n-1}{d-1}-k+j$. Multiply these bounds and divide by $t!$, since every order of any final set is legal by heredity. Strict first-move inequality gives strict inequality for the product. For equality, take a tight $(n-1)$-set and $k-t$ incident edges at the last vertex. Any $t$ remaining incident edges work by the vertex insertion argument.
