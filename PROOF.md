# Neumaier graphs with parameters (s², (s−1)², (s−2)²; s−2, s) are strongly regular for s ≥ 5

Cyrus White (whiteshade15), December 2026. Produced with an AI system (Claude); not verified by a human mathematician.

## 1. Statement

A Neumaier graph with parameters (v, k, λ; e, s) is a non-complete k-regular graph on v vertices in which any two adjacent vertices have exactly λ common neighbours, containing a clique of size s such that every vertex outside it has exactly e ≥ 1 neighbours in it.

**Theorem.** Let s ≥ 5. Every Neumaier graph with parameters (s², (s−1)², (s−2)²; s−2, s) is strongly regular.

**Complement form.** Let s ≥ 5 and let H be a graph on s² vertices such that

- H is 2(s−1)-regular;
- any two distinct non-adjacent vertices have exactly 2 common neighbours;
- H contains a coclique C of size s such that every vertex outside C has exactly 2 neighbours in C.

Then any two adjacent vertices of H have exactly s−2 common neighbours.

The two forms are equivalent. The complement has degree s² − 1 − (s−1)² = 2(s−1). Two non-adjacent vertices of the complement have v − 2k + λ = s² − 2(s−1)² + (s−2)² = 2 common neighbours in it. A vertex outside the clique misses s − (s−2) = 2 of its vertices. A graph is strongly regular if and only if its complement is.

The proof is by hand except for Lemma 5, which is a finite computation. For s = 4 the statement is false, and Lemma 5 is the step that fails.

## 2. Notation

We work in H. Write C = {c_1, …, c_s}. For i ≠ j let P_ij = N(c_i) ∩ N(c_j). Since c_i and c_j are not adjacent, P_ij has exactly 2 vertices. Every vertex outside C has exactly two neighbours in C, so the sets P_ij, called *parts*, partition the vertices outside C, and N(c_k) is the union of the parts P_kl with l ≠ k.

For x in P_ij, the parts P_ik and P_jk with k ∉ {i, j} are *near* x, and the parts P_kl with {k, l} ∩ {i, j} = ∅ are *far* from x. Let a_kl(x) be the number of neighbours of x in P_kl. Let S0(x) be 1 if x is adjacent to the other vertex of its part and 0 otherwise. Let S1(x) and S2(x) be the numbers of neighbours of x in near and in far parts.

The passage to the complement, the partition into the sets P_ij and Lemmas 1–3 below are not new. For general μ = v − 2k + λ they are in Section 2 and in Lemmas 4, 5 and 6 of B. Z. Bu, K. Gill and H. Yi, *A parity obstruction for Neumaier graphs with e = s − 2* (Zenodo 23385701, October 2026); the partition is also used for s = 5 by Abiad, De Boeck and Zeijlemaker (arXiv:2308.15406). Short proofs are included to keep the text self-contained.

## 3. Lemmas

**Lemma 1.** For x in P_ij and k ∉ {i, j}: a_ik(x) + a_jk(x) + Σ_{l ∉ {i,j,k}} a_kl(x) = 2.

*Proof.* x and c_k are not adjacent, so they have exactly 2 common neighbours, and these are the neighbours of x in N(c_k). ∎

**Lemma 2.** S0(x) = S2(x). In particular S2(x) ∈ {0, 1}.

*Proof.* Sum Lemma 1 over the s−2 values of k. Each near part is counted once and each far part twice, so S1 + 2·S2 = 2(s−2). The degree of x gives 2 + S0 + S1 + S2 = 2(s−1). Subtract. ∎

A part is of *type I* if its two vertices are not adjacent, and of *type II* if they are adjacent. By Lemma 2, vertices of type I parts have no neighbour in a far part, and each vertex of a type II part has exactly one.

**Lemma 3.** If P_ij = {x, x'} is of type I, the only common neighbours of x and x' are c_i and c_j.

*Proof.* x and x' are not adjacent, and c_i, c_j are already two common neighbours. ∎

**Lemma 4.** If all parts are of type I, any two adjacent vertices of H have exactly s−2 common neighbours.

*Proof.* Every edge of H now joins a vertex of C to a vertex of a part, or joins two near parts. Let x be in P_ij and k ∉ {i, j}. By Lemma 1, a_ik(x) + a_jk(x) = 2. If both of these neighbours were in one part, say P_ik = {w, w'}, then x would be a common neighbour of w and w' other than c_i and c_k, against Lemma 3. So a_ik(x) = a_jk(x) = 1: between two near parts the edges form a perfect matching.

*Edge c_i x with x in P_ij.* The common neighbours are the neighbours of x in the parts P_ik, k ∉ {i, j}. There are s−2.

*Edge x w with x in P_ij and w in P_ik.* Let w' be the other vertex of P_ik. A common neighbour of x and w is c_i, or lies in a part near both, that is in P_jk or in some P_il with l ∉ {i, j, k}. (A vertex of P_ij or P_ik is excluded because parts contain no edge.) Let g be 1 if x and w have the same neighbour in P_jk and 0 otherwise, and let f_l be 1 if they have the same neighbour in P_il and 0 otherwise. Then x and w have 1 + g + Σ f_l common neighbours. Define g' and f'_l in the same way for x and w'. The vertices x and w' are not adjacent, because x has only one neighbour in P_ik, so 1 + g' + Σ f'_l = 2. By the perfect matchings, w and w' have different neighbours in P_jk and in each P_il, and each of these parts has two vertices, so g + g' = 1 and f_l + f'_l = 1. There are s−3 values of l. Hence x and w have 1 + (s−2) − (g' + Σ f'_l) = s−2 common neighbours. ∎

**Lemma 5 (computation).** If s ≥ 5, no part is of type II.

*Reduction to a finite system.* Suppose that P_ij is of type II. Choose a set I of five indices containing i and j, which is possible because s ≥ 5, and rename them 0, …, 4 so that the part is P_01. Consider the 20 vertices of the ten parts with both indices in I. For x among them, in the part {x, x'} = P_ab, define:

- for k in I \ {a, b}: o(x, k) = 1 if x has a neighbour in a part P_kl with l ∉ I, and 0 otherwise. Such parts are far from x, so by Lemma 2 there is at most one such neighbour over all l and k;
- far(x) = 1 if x has a neighbour in a part with no index in I, and 0 otherwise.

Then the following hold in H, for every s ≥ 5.

- **(R1)** [x adjacent to x'] = (number of neighbours of x in far parts with both indices in I) + Σ_k o(x, k) + far(x). This is Lemma 2, with far parts sorted by whether they have two, one or no index in I.
- **(R2)** For each k in I \ {a, b}: (number of neighbours of x in the parts with both indices in I, one of them k) + o(x, k) = 2. This is Lemma 1.
- **(R3)** Two non-adjacent vertices among the 20 have at most 2 common neighbours among the 20 vertices and c_0, …, c_4.
- **(T)** The two vertices of P_01 are adjacent.

The integer s does not appear in this system. The unknowns are the edges among the 20 vertices and the values o(x, k), far(x) in {0, 1}.

*Computation.* The system (R1), (R2), (R3), (T) has no solution. This is the output of `local_search.cpp`, an exhaustive search that uses no solver and no symmetry, and of `local_model.py`, which uses the CP-SAT solver. ∎

*Controls.* Without (T) the five-index system has solutions, and exhaustive enumeration finds exactly 512 of them. With (T) but only four indices it also has solutions, as it must: Lemmas 1–4 also hold for s = 4, where the theorem is false, so a part of type II exists there. A third program by the reviewer (brute force on three indices, then gluing to four and five; not included here) also found 512 solutions, all with every part of type I.

**Proof of the theorem.** By Lemma 5 all parts of H are of type I. By Lemma 4 any two adjacent vertices of H have s−2 common neighbours. So H is strongly regular, and so is its complement. ∎

## 4. Independent check on the whole graph

`full_model.py s` describes the whole graph H for one value of s, with all its conditions and exact equality in the common neighbour condition, and assumes that P_01 is of type II. Here the indices run from 0 to s−1. By Lemma 2 the first vertex of P_01 then has a neighbour in some far part P_kl. After renumbering the indices other than 0 and 1, and exchanging the names of the two vertices of that part if necessary, this neighbour is the first vertex of P_23. The solver finds no solution for s = 5, 6, 7, 8, and finds one for s = 4. This check does not use (R1)–(R3), but it does use Lemma 2 and the solver.

## 5. Dependencies and weakest point

- The theorem depends on Lemma 5, hence on a computation. No formal certificate of the search is provided.
- The statement for all s ≥ 5 depends on (R1)–(R3) being necessary conditions for every s. This is the weakest point: it was checked by hand only, by AI, and all five-index programs start from it.
- If (R1)–(R3) were wrong, the cases s = 6, 7, 8 (36, 49 and 64 vertices) would still be supported by section 4 together with Lemma 4.
- A strictly Neumaier graph with these parameters for some s ≥ 5 would refute the theorem. A solution of the five-index system (R1), (R2), (R3) together with (T) would refute the proof.
