# How many ways can a sparse graph be completed?

[中文导读与手算示例](overview-zh.md)

Research note · 23 December 2026 · AI-assisted mathematical exploration · unrefereed

A graph on nine labelled vertices has twelve edges. No subgraph on at least two vertices contains two edge-disjoint spanning trees. How few choices can remain for adding three edges while keeping this property?

**Exactly 189.** A graph attaining the minimum has a tight seven-vertex subgraph, a vertex attached by one edge and an isolated vertex. Moving that one edge so it joins the two outside vertices leaves exactly the same 14 legal first moves, yet increases the completion count to 294.

## Results

* [The one-edge problem](one-edge.md) gives the minimum number of legal next edges at **every** feasible edge count, with equality cases, for simple uniform sparsity matroids. It also gives the maximum size of a set of given rank.
* [Two spanning trees](two-trees.md) gives short exact proofs for deficits 1 through 4. For three missing edges the answer is $n\binom{n-2}{2}$ for all $n\ge6$. For four it is $(n-2)^2(n-3)(n+1)/4$ for all $n\ge6$.
* [Many missing edges](completions.md) proves a uniform theorem for $t\le c_{d,k} n$ with an explicit, conservative constant. In graphs every minimizer consists of a tight core, isolated vertices and at most one partially attached vertex. A quantitative gap separates all other inputs. For general uniform hypergraphs the theorem reduces the minimum to a family of anchor choices, with some cases of independence of those choices.
* [Exact evaluation and asymptotics](evaluation.md) gives a finite coefficient formula for the graph minimum in the proven range, a cycle estimate and a higher-order approximation for fixed deficit.
* [Checks and data](checks/README.md) explain three computational checks. [Research notes and sources](sources.md) distinguish the starting problem from the contributions here.

Notation is shared across the files. The vertex set stays fixed and labelled. Each completion is a **set of new edges**. Permuting the order of insertion or reassigning edges to vertices does not create a new completion.

## Scope

The Wang–Tian maximal-size conjecture already has public proofs. This project studies quantitative questions before maximality. The proofs here are intended to be self-contained apart from the standard tree-packing equivalence and Hall's marriage theorem. A literature search did not establish priority. No claim of a first proof of the original conjecture is made.

The full-completion theorem outside its stated range remains open in this note. The finite census suggests the same minimizers whenever the predicted tight core has positive surplus. The size restriction is absent from the single-edge formula.

## Reproduce

From this directory with Python 3.10+ and a C++17 compiler supporting the GCC bit-count builtins, run

```sh
python3 checks/verify.py
bash checks/reproduce.sh
```

The first command checks the stored tables. The second rebuilds them in a temporary directory and compares the outputs byte for byte. No external Python packages are needed.

## Licensing / 许可

Code (C++, Python and shell) is licensed under [MIT + NO CLAUDE (MITNC-1.0)](LICENSE-MITNC-1.0.txt). Original manuscripts, notes, documentation, tables and verification output are licensed under [Creative Commons Attribution 4.0 International](LICENSE-CC-BY-4.0.txt). Third-party material retains its own terms; citation does not relicense it.

代码使用 MITNC-1.0；原创文稿、说明、表格和验证输出使用 CC BY 4.0。引用的第三方材料沿用各自许可。
