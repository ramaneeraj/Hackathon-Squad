# 🏆 Hackathon Squad — Maximum Weight Independent Set Solver

> A high-performance heuristic solution to the **Maximum Weight Independent Set (MWIS)** problem, built for competitive programming under a strict 5-minute execution window.

---

## 📌 Problem Summary

You're assembling the ultimate hackathon team from **N coders**, each with a skill rating. Certain pairs of coders have rivalries and **cannot be on the same team**. The goal is to select a **conflict-free subset** that **maximizes the total skill rating**.

This is a classic **NP-Hard** problem — exact solutions are computationally infeasible for large inputs. This solution uses **greedy initialization + time-bounded local search** to find the best possible answer within the time limit.

---

## 📥 Input Format

```
N M
S1 S2 ... SN
u1 v1
u2 v2
...
uM vM
```

| Parameter | Description |
|---|---|
| `N` | Number of coders (1 ≤ N ≤ 200,000) |
| `M` | Number of conflict pairs (0 ≤ M ≤ N*(N-1)/2) |
| `Si` | Skill rating of coder i (1 ≤ Si ≤ 1,000,000,000) |
| `u, v` | A mutual conflict between coder u and coder v |

---

## 📤 Output Format

```
<total skill score>
<space-separated sorted indices of selected coders>
```

---

## ⚙️ Algorithm

### Phase 1 — Greedy Initialization

Each coder is ranked by a **value-per-disruption heuristic**:

$$\text{score}(u) = \frac{S_u}{\deg(u) + 1}$$

Coders are sorted by this score and greedily added to the team — a coder joins only if none of their rivals are already on the team. This produces a strong, valid starting solution.

### Phase 2 — Time-Bounded Local Search (Hill Climbing)

For ~295 seconds, the algorithm repeatedly:

1. **Perturbs** — randomly removes 1–3 members from the current team, freeing their neighbors
2. **Repairs** — sweeps the heuristic-sorted list and greedily re-fills the team
3. **Evaluates** — keeps the new team if it scores higher; otherwise reverts

This is **iterative hill climbing with random restarts**, designed to escape local optima while always tracking the global best found.

---

## 📊 Complexity

| Phase | Complexity |
|---|---|
| Greedy sort | O(N log N) |
| Greedy build | O(N + M) |
| Per local search iteration | O(N + M) |
| Full run (T seconds) | O(T/t × (N + M)) |
| Space | O(N + M) |

---

## 🚀 Performance Tricks

- **`#pragma GCC optimize("O3,unroll-loops")`** — aggressive compiler optimization
- **`#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")`** — SIMD and bit-manipulation CPU instructions
- **`ios_base::sync_with_stdio(false)` + `cin.tie(NULL)`** — fast I/O
- **Swap-with-last removal** from vectors — O(1) team member eviction
- **Global arrays** instead of heap-allocated structures — cache-friendly and fast

---

## 🧠 Why This Works

The heuristic score `Skill / (Conflicts + 1)` prioritizes coders who contribute high value while blocking few others. The greedy build on this ordering consistently produces near-optimal independent sets. The local search then refines this by exploring the neighborhood of the current solution — kicking out a few members often unlocks higher-value coders that were previously blocked.

---

## 💡 Possible Extensions

- **Simulated Annealing** — accept worse states with probability e^(−ΔE/T) to escape deep local optima
- **Priority queue repair** — instead of a full O(N+M) sweep, maintain a heap of conflict-free candidates for faster iterations
- **Large kick restarts** — if stuck for X seconds, evict 10–20% of the team for a broader search
- **Multi-threaded search** — run independent hill climbers on different seeds in parallel

---

## 🗂️ File Structure

```
.
├── solution.cpp       # Main solution file
└── README.md          # This file
```

---

## 🏁 How to Compile & Run

```bash
g++ -O2 -o solution solution.cpp
./solution < input.txt
```

> Note: The `#pragma` directives already apply `O3` and AVX2 optimizations at compile time, so `-O2` is the minimum needed flag.

---

## 👤 Author

Built for the **Hackathon Squad** competitive programming challenge.  
Mentors: **Ritesh Raj Singh** — 8249541116