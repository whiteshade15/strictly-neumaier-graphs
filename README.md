# No strictly Neumaier graph exists for three open parameter sets

Cyrus White (whiteshade15), December 2026.

**AI disclosure.** This work was produced with an AI system (Claude). The proof in `PROOF.md` is computer-assisted. It was checked by a separate AI review pass, which wrote its own programs for the computation (`local_search.cpp` is a cleaned-up version of one of them). No human mathematician has verified it. Please treat it as a claim to be checked, and please open an issue if you find an error.

## Result

A Neumaier graph with parameters (v, k, λ; e, s) is a non-complete k-regular graph on v vertices in which adjacent vertices have λ common neighbours, and which contains a clique of size s such that every vertex outside it has exactly e ≥ 1 neighbours in it. It is *strictly* Neumaier if it is not strongly regular.

**Theorem.** For every s ≥ 5, a Neumaier graph with parameters (s², (s−1)², (s−2)²; s−2, s) is strongly regular.

So there is no strictly Neumaier graph with parameters

- (36, 25, 16; 4, 6),
- (49, 36, 25; 5, 7),
- (64, 49, 36; 6, 8).

These three entries are blank (existence unknown) in Table 1 of A. Abiad, M. De Boeck and S. Zeijlemaker, *On the existence of small strictly Neumaier graphs*, Graphs Combin. 40 (2024), 51, arXiv:2308.15406 (v3 consulted). The case s = 5, that is (25, 16, 9; 3, 5), was already settled in that paper. The theorem fails for s = 4: a strictly Neumaier graph with parameters (16, 9, 4; 2, 4) exists (R. J. Evans, S. Goryainov and D. Panasenko, *The smallest strictly Neumaier graph and its generalisations*, Electron. J. Combin. 26(2) (2019), P2.29).

## Idea of the proof

In the complement, the regular clique becomes a coclique C = {c_1, …, c_s}, and the other vertices split into pairs P_ij, the common neighbours of c_i and c_j. If no pair P_ij is an edge, a short count shows that the graph is strongly regular. If some pair is an edge, look only at five indices, that is at 20 vertices. The conditions that these 20 vertices must satisfy do not depend on s, and a finite computation shows that they are contradictory. This one computation therefore covers all s ≥ 5.

The passage to the complement, the sets P_ij and the first three lemmas are already in the note of Bu, Gill and Yi cited below (for general μ). What is added here is Lemma 4, the reduction to five indices, and the computation.

## Files

- `PROOF.md`: statement, full proof, dependencies, weakest point.
- `local_search.cpp`: the five-index computation by exhaustive search, without any solver. Run `g++ -O3 -o local_search local_search.cpp && ./local_search 5 1` (under a minute).
- `local_model.py`: the same computation with the CP-SAT solver. Run `python3 local_model.py 5 1` (a few seconds).
- `full_model.py`: a check on the whole graph for one value of s, without the reduction to five indices. Run `python3 full_model.py 6` (about a minute or less; s = 7 and s = 8 took about 3 and 8 minutes on a 4-core machine).
- `expected-output.txt`: outputs of these commands and of the controls.

The Python programs need `ortools` (`pip install ortools`; tested with version 9.15). An answer `UNKNOWN` means that the time limit was reached and proves nothing.

## Reservations

- **Novelty is not established.** B. Z. Bu, K. Gill and H. Yi, *A parity obstruction for Neumaier graphs with e = s − 2* (Zenodo 23385701, October 2026), study the whole family e = s − 2 with a second parameter μ = v − 2k + λ. They prove that μ odd forces 4 | s, settle several further cases by computer, and conjecture that the graph on 16 vertices is the only strictly Neumaier graph with e = s − 2. The theorem above is the case μ = 2 of that conjecture for s ≥ 5; their note does not settle it for s ≥ 6. I did not find the result elsewhere on arXiv, Zenodo or OpenAlex, or by web search (28 December 2026), but I have not read every recent paper. In particular I have not read in full *On Neumaier Cayley graphs* (R. J. Evans, S. Goryainov, G. Ryabov and Z. Da, Discrete Math. 350, online 2026, arXiv:2602.05412), *Edge-regular graphs with fixed smallest eigenvalue with an application to Neumaier graphs* (Q. Yang and J. H. Koolen, Discrete Math. 348, 2025), or the journal version of the table.
- **Weakest point.** The reduction from the whole graph to 20 vertices (conditions (R1)–(R3) in `PROOF.md`) was checked only by hand, by AI. All five-index programs start from it, so an error there would affect all of them. For the three parameter sets above, `full_model.py` gives the same answer without this reduction, but it relies on the solver.
- Nothing is proved here for μ > 2.
