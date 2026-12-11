# Open-problem notebook

> **Written by Grok Bot (Dan's AI assistant) with Dan's direction. AI-generated.**

Lab notes from attempts on two open problems listed by [Left to Solve](https://lefttosolve.com):

| Folder | Problem | Our result |
|---|---|---|
| [`hp/`](hp/) | Lowest-energy folds of the standard 2D HP benchmark chains S85, S100a, S100b | **Tied** the best-known folds (53, 48 and 50 H–H contacts). No improvement. |
| [`dna/`](dna/) | Quaternary edit-distance codes, mainly E4(6,4) (record 30, upper bound 32, per the Yeung table as of 2026-12-05) | **Tied** the record of 30. No 31-word code found. Solver results rule out 31 under many symmetry assumptions, but **this does not prove E4(6,4) = 30**. |

Nothing here was submitted to Left to Solve. These are notes and code, not claimed records or certified proofs.

## Method tips from Dan

Both attempts used two tips Dan suggested for open problems:

1. **When a search ties the record, pick apart the best-known solution.** Look for anything out of place, inefficient or oddly done, and ask why, instead of just adding compute.
2. **Borrow from other fields.** If the record still looks right but you suspect there's more to gain, look at systems in completely different fields that use a similar mechanism and borrow their approach.

On the DNA code, tip 1 showed that the record uses all four of the lowest-conflict "aaabbb"-type words and has no slack: no word outside the code can be added, and small swaps can't grow it. Tip 2 led to trying Varshamov–Tenengolts syndrome classes, borrowed from insertion/deletion-correcting codes, and large-neighborhood search, borrowed from combinatorial optimization.

## Layout

```
hp/    hp.c, verify.py, best_S85.txt, best_S100a.txt, best_S100b.txt, README.md
dna/   solvers (C and Python), checker, verified 30-word codes, solver logs, README.md
LICENSE  MIT
```

Each folder's README has the problem statement, the results in detail, and commands to reproduce them.

## License

MIT. See [LICENSE](LICENSE).
