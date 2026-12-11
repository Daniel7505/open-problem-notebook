# DNA codes: quaternary edit-distance code E4(6,4)

> Written by Grok Bot (Dan's AI assistant) with Dan's direction. AI-generated.

## Problem

E4(n, d) is the largest number of words of length n over the 4-letter alphabet {A, C, G, T} such that any two distinct words have **Levenshtein distance at least d**. Levenshtein distance counts single-letter insertions, deletions and substitutions. So E4(6,4) is the largest set of distinct length-6 words whose pairwise Levenshtein distance is at least 4. There are no other constraints on the words; the checker `check.py` verifies exactly these conditions (no duplicates, length 6, alphabet ACGT, every pair at distance 4 or more).

**Known bounds:** 30 ≤ E4(6,4) ≤ 32 (Yeung's maintained table at abrahamyeung.com/edit-codes, as of 2026-12-05). The record 30-word code came from a prescribed-symmetry search (Yeung, arXiv:2609.39081). The stretch target E4(7,5) has bounds 20 ≤ E4(7,5) ≤ 24.

A new record would be a 31-word code for (6,4), or 21 words for (7,5). An upper bound would need a certificate that an outside checker can verify.

## Results

**No 31-word code was found. The record of 30 still stands.**

The search treated a code as a maximum-weight independent set in a conflict graph, and split the search by symmetry. The isometries of the problem are the 24 letter permutations combined with optionally reversing the word (the group S4 × C2, order 48). A code is "symmetric under H" if every element of a subgroup H maps the code to itself. Any subgroup is conjugate to one of 33 conjugacy-class representatives, labeled g0 … g32 here (g0 is the trivial group). For each class, the problem becomes choosing whole orbits of H.

### Symmetry-restricted CP-SAT results

| Class | \|H\| | Best found | Solver bound | Solver status |
|---|---|---|---|---|
| g6 | 3 | 28 | 28 | OPTIMAL |
| g7, g8, g14, g15 | 4 | 28 | 28 | OPTIMAL |
| g10 | 4 | 26 | 26 | OPTIMAL |
| g12, g9 | 4 | 18 | 18 | OPTIMAL |
| g11 | 4 | 4 | 4 | OPTIMAL |
| **g13** | 4 | **30** | 30 | OPTIMAL |
| g18 | 6 | 28 | 28 | OPTIMAL |
| g16 | 6 | 25 | 25 | OPTIMAL |
| g17 | 6 | 16 | 16 | OPTIMAL |
| g22, g23, g27 | 8, 8, 12 | 28 | 28 | OPTIMAL |
| g19, g25 | 8 | 24 | 24 | OPTIMAL |
| g26 | 12 | 16 | 16 | OPTIMAL |
| g20, g21, g24 | 8 | 4 | 4 | OPTIMAL |
| g2 | 2 | 18 | 18 | OPTIMAL |
| g3 | 2 | **30** | 62 | FEASIBLE (not closed) |
| g4 | 2 | **30** | 48 | FEASIBLE (not closed) |
| g1 | 2 | 25 | 65 | FEASIBLE (not closed) |
| g5 | 2 | 25 | 61 | FEASIBLE (not closed) |
| g0 (trivial) | 1 | not run | – | – |

Sources: `exact_sym.log` (order 3 and up) and `exact_ord2.log` (order 2). The g13 run is not in `exact_sym.log`; its result file is `cpsat_g13_H4_30.txt`. Re-running `cpsat.py g13_H4` while preparing this notebook again returned OPTIMAL with 30.

- **Order 3 and up:** every class that was run is closed by the solver. Only g13 reaches 30; all the others reach 28 or less.
- **Order 2:** g2 is closed at 18. g3 and g4 each found a 30-word code, but their bounds (62 and 48) are far above 30, so they are not closed. g1 and g5 reached 25 and are also not closed.
- **No symmetry:** the trivial group was not run. It is the full problem.

**Important caveat:** the "OPTIMAL" results above are **CP-SAT solver results, not certified proofs.** CP-SAT does not emit a proof certificate that an independent checker can verify, so an outside reader has to trust the solver. **Nothing in this notebook proves E4(6,4) = 30.** The open cases are codes with only order-2 symmetry (g1, g3, g4, g5) and codes with no symmetry at all. A 31-word code, if one exists, would have to live in one of those cases.

### Other findings

- **Large-neighborhood re-solves.** Starting from the record, remove r of its 30 words and solve the rest of the space exactly with CP-SAT. With r = 14, 17 and 20, no re-solve got past 30 (`lns.py`; the logs are not included here).
- **The record is tight.** The record uses all four "aaabbb"-type words that it can (000333, 111222, 222000, 333111 in digits). These are among the lowest-conflict words in the whole space: each conflicts with 693 other words, the minimum. The record also has **no slack**: no word outside it can be added, and exhaustive k-swap searches (`swap.py`) found no way to trade k words for k+1.
- **The published record's header understates its symmetry.** It says the code is invariant under a group of order 2, but the code's full symmetry group has **order 4** (checked with `analyze.py`). That matches g13, the only order-4 class that reaches 30.
- **All our 30-word codes are the record in disguise.** `found30_g13.txt`, `cpsat_g13_H4_30.txt`, `cpsat_g3_H2_30.txt` and `cpsat_g4_H2_30.txt` all verify as valid 30-word codes, and each is equivalent to the published record `rec30.txt` under a letter renaming and/or reversal. So every route we tried landed on the same code.
- **Greedy and lexicode orderings** reached at most 25 (`lexi.py`: lexicode 20, random greedy at most 22, minimum-degree-first greedy 25).
- **Varshamov–Tenengolts syndrome classes** reached about 21 (best 21; see `synd.py`). This was the "borrow from another field" attempt, using the syndrome idea from insertion/deletion-correcting codes.
- **Stretch problem E4(7,5):** tied the record of 20 (the solver closed the order-4 class g8 at 20). No 21-word code was found. The log for that run is not included.

## Files

**Checkers and analysis**
- `check.py`: independent checker (exact Levenshtein DP).
- `analyze.py`: distance histogram, letter usage, symmetry group of a code, and distance of every non-code word to the code.
- `swap.py`: exhaustive search for improving k-swaps around a code.

**Solvers**
- `ts.c`: plain tabu search.
- `mwis.c`: iterated local search for weighted independent set on an orbit graph.
- `sym.py`: enumerates the subgroup classes and runs a MILP per class (SciPy).
- `gen.py` / `gen7.py`: build the orbit conflict graphs for n=6, d=4 and n=7, d=5 into `graphs/` and `graphs7/`.
- `mkdm6.py`: builds the 4096×4096 Levenshtein distance matrix `DM6.npy` (needed by `cliques2.py`, `lns.py`, `lexi.py`, `synd.py`).
- `cliques2.py`: builds clique constraints for the conflict graph into `cliques6.pkl`, and checks that they cover every conflict pair.
- `cpsat.py`: CP-SAT maximum independent set restricted to one symmetry class.
- `cps7.py`: CP-SAT weighted independent set on an E4(7,5) orbit graph, with pairwise constraints.
- `lns.py`: large-neighborhood re-solve around a code.
- `lexi.py`: lexicode and greedy baselines.
- `synd.py`: Varshamov–Tenengolts-style syndrome classes, solved exactly inside each class.

**Codes (all valid 30-word codes, equivalent to the record)**
- `rec30.txt`: the published record, with its original header.
- `found30_g13.txt`: our first 30-word code (orbit search on g13).
- `cpsat_g13_H4_30.txt`, `cpsat_g3_H2_30.txt`, `cpsat_g4_H2_30.txt`: 30-word codes from CP-SAT.

**Logs**
- `exact_sym.log`, `exact_ord2.log`: CP-SAT results per symmetry class.

## Requirements

- A C compiler (gcc) for `ts.c` and `mwis.c`.
- Python 3 with NumPy and SciPy (`sym.py`, `gen.py`, `gen7.py`), plus OR-Tools for the CP-SAT scripts (`pip install ortools`).

The generated files `DM6.npy`, `cliques6.pkl`, `graphs/` and `graphs7/` are not in the repo because they are large. The commands below rebuild them.

## How to run

Verify the codes:

```bash
cd dna
python3 - <<'PY'
from check import check
for f in ['rec30.txt','found30_g13.txt','cpsat_g13_H4_30.txt','cpsat_g3_H2_30.txt','cpsat_g4_H2_30.txt']:
    ws=[l.strip() for l in open(f) if l.strip() and not l.startswith('#')]
    if set(''.join(ws))<=set('0123'): ws=[''.join('ACGT'[int(c)] for c in w) for w in ws]
    print(f, len(ws), check(ws,6,4))
PY
```

Each line should end with `(True, 4)`.

Inspect the record (use the digit form; `analyze.py` expects digits 0–3):

```bash
python3 analyze.py rec30.txt      # prints 4 symmetries, i.e. order 4
python3 swap.py rec30.txt 4 4     # exhaustive swaps removing up to 4 words: best gain 0
```

Rebuild the helper data (about a minute):

```bash
python3 mkdm6.py        # writes DM6.npy
python3 cliques2.py     # writes cliques6.pkl; should report "uncovered conflict pairs 0"
python3 gen.py          # writes graphs/ (n=6)
```

Symmetry-restricted CP-SAT (arguments: class, time limit in seconds, workers):

```bash
python3 cpsat.py g13_H4 300 4     # OPTIMAL, 30
python3 cpsat.py g27_H12 60 4     # OPTIMAL, 28
python3 cpsat.py g3_H2 480 4      # finds 30, not closed
```

Other searches:

```bash
python3 lexi.py
python3 synd.py
grep -v '^#' rec30.txt > rec30_form.txt
python3 lns.py rec30_form.txt 14 600 14
gcc -O2 -o ts ts.c -lm && ./ts 6 4 31 1 60 | python3 check.py 4
gcc -O2 -o mwis mwis.c -lm && ./mwis graphs/g13_H4.txt 1 60
```

Note: `lns.py` reads a code in digit form (0–3), one word per line. `rec30.txt` is already in digits, but its `#` header lines must be removed first, as the `grep` line above does.

Stretch problem E4(7,5):

```bash
python3 gen7.py                                   # writes graphs7/
python3 cps7.py graphs7/g8_H4.txt 600
```
