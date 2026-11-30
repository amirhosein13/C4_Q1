# Picky Editor (`editor`) — TPS task

Source: ICPC 2026 Asia Shenyang Regional, Problem M "Picky Editor II", turned into an IOI-style task
with a function interface (grader), subtasks and a CMS admin-panel package.

* Statement: `statement/index.md` (English), `statement/index-fa.md` (Persian), PDFs in `statement/`.
* CMS package (upload by hand): `cms_upload/`. Upload guide (Persian): `CMS_UPLOAD_GUIDE.md`.
* Limits chosen: **1.5 s**, **256 MiB** (model: ≤ 0.5 s, 87 MiB on the largest tests).

## Interface

```
std::string final_string(std::string ops);   // editor.h
```

The grader reads `T` and `T` operation strings, calls `final_string` once per string and prints the
result (`-` if empty). Output is unique, so judging is a whitespace-insensitive comparison
(CMS "white diff"; the TPS checker `checker/checker.cpp` does the same token comparison).

## Solution

`S` is kept as a stack. A deletion keeps `S` square-free, and after appending `c` only a **suffix**
of `S+c` can be a new square, so we must decide quickly whether `S+c` (length `t`) ends with a square
`XX`, `|X| = L`, `1 ≤ L ≤ t/2`.

Lemma (editorial). In a square-free string, two equal substrings of length `d` end more than `d` positions apart
(if they ended `0 < r ≤ d` apart, the overlap gives a square of length `2r`).

For every `k` with `2·2^k ≤ t`, let `d = 2^k` and look at the last block `B = (S+c)[t-d+1..t]`.
A square with `L ∈ [d, 2d)` forces `B` to also end at `p = t-L ∈ [t-2d+1, t-d]`.
Look up the **latest** earlier position `p` where a block of length `d` equal to `B` ends:

* if `t - p ≤ d`, the two copies overlap/touch → `S+c` ends with a square → reject;
* else, by the lemma it is the only candidate in the window; if `t-p < 2d` and `2(t-p) ≤ t`,
  compare the two halves of length `L = t-p` by hashing.

Every `L` belongs to exactly one `k`, so `O(log n)` hash look-ups per append.
Hashes: polynomial mod `2^61-1` with a random base (the tests contain anti-hash cases for
`mod 2^64` with any base and for fixed `(10^9+7, 131)`-style hashes). The per-level tables are hash
chains indexed by `(position, level)`; because the stack is LIFO, every node removed on `-` is the head
of its bucket, so deletions are `O(log n)` too.

Complexity: `O(n log n)` time, `O(n log n)` memory (~5.7M nodes for `n = 3·10^5`).

## Subtasks

| # | Score | Constraint | Intended idea |
|:-:|:-:|:--|:--|
| 1 | 5  | only `a`, `b`, `-` | over two letters every square-free string has length ≤ 3, so any simulation works |
| 2 | 10 | `Σn ≤ 300` | brute force: try every `L`, compare substrings (`O(n^3)`) |
| 3 | 20 | `Σn ≤ 20000` | only suffix squares matter; `O(|S|)` per append (Z-function / hashing) → `O(n^2)` |
| 4 | 30 | no `-` | the fast check (block-occurrence lemma + doubling, or `O(√n)` blocks) without having to support deletions |
| 5 | 35 | none | make the fast structure stack-consistent under deletions |

Test names are `SS-TT` (subtask where the test was generated, index). Included subtasks:
small ⊇ samples; medium ⊇ samples, small; full ⊇ everything.

## Solutions (`solutions.json`)

| file | idea | samples | 1 | 2 | 3 | 4 | 5 | CMS score |
|--|--|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| model.cpp | O(n log n) doubling + hashing | AC | AC | AC | AC | AC | AC | 100 |
| correct_sqrt.cpp | O(n√n) single block size | AC | AC | AC | AC | AC | AC | 100 |
| brute.cpp | try all L with substr compare | AC | AC | AC | TLE | TLE | TLE | 15 |
| part_s1.cpp | only checks squares of length 2 and 4 | WA | AC | WA | WA | WA | WA | 5 |
| part_quad.cpp | Z-function per append, O(n²) | AC | AC | AC | AC | TLE | TLE | 35 |
| part_nohyph.cpp | model idea, tables not cleaned on `-` | WA | WA | WA | WA | AC | WA | 30 |
| tle_map.cpp | model idea with `map<hash,vector>` | AC | AC | AC | AC | TLE | TLE | 35 |
| wa_short.cpp | heuristic: only half-lengths ≤ 50 | AC | AC | WA | WA | WA | WA | 5 |
| wa_undo.cpp | misreads `-` as "undo last letter op" | WA | WA | WA | WA | AC | WA | 30 |
| wa_ull.cpp | model with hashing mod 2^64 (random odd base) | AC | AC | AC | WA | WA | WA | 15 |
| wa_mod.cpp | model with fixed mod 1e9+7, base 131 | AC | AC | WA | WA | WA | WA | 5 |
| wa_overflow.cpp | model with 32-bit overflowing hash arithmetic | AC | AC | WA | WA | WA | WA | 5 |

## Tests / generators

* `gen/gen.cpp` (testlib, seeded by its arguments), modes:
  `rand` (uniform letters / hyphens), `walk` (guided walk on square-free strings, chooses rejected letters
  with long squares), `word` (follows the infinite ternary square-free Thue / Leech words → stack depth up to
  3·10^5, kills quadratic solutions), `saw` (grow/shrink cycles, stresses deletions), `rep` (block `X`
  repeated: first rejection only via a square of half-length `|X|`, kills short-square heuristics),
  `many` (3·10^5 one-letter calls), `fixed` (periodic patterns).
* `gen/gen_antihash.cpp`: `tm` builds `P1 Z P2 Z` where `P1 - P2 = x^64·∏(1-x^{2^j})` (Thue–Morse) so the
  halves collide modulo 2^64 for **every** base (even or odd, both hash directions) while the string is
  square-free; `prime` finds birthday collisions for fixed moduli {1e9+7, 1e9+9, 998244353, 2^31-1, 19260817}
  × bases {29, 31, 37, 131, 137, 233, 10007, 13331}, both directions.
* `gen/sq.h`: incremental square-suffix detector used by the generators.
* `validator/validator.cpp <subtask>`: strict format + global + per-subtask constraints
  (`subtask_sensitive_validators` in `subtasks.json`).
* `stress/run_stress.sh [N]`: model vs brute on N small random tests (4000 passed).

## Commands

```
tps gen                       # generate + validate all tests
tps invoke solution/model.cpp # judge a solution
bash stress/run_stress.sh 4000
bash cms_upload/build.sh      # rebuild PDFs, tests.zip, attachments, checker; verify regexes
```
