# Finite checks

Run `bash checks/reproduce.sh` at the root. Use GCC or Clang with C++17, standard Unix utilities and Python 3.10 or later. The script compiles into a temporary directory, runs both enumerations and compares their CSVs with the stored tables. The last check independently computes model counts for small numbers of outside vertices. The compiled programs use assertions, so keep assertions enabled.

| Program | Scope | Checks |
|---|---|---|
| `graphs.cpp` | All 288,265 unlabelled simple graphs on 2 through 9 vertices | 1,280 rows of graph parameters |
| `labelled.cpp` | All 5,310,648 labelled edge families over the ground sets below | 405 graph rows and 2,441 higher-uniformity rows |
| `verify.py` | Both tables, plus a polynomial count for up to 3 outsiders in the positive-surplus graph range | 405 shared rows agree, 177 coefficient checks |

The labelled ground sets $(d,n)$ are $(2,3)$ through $(2,7)$, $(3,4)$ through $(3,6)$, $(4,5)$, $(4,6)$, $(5,6)$, $(5,7)$. The limit is 21 possible edges. The same input may be examined for multiple $k,\ell$. A parameter row fixes $d,n,k,\ell,t$. For $n>d$ the enumerators include exactly the parameter pairs with $k\ge1$, $0\le\ell<dk$ and $kn-\ell\le\binom nd$ for their listed orders. The graph-only bound $k\le n$ is sufficient, since $k(n-2)+1\le\binom n2$ for $n\ge3$, and the $n=2$ case has redundant larger $k$ giving the identical one-edge system. The labelled program caps $k$ at the number of available edges, sufficient for $n>d$.

## Methods

The graph census starts at one vertex. To generate every isomorphism type one may delete a vertex of minimum degree and reverse that operation. We try all neighborhoods of the added vertex for which its degree is minimum. Canonical labelling uses equitable refinement starting with one class, individualization, and a minimum over residual branches. Vertices interchangeable by a transposition give identical branches. The order-by-order counts are 2, 4, 11, 34, 156, 1,044, 12,346 and 274,668. When adding one edge the program retains one transition per actual missing edge, even when multiple transitions reach the same isomorphism type.

The labelled program iterates all masks directly. Both programs check induced-edge inequalities before counting. Both use the exact identity $t C(G)=\sum_{e\text{ legal}}C(G+e)$ with tight states initialized to one. All completions are subsets of at most 36 candidate edges in the graph census, and at most 21 in the labelled census. The sums fit in the chosen integer types. Independent coefficient extraction in Python checks model counts without this recurrence. The Python script also enumerates all 2,024 triples of missing edges for each of the two nine-vertex examples, checking every tested vertex subset directly.

## Tables

* `graphs.csv` groups by isomorphism class. The first row names the columns. The example mask encodes one minimizer with edge $(i,j)$, $0\le i<j<n$, in bit $j(j-1)/2+i$.
* `labelled.csv` groups labelled inputs directly. Counts of inputs and minimizers accordingly need not match the graph table. The minima must agree on common rows.
* `min_single` counts distinct legal first edges. `min_full` counts distinct sets of added edges. `model_min` and `model_max` use the family in Theorem 3. A zero in those last two columns means no such input exists. `nonmodel_ties` counts all minimizing inputs outside the model family.
* `checks.txt` is the output of the Python checks.

Among graph rows with $t>0$ and $H(s)>0$ there are 196 cases. Each has exactly the predicted model minimizers. In 64 analogous higher-uniformity rows the same agreement holds. These small examples lie far below the conservative order threshold of Theorem 3. They test a proposed extension of its conclusion, not the large-order proof itself.
