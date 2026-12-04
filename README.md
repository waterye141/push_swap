*This project has been created as part of the 42 curriculum by aboughad, albaz*

# Push_Swap - Sort two stacks with a limited set of instructions

## Description

In this project we were required to work on sorting two stacks using a limited set of instructions, that posed quite a challenge because
you can't just apply classcial sorting algorithms here and move on, because the project challenges you into a constrained stack-like data structure
and the *Push_Swap Language*. The key detail we have personally looked into is that these push swap operations simulate an approximation of how can we 
calculate the cost of real world hardware operations and we have learned more about algorithmic complexity.

### Allowed operations

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the top two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both up (first becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both down (last becomes first) |

### Goal of the project

The point is to experience **algorithmic complexity in a concrete way**: the same input can cost a few dozen or several thousand operations depending on the strategy. The binary therefore embeds **four strategies** and selects one at runtime:

| Strategy | Flag | Complexity (in Push_swap operations) |
|----------|------|--------------------------------------|
| Simple | `--simple` | O(n²) |
| Medium | `--medium` | O(n√n) |
| Complex | `--complex` | O(n log n) |
| Adaptive (default) | `--adaptive` | Chooses one of the above based on measured disorder |

> **Note on the complexity model.** Every complexity class in this document is measured in **number of Push_swap operations generated**, not in the CPU time of a classical array-based algorithm.

---

## Instructions

### Compilation

```bash
make          # builds ./push_swap
make bonus    # builds ./checker (bonus)
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

The project is compiled with `-Wall -Wextra -Werror` and the Makefile does not relink.

### Execution

```bash
./push_swap [strategy] [--bench] <int> <int> <int> ...
```

- `strategy` is optional: `--simple`, `--medium`, `--complex` or `--adaptive` (default).
- `--bench` is optional: it prints metrics on **stderr** after sorting (the operations remain on `stdout`).
- With no integer argument, the program prints nothing and returns the prompt.
- On error (non-integer, out-of-range value, duplicate, ...), it prints `Error\n` on **stderr**.
- Out implementation can also handle flags at the tail of command.

### Usage examples

```bash
# Default (adaptive) strategy
$> ./push_swap 2 1 3 6 5 8

# Force a strategy and count the operations
$> ./push_swap --simple 5 4 3 2 1 | wc -l

# Verify with a checker
$> ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK

# Benchmark mode: metrics go to a file, operations go to the checker
$> ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
$> ./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
OK
$> cat bench.txt
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 7997
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0

# Error management
$> ./push_swap --adaptive 0 one 2 3
Error
$> ./push_swap --simple 3 2 3
Error
```

### Benchmark mode output

`--bench` prints, on `stderr`:

1. the computed **disorder** (percentage, two decimals),
2. the **strategy name** and its **theoretical complexity class**,
3. the **total number of operations**,
4. the **count of each operation** (`sa sb ss pa pb ra rb rr rra rrb rrr`).

---

## Algorithms

All strategies work on the same internal representation: before sorting, values are **normalized to ranks** `0 … n-1` (index in the sorted order). This keeps comparisons trivial and makes bit-based and range-based strategies possible regardless of the original values (negatives included).

### Disorder metric

Disorder is measured **before any move**, as the ratio of inversions to total pairs:

- `0` → already sorted, `1` → sorted in reverse order.
- Computation is O(n²) CPU time, O(1) extra space. It does not generate any Push_swap operation, so it does not affect the operation count.

### 1. Simple — O(n²) : `Selection style sorting`

**Principle.** `Repeatedly find the minimum of stack a, bring it to the top using the shortest of ra/rra, push it to b with pb. Once a is empty, push everything back with pa.`

**Why it is O(n²) in operations.** Each of the n extractions needs at most ⌊n/2⌋ rotations (shortest direction) plus one `pb`, then n `pa` at the end:

```
ops ≤ n · (n/2 + 1) + n = O(n²)
```

**Why we kept it.** It is easy to reason about, deterministic, and efficient on very small inputs (2–5 elements) where the overhead of the other strategies is not worth it.

### 2. Medium — O(n√n) : `Chunk-based sorting`

**Principle.** `TODO (albaz): Explain the principle of chunk sort after you explain in depth to me`

1. Split ranks into `k ≈ √n` chunks of consecutive ranks.
2. Push to `b` chunk by chunk (smallest chunk first). Inside a chunk, elements of the lower half are rotated toward the bottom of `b`, so `b` stays *roughly* ordered.
3. Rebuild `a` by repeatedly bringing the **largest** remaining rank of `b` to the top (shortest of `rb`/`rrb`) and pushing it with `pa`.

`TODO: Add explanation about the √n/2 optimization`

**Why it is O(n√n) in operations.**

- Phase 1: each element is pushed once; finding the next element belonging to the current chunk costs at most O(√n) rotations amortized, giving O(n√n).
- Phase 2: because `b` is roughly ordered by chunk, the next maximum is never farther than O(√n) positions from an end of `b`, so each of the n extractions costs O(√n) rotations → O(n√n).

### 3. Complex — O(n log n) : `Three Way Quicksort`


**Why we chose it.** The number of operations is nearly independent of the input order (stable, predictable), which makes it a safe choice for highly disordered stacks.

### 4. Adaptive (default) — selects a method from the measured disorder

The subject fixes the regimes; this is what we run in each one.

| Disorder | Required class | Method used | Why |
|----------|----------------|-------------|-----|
| `< 0.2` | O(n²) | `Selection Style Sort` | `[TODO: rationale]` |
| `0.2 ≤ d < 0.5` | O(n√n) | `Chunk-based sorting` | `[TODO: rationale]` |
| `≥ 0.5` | O(n log n) | `Three Way Quicksort` | `[TODO: rationale]` |

**Rationale for the thresholds.** The values `0.2` and `0.5` come from the subject. `[TODO: explain what you observed — e.g. at which disorder level each method started to win in our measurements, and what happens right at the boundaries.]`

**Complexity argument.**

- *Time (in operations):* the adaptive strategy runs exactly one of the three methods above, so its cost is bounded by the bound of the selected method: O(n²) for `d < 0.2`, O(n√n) for `0.2 ≤ d < 0.5`, O(n log n) for `d ≥ 0.5`.
- *Space:* O(n) in all regimes (stacks + rank table); the disorder computation uses O(1) extra space.

**Forced strategies.** `--simple`, `--medium` and `--complex` bypass the selection and work for any input size or disorder.

---

## Data Structure

`TODO: Talk more about the data structure`

---

## Performance

Measured with the provided checker, averaged over `[TODO: N]` random runs.

| Input | Strategy | Avg. ops | Min | Max | Target |
|-------|----------|----------|-----|-----|--------|
| 100 random | simple | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 100 random | medium | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 100 random | complex | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 100 random | **adaptive** | `[TODO]` | `[TODO]` | `[TODO]` | < 700 (excellent) |
| 500 random | simple | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 500 random | medium | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 500 random | complex | `[TODO]` | `[TODO]` | `[TODO]` | – |
| 500 random | **adaptive** | `[TODO]` | `[TODO]` | `[TODO]` | < 5500 (excellent) |

Subject thresholds for reference:

| Size | Pass | Good | Excellent |
|------|------|------|-----------|
| 100 | < 2000 | < 1500 | < 700 |
| 500 | < 12000 | < 8000 | < 5500 |

---

## Testing

```bash
# Random inputs, verify with the checker
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' '); ./push_swap $ARG | ./checker_linux $ARG

# Operation count
./push_swap $ARG | wc -l

# Memory leaks / invalid accesses
valgrind --leak-check=full ./push_swap $ARG > /dev/null
```

Edge cases we tested: no argument, a single value, already sorted input, reverse-sorted input, negative values, `INT_MIN` / `INT_MAX`, values outside the integer range, duplicates, non-numeric arguments, empty-string arguments, and every strategy flag on each of those. `[TODO: adjust to what you really tested.]`

---

## Team contributions

TODO: Each one should write about their contributions 

Both learners reviewed all the code and can explain any part of it. `[TODO: add anything about how you split and reviewed the work.]`

---

### Coding style && Team organization

`TODO: Talk more about the coding style we followed and enforced on ourselves`

## Resources

### References

- [Sorting algorithm — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Stack (abstract data type) — Wikipedia](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- `[TODO: add the articles, tutorials and visualizers you actually used.]`

### Use of AI

AI tools were used for:

- **Testing algorithms:** simulating various sorting algorithms to see which one is more effecient for each complexity class.
- **Understanding concepts:** explaining the inversion-based disorder metric and the intuition behind chunk and radix strategies.
- **Test ideas:** brainstorming edge cases and writing a shell script to generate random inputs and run the checker.
- **README:** proofreading and structuring this document.

AI was **not** used to write the core algorithms. All generated suggestions were reviewed, tested and discussed between both learners, and we can explain every part of the code.
