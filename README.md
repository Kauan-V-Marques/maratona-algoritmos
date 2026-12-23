# maratona-algoritmos

[![CI](https://github.com/Kauan-V-Marques/maratona-algoritmos/actions/workflows/ci.yml/badge.svg)](https://github.com/Kauan-V-Marques/maratona-algoritmos/actions/workflows/ci.yml)

A tested, header-only **C++17 library of classic competitive-programming algorithms**, plus 16
contest-style problems with statements I wrote myself, each solved with the library.
Every algorithm is checked against a brute-force reference with **randomized stress tests**, the
whole suite also runs under **AddressSanitizer + UndefinedBehaviorSanitizer** with GCC and Clang,
and a benchmark measures contest-sized inputs.

## What this shows

| Résumé item | Evidence in this repo |
|---|---|
| C/C++ | Modern C++17, header-only library, `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror` |
| Programming marathon (17th place) | Graph, DP, data-structure, string and number-theory techniques used in ICPC-style contests |
| Testing discipline | 23 sample tests + 5 stress suites (23 checks, 500 random cases each by default) |
| CI / GitHub Actions | Matrix GCC/Clang x Release/Sanitizers, extra stress with a fresh seed per run, benchmark in the job summary |

## Architecture

```mermaid
flowchart LR
    subgraph lib["include/algo (header-only)"]
        G[graph: BFS, Dijkstra, Kruskal, Kahn, Tarjan]
        D[dp: knapsack, LIS, edit distance]
        S[ds: segment tree, Fenwick, DSU]
        T[strings: KMP, Z-function]
        M[math: linear sieve, modpow, binomials]
    end
    P[problems/NN-name/main.cpp<br/>reads stdin, writes stdout] --> lib
    SM[samples/*.in / *.out] --> RS[cmake/RunSample.cmake<br/>diff output]
    P --> RS
    ST[tests/stress/*.cpp<br/>fast vs brute force<br/>random small inputs] --> lib
    B[bench/bench.cpp<br/>contest-size inputs] --> lib
    RS --> CT[CTest]
    ST --> CT
    CT --> CI[GitHub Actions<br/>gcc + clang, ASan/UBSan]
```

## Contents

| # | Problem | Technique | Complexity |
|---|---|---|---|
| 01 | [Warehouse Robot](problems/01-warehouse-robot/statement.md) | BFS on a grid | O(R·C) |
| 02 | [Delivery Routes](problems/02-delivery-routes/statement.md) | Dijkstra (binary heap) | O((V+E) log V) |
| 03 | [Campus Fiber](problems/03-campus-fiber/statement.md) | Kruskal MST + DSU | O(E log E) |
| 04 | [Course Plan](problems/04-course-plan/statement.md) | Topological sort (lexicographically smallest) | O((V+E) log V) |
| 05 | [One-Way City](problems/05-one-way-city/statement.md) | Tarjan SCC (iterative) | O(V+E) |
| 06 | [Robot Parts](problems/06-robot-parts/statement.md) | 0/1 knapsack | O(N·W) |
| 07 | [Rising Signal](problems/07-rising-signal/statement.md) | LIS (patience sorting) | O(N log N) |
| 08 | [Typo Fixer](problems/08-typo-fixer/statement.md) | Edit distance, two rows | O(\|a\|·\|b\|) |
| 09 | [Battery Monitor](problems/09-battery-monitor/statement.md) | Segment tree (range min) | O(log N) / op |
| 10 | [Energy Meter](problems/10-energy-meter/statement.md) | Fenwick tree | O(log N) / op |
| 11 | [Radio Network](problems/11-radio-network/statement.md) | DSU | O(α(N)) / op |
| 12 | [Log Scanner](problems/12-log-scanner/statement.md) | KMP | O(\|T\|+\|P\|) |
| 13 | [LED Pattern](problems/13-led-pattern/statement.md) | Z-function, smallest period | O(\|S\|) |
| 14 | [Prime Counter](problems/14-prime-counter/statement.md) | Linear sieve + prefix sums | O(n) + O(1) / query |
| 15 | [Big Power](problems/15-big-power/statement.md) | Binary exponentiation, 128-bit mulmod | O(log b) |
| 16 | [Team Picker](problems/16-team-picker/statement.md) | Factorials + Fermat inverse | O(n) + O(1) / query |

All statements, stories and samples are original.

Design notes:
- **Iterative Tarjan** keeps an explicit call stack, so a 200 000-vertex path does not overflow the
  native stack (covered by a test).
- **Segment tree** is generic over `(T, Op)` and keeps left/right order, so it also works for
  non-commutative operations (a string-concatenation test checks this).
- **Fenwick** has an O(n) constructor in addition to incremental `add`; both are tested against each other.
- **mulmod** uses `unsigned __int128`, so `modpow` is correct for any 64-bit modulus.

## Stack

C++17 · CMake ≥ 3.16 · CTest · Ninja · GCC 13 / Clang · ASan + UBSan · GitHub Actions

## Build and run

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure

# solve a problem by hand
./build/p02-delivery-routes < problems/02-delivery-routes/samples/1.in

# sanitizers (what CI runs in the "sanitizers" jobs)
CXX=clang++ cmake -S . -B build-asan -G Ninja -DCMAKE_BUILD_TYPE=Debug -DALGO_SANITIZE=ON
cmake --build build-asan && ctest --test-dir build-asan --output-on-failure

# more random cases / reproduce a failure
STRESS_ITERS=3000 STRESS_SEED=123 ./build/stress_graph

# benchmarks
./build/bench
```

## Tests

- **Samples** (`ctest -L sample`): 23 input/output pairs; `cmake/RunSample.cmake` runs the binary and
  compares output ignoring trailing whitespace.
- **Stress** (`ctest -L stress`): each check generates small random inputs and compares with a slow,
  obviously-correct reference:

| Suite | Fast implementation | Reference |
|---|---|---|
| graph | BFS, grid BFS, Dijkstra, Kruskal, toposort, Tarjan | Bellman-Ford, graph BFS, subset enumeration, all permutations, Floyd-Warshall closure |
| dp | knapsack, LIS (strict / non-strict), edit distance | subset enumeration, exponential recursion |
| ds | segment tree (min + non-commutative), Fenwick, DSU | naive arrays, BFS connectivity |
| strings | prefix function, KMP, Z-function, period | naive O(n²) comparisons, `std::string::find` |
| math | sieve, factorization, modpow, inverse, binomial | trial division, repeated multiplication, Pascal's triangle |

The seed is fixed by default (`STRESS_SEED=20261223`) so failures are reproducible; CI also runs
3000 iterations with a different seed on every run.

## Results

Local run: 28/28 CTest tests passed in Release (GCC 13) and in Debug with ASan+UBSan (Clang 18);
`STRESS_ITERS=3000` also passes. Benchmark (Release, `-O3`, one core of an Intel Xeon @ 2.30 GHz):

| Algorithm                  | Input                  | Time (ms) |
|----------------------------|------------------------|-----------|
| Dijkstra                   | V=200000 E=1000000     |     309.9 |
| Kruskal MST                | V=200000 E=1000000     |      99.2 |
| Topological sort (lex)     | V=500000 E=1000000     |     200.9 |
| Tarjan SCC                 | V=500000 E=1000000     |     358.4 |
| 0/1 knapsack               | N=1000 W=100000        |      52.7 |
| LIS                        | N=1000000              |      52.1 |
| Edit distance              | 5000 x 5000            |      36.3 |
| Segment tree (min)         | N=1000000 Q=1000000    |     204.2 |
| Fenwick tree               | N=1000000 Q=1000000    |      45.6 |
| DSU                        | N=1000000 ops=1000000  |      38.5 |
| KMP search                 | T=10000000 P=8         |      51.5 |
| Z-function                 | S=10000000             |      68.4 |
| Linear sieve               | n=10000000             |      61.1 |
| Binomial precompute        | n=1000000              |      14.2 |

Everything fits comfortably inside the usual 1–2 s contest limits at the largest stated constraints.

## Structure

```
include/algo/{graph,dp,ds,strings,math}/   header-only implementations (complexity in each header)
problems/NN-name/                          statement.md, main.cpp, samples/*.in|*.out
tests/stress/                              randomized fast-vs-brute suites + tiny harness
bench/bench.cpp                            benchmark (Markdown table output)
cmake/RunSample.cmake                      sample runner used by CTest
.github/workflows/ci.yml                   CI pipeline
```

## Adding a problem

Create `problems/17-name/main.cpp`, `statement.md` and `samples/1.in` + `samples/1.out`.
CMake picks up the folder automatically and registers one test per sample.

---

### Resumo (PT-BR)

Biblioteca header-only em C++17 com algoritmos clássicos de maratona de programação (grafos, DP,
estruturas de dados, strings e matemática) e 16 problemas com enunciados próprios. Cada algoritmo
é validado por testes de estresse aleatórios contra força bruta, com sanitizers (ASan/UBSan) em
GCC e Clang no CI e benchmarks com entradas do tamanho de competição.

## License

[MIT](LICENSE) © 2026 Kauan Victor Marques
