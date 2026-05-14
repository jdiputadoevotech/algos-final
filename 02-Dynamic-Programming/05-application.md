# 05 — Dynamic Programming: Real-World Applications

DP is the workhorse anywhere a problem decomposes into overlapping subproblems with optimal substructure.

## Bioinformatics

- **Sequence alignment** — Needleman–Wunsch (global) and Smith–Waterman (local) algorithms are LCS variants with scoring matrices. Powers BLAST, used in every genome analysis pipeline (DNA, RNA, protein matching).
- **RNA secondary structure prediction** — Nussinov's algorithm uses DP to maximize base-pair matchings.
- **Phylogenetic tree construction** — DP scores evolutionary distance between species.

## Natural Language Processing

- **Spell checkers / autocorrect** — Levenshtein edit distance (a direct LCS cousin) ranks suggestions in Google Search, iOS keyboard, Microsoft Word.
- **Speech recognition** — Viterbi algorithm (DP over hidden Markov models) decodes the most likely word sequence from audio frames. Used in Siri, Alexa, Google Assistant.
- **Machine translation** — older statistical MT systems used DP for word/phrase alignment.

## Finance & Operations

- **Knapsack problem** — portfolio optimization with budget constraints, cargo loading at FedEx/UPS, ad slot allocation.
- **Coin change** — ATM and vending machine change dispensing; though greedy works for "canonical" currency systems, DP guarantees the optimal answer for any denomination set.
- **Inventory management** — Wagner–Whitin algorithm (DP) for optimal lot-sizing in supply chains.
- **Option pricing** — binomial tree pricing of American options uses backward DP over time steps.

## Compilers & Systems

- **Code optimization** — register allocation in compilers (e.g., LLVM) uses DP for live-range splitting.
- **Diff tools** — `git diff`, `diff`, Beyond Compare implement LCS to compute the minimal change set between two files.
- **Image stitching / seam carving** — DP finds the lowest-energy seam to remove from an image when resizing.

## Networking & Graphs (covered later)

- Bellman–Ford routing (topic 07) is itself a DP.
- Floyd–Warshall (topic 08) is the canonical all-pairs DP.

## Why DP specifically

| Problem trait                                       | DP works           |
| --------------------------------------------------- | ------------------ |
| Overlapping subproblems (same input recomputed)     | ✅ memoize/tabulate |
| Optimal substructure (optimal whole = optimal parts) | ✅                  |
| No greedy choice property                           | DP, not greedy     |
| Exponential brute force feasible to prune           | DP is the savings  |

## Concrete software

- **BLAST** (NCBI) — biological sequence search, used billions of times per year.
- **Microsoft Office spell-check** — edit distance + dictionary.
- **`diff` / `git`** — LCS-based line difference.
- **Excel solver / LINGO** — knapsack and resource-allocation DP under the hood.
