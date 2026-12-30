# comp_new

My competitive programming workspace: C++ and Python starter templates, reusable snippets, and a small benchmarking script.

## Layout

| Path | What it is |
|---|---|
| `template.cpp` | C++ starter template |
| `template.py` | Python starter template |
| `cpp.cpp`, `py.py` | Scratch files for the problem I'm currently solving |
| `templates/` | Snippets to paste into a solution when needed |
| `benchmark.py` | Generates a large input and times a Python solution |
| `input.txt` | The input that `benchmark.py` generates |

## Starter templates

**`template.cpp`** has type aliases, common constants, `chmin`/`chmax`, floor and ceiling division, `cin >>` for pairs and vectors, hash maps and sets with a randomized hash (`umap`, `uset`), and a `dbg(...)` macro that only prints when compiled with `-DLOCAL`.

**`template.py`** has short input and output helpers, common constants, and a `@recursion` decorator for deep recursion without hitting Python's recursion limit.

Both read the number of test cases first. For a single test case, comment out `cin >> tc;` in C++ or set `tc = False` in Python.

## Snippets

| File | Contents |
|---|---|
| `snippets.cpp` | DSU, Fenwick tree, segment tree, modular power and nCr, randomized hash, ordered set |
| `dsu.cpp`, `dsu.py` | Disjoint set union |
| `segment_tree.py` | Segment tree with point update and range query |
| `factorize.py` | Prime sieve, factorization and divisors (call `sieve_primes` first) |
| `gcd.py` | Extended Euclidean algorithm, returns `(x, y, g)` with `ax + by = g` |
| `modular_inverse.py` | Modular inverse for a prime modulus |
| `fileio.py` | Redirects stdin and stdout to `.in` and `.out` files |

Range queries differ by language: the C++ structures use half-open `[l, r)`, while `segment_tree.py` uses inclusive `[l, r]`. Both are 0-indexed.

`dsu.cpp` is adapted from KACTL and CSAcademy.

## Usage

The C++ code needs GCC, since it uses `<bits/stdc++.h>` and, in places, GCC's policy-based data structures. I compile with C++23:

```bash
g++ -std=c++23 -O2 -Wall -Wextra cpp.cpp -o a.out && ./a.out
```

To see `dbg(...)` output and catch out-of-bounds access:

```bash
g++ -std=c++23 -g -DLOCAL -D_GLIBCXX_DEBUG cpp.cpp -o a.out && ./a.out
```

On macOS, `g++` is Apple's Clang, so use Homebrew's GCC instead (for example `g++-14`).

To time `py.py` on a large input (requires `pypy3`):

```bash
python3 benchmark.py
```

This overwrites `input.txt`. Edit `generate_large_input` to match the problem's input format.
