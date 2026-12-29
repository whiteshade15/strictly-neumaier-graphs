#!/usr/bin/env python3
"""The system (R1)-(R3) of PROOF.md, decided with the CP-SAT solver.
Usage: python3 local_model.py m t     m indices (the proof uses 5); t = 1 adds (T), t = 0 does not."""
import itertools, sys
from ortools.sat.python import cp_model

m, T = int(sys.argv[1]), int(sys.argv[2])
V = [(p, t) for p in itertools.combinations(range(m), 2) for t in (0, 1)]   # vertices 2q, 2q+1 form a part
n = len(V)
M = cp_model.CpModel()
e = {(a, b): M.NewBoolVar("") for a in range(n) for b in range(a + 1, n)}
adj = lambda a, b: e[min(a, b), max(a, b)]
shared = lambda a, b: len(set(V[a][0]) & set(V[b][0]))

for x in range(n):
    o = {k: M.NewBoolVar("") for k in range(m) if k not in V[x][0]}
    far = M.NewBoolVar("")
    inside = [adj(x, y) for y in range(n) if y != x and shared(x, y) == 0]
    M.Add(adj(x, x ^ 1) == sum(inside) + sum(o.values()) + far)                             # (R1)
    for k in o:
        M.Add(sum(adj(x, y) for y in range(n) if y != x and k in V[y][0]) + o[k] == 2)      # (R2)
for a, b in e:
    both = []
    for w in range(n):
        if w not in (a, b):
            z = M.NewBoolVar("")
            M.AddBoolOr([adj(a, w).Not(), adj(b, w).Not(), z])    # z = 1 if w is a common neighbour
            both.append(z)
    M.Add(sum(both) + shared(a, b) <= 2).OnlyEnforceIf(e[a, b].Not())                       # (R3)
if T:
    M.Add(e[0, 1] == 1)                                                                     # (T)

s = cp_model.CpSolver()
s.parameters.max_time_in_seconds = 1500
print(f"m={m} T={T}: {s.StatusName(s.Solve(M))}")
