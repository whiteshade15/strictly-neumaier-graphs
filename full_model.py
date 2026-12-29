#!/usr/bin/env python3
"""The whole graph H of PROOF.md for one value of s, assuming that P_01 is a type II part (section 4).
Usage: python3 full_model.py s"""
import itertools, sys
from ortools.sat.python import cp_model

s = int(sys.argv[1])
V = [(p, t) for p in itertools.combinations(range(s), 2) for t in (0, 1)]   # the vertices outside C
n = len(V)
M = cp_model.CpModel()
e = {(a, b): M.NewBoolVar("") for a in range(n) for b in range(a + 1, n)}
adj = lambda a, b: e[min(a, b), max(a, b)]

for x in range(n):
    M.Add(sum(adj(x, y) for y in range(n) if y != x) == 2 * (s - 1) - 2)                    # degree
    for k in range(s):
        if k not in V[x][0]:                                       # x and c_k: 2 common neighbours
            M.Add(sum(adj(x, y) for y in range(n) if y != x and k in V[y][0]) == 2)
for a, b in e:
    both = []
    for w in range(n):
        if w not in (a, b):
            z = M.NewBoolVar("")
            M.AddBoolAnd([adj(a, w), adj(b, w)]).OnlyEnforceIf(z)
            M.AddBoolOr([adj(a, w).Not(), adj(b, w).Not(), z])
            both.append(z)
    in_C = len(set(V[a][0]) & set(V[b][0]))
    M.Add(sum(both) + in_C == 2).OnlyEnforceIf(e[a, b].Not())      # non-adjacent: exactly 2
u, z = V.index(((0, 1), 0)), V.index(((2, 3), 0))
M.Add(adj(u, u ^ 1) == 1)                                          # P_01 is of type II
M.Add(adj(u, z) == 1)                                              # far neighbour of u, by Lemma 2

S = cp_model.CpSolver()
S.parameters.max_time_in_seconds = 3000
print(f"s={s}: {S.StatusName(S.Solve(M))}")
