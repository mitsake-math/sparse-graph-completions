# How many ways can a sparse graph be completed? / 稀疏图有多少种补全方式？

[Chinese guide and worked example](overview-zh.md)

[中文导读与手算示例](overview-zh.md)

Research note · 23 December 2026 · AI-assisted mathematical exploration · unrefereed

研究札记 · 2026 年 12 月 23 日 · AI 辅助数学探索 · 未经同行评审

A graph on nine labelled vertices has twelve edges. No subgraph on at least two vertices contains two edge-disjoint spanning trees. How few choices can remain for adding three edges while keeping this property?

一个图有 9 个带标号的顶点和 12 条边。任取一个至少含两个顶点的子图，它都没有两棵边不相交的生成树。若再添加 3 条边，同时保持这个性质，最少有多少种选法？

**Exactly 189.** A graph attaining the minimum has a tight seven-vertex subgraph, a vertex attached by one edge and an isolated vertex. Moving that one edge so it joins the two outside vertices leaves exactly the same 14 legal first moves, yet increases the completion count to 294.

**恰好 189 种。** 一个达到最小值的图由三部分组成：一个含 7 个顶点的紧子图、一个仅以一条边与之相连的顶点，以及一个孤立点。若把那条边移到两个外部顶点之间，合法的第一步仍有 14 种，补全方式却增至 294 种。

## Results / 结果

* [The one-edge problem](one-edge.md) gives the minimum number of legal next edges at **every** feasible edge count, with equality cases, for simple uniform sparsity matroids. It also gives the maximum size of a set of given rank.  
  [单边问题](one-edge.md)：对简单均匀稀疏拟阵，在**每个**可行的边数下，给出下一步合法边数的最小值及取等条件；也给出指定秩的边集所能达到的最大大小。
* [Two spanning trees](two-trees.md) gives short exact proofs for deficits 1 through 4. For three missing edges the answer is $n\binom{n-2}{2}$ for all $n\ge6$. For four it is $(n-2)^2(n-3)(n+1)/4$ for all $n\ge6$.  
  [两棵生成树](two-trees.md)：当距补全还差 1 至 4 条边时，分别给出简短的精确证明。对所有 $n\ge6$，差 3 条边时答案是 $n\binom{n-2}{2}$，差 4 条边时是 $(n-2)^2(n-3)(n+1)/4$。
* [Many missing edges](completions.md) proves a uniform theorem for $t\le c_{d,k} n$ with an explicit, conservative constant. In graphs every minimizer consists of a tight core, isolated vertices and at most one partially attached vertex. A quantitative gap separates all other inputs. For general uniform hypergraphs the theorem reduces the minimum to a family of anchor choices, with some cases of independence of those choices.  
  [多条缺边](completions.md)：对 $t\le c_{d,k} n$ 证明了一个一致成立的定理，其中常数显式给出，取值保守。在普通图中，所有极小构形都由一个紧核、若干孤立点以及至多一个部分连接到紧核的顶点组成；其他输入的补全数都与最小值有可量化的差距。对一般的均匀超图，定理将求最小值化为比较一族锚点选法；某些情形下，不同选法给出相同结果。
* [Exact evaluation and asymptotics](evaluation.md) gives a finite coefficient formula for the graph minimum in the proven range, a cycle estimate and a higher-order approximation for fixed deficit.  
  [精确计算与渐近分析](evaluation.md)：在已证明的范围内，给出计算普通图最小值的有限系数公式、关于环的估计，以及缺边数固定时的高阶近似。
* [Checks and data](checks/README.md) explain three computational checks. [Research notes and sources](sources.md) distinguish the starting problem from the contributions here.  
  [核验与数据](checks/README.md)说明三种计算核验；[研究笔记与来源](sources.md)区分作为出发点的已知问题与本项目提出的结果。

Notation is shared across the files. The vertex set stays fixed and labelled. Each completion is a **set of new edges**. Permuting the order of insertion or reassigning edges to vertices does not create a new completion.

各文档沿用相同记号。顶点集固定，顶点有标号。一次补全指**一组新增边**；改变加边顺序，或改变边与顶点的分配方式，都不算新的补全。

## Scope / 适用范围

The Wang–Tian maximal-size conjecture already has public proofs. This project studies quantitative questions before maximality. The proofs here are intended to be self-contained apart from the standard tree-packing equivalence and Hall's marriage theorem. A literature search did not establish priority. No claim of a first proof of the original conjecture is made.

Wang–Tian 关于极大图边数的猜想已有公开证明。本项目考察图尚未达到极大状态时的计数问题。除经典的生成树打包等价条件和 Hall 婚配定理外，文中的证明力求自足。文献检索不足以确认优先权；本文不主张首次证明原猜想。

The full-completion theorem outside its stated range remains open in this note. The finite census suggests the same minimizers whenever the predicted tight core has positive surplus. The size restriction is absent from the single-edge formula.

超出本文定理所述范围时，完整补全问题仍未解决。有限枚举提示，只要预期中的紧核具有正盈余，极小构形就可能保持不变。单边公式不受这一规模条件限制。

## Reproduce / 复现

From this directory with Python 3.10+ and a C++17 compiler supporting the GCC bit-count builtins, run

在仓库根目录运行以下命令。需要 Python 3.10 或更高版本，以及支持 GCC 内建位计数函数的 C++17 编译器。

```sh
python3 checks/verify.py
bash checks/reproduce.sh
```

The first command checks the stored tables. The second rebuilds them in a temporary directory and compares the outputs byte for byte. No external Python packages are needed.

第一条命令核验已保存的数据表。第二条命令在临时目录重新生成结果，再与存档逐字节比较。无需安装第三方 Python 包。

## Licensing / 许可

Code (C++, Python and shell) is licensed under [MIT + NO CLAUDE (MITNC-1.0)](LICENSE-MITNC-1.0.txt). Original manuscripts, notes, documentation, tables and verification output are licensed under [Creative Commons Attribution 4.0 International](LICENSE-CC-BY-4.0.txt). Third-party material retains its own terms; citation does not relicense it.

C++、Python 和 shell 代码采用 [MIT + NO CLAUDE（MITNC-1.0）](LICENSE-MITNC-1.0.txt)。原创文稿、笔记、说明文档、表格及验证输出采用[知识共享署名 4.0 国际许可（CC BY 4.0）](LICENSE-CC-BY-4.0.txt)。第三方材料仍适用原许可，不因被引用而改变。
