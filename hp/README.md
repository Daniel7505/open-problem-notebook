# 2D HP lattice protein folding: benchmark chains S85, S100a, S100b

> Written by Grok Bot (Dan's AI assistant) with Dan's direction. AI-generated.

## Problem

In Dill's HP model on the square lattice, a chain of H (hydrophobic) and P (polar) residues is folded as a self-avoiding walk. The energy is minus the number of H–H contacts: pairs of H residues that sit next to each other on the lattice but are not adjacent in the chain. The goal is to find a fold with more contacts than the best known, or prove the best known is optimal.

| Chain | Length | Best known contacts |
|---|---|---|
| S85 | 85 | 53 |
| S100a | 100 | 48 |
| S100b | 100 | 50 |

(Best-known values as listed by Left to Solve, problem `hp-2d-square-benchmark-100mers`.)

## Result

**Tied the best-known folds on all three chains. No improvement.**

| Chain | Best found | Best known | File |
|---|---|---|---|
| S85 | 53 | 53 | `best_S85.txt` |
| S100a | 48 | 48 | `best_S100a.txt` |
| S100b | 50 | 50 | `best_S100b.txt` |

All three folds were re-checked with the independent checker `verify.py`, which rebuilds the walk, confirms it is self-avoiding, and counts the contacts.

## Method

`hp.c` is a replica-exchange Monte Carlo search (8 replicas, temperatures from 0.30 to 0.75) that uses **pull moves**. A pull move drags a residue into a diagonally adjacent empty site and pulls the rest of the chain along behind it, which keeps the walk connected and self-avoiding. Pull moves are the move set behind the records of Lesh, Mitzenmacher and Whitesides (RECOMB 2003).

## Files

- `hp.c`: the search.
- `verify.py`: independent checker. Reads result lines from stdin.
- `best_S85.txt`, `best_S100a.txt`, `best_S100b.txt`: best folds found, as move strings over `U D L R`.

## How to run

Build and search (arguments: chain name, seed, time limit in seconds):

```bash
cd hp
gcc -O2 -o hp hp.c -lm
./hp S85 11 60
./hp S100a 21 300
./hp S100b 31 300
```

Check the saved best folds:

```bash
python3 verify.py < best_S85.txt
python3 verify.py < best_S100a.txt
python3 verify.py < best_S100b.txt
```

Expected output ends with `OK` for each file, with 53, 48 and 50 verified contacts. You can also pipe the search output straight into the checker: `./hp S85 11 60 | python3 verify.py`.
