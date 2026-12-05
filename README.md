*This project has been created as part of the 42 curriculum by aboughad, albaz*

# Push_Swap - Sort two stacks with a limited set of instructions

## Description

In this project we were required to work on sorting two stacks using a limited set of instructions, that posed quite a challenge because
you can't just apply classcial sorting algorithms here and move on, because the project challenges you into a constrained stack-like data structure
and the *Push_Swap Language*. The key detail we have personally looked into is that these push swap operations simulate an approximation of how can we 
calculate the cost of real world hardware operations thus we have learned more about algorithmic complexity in a more simple yet effective way.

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

All strategies work on the same internal representation: before sorting, values are **normalized to ranks** `0 … n-1` (index in the sorted order using Radix and counting sort). This keeps comparisons trivial and makes bit-based and range-based strategies possible regardless of the original values (negatives included).

### Disorder metric

Disorder is measured **before any move**, as the ratio of inversions to total pairs:

- `0` → already sorted, `1` → sorted in reverse order.
- Computation is O(n²) CPU time.

### 1. Simple — O(n²) : `Selection style sorting`

### 1. Simple — O(n²) : Selection style sorting
**Principle:** Repeatedly find the minimum of stack A, bring it to the top using the shortest of `ra`/`rra`, push it to B with `pb`. Once A is empty, push everything back with `pa`.

**Why it is O(n²) in operations:** Each of the n extractions needs at most ⌊n/2⌋ rotations (shortest direction) plus one `pb`, then n `pa` at the end: `ops ≤ n · (n/2 + 1) + n = O(n²)`.

**Why we kept it:** It is easy to reason about, deterministic, and efficient on very small inputs (2–5 elements) where the overhead of the other strategies is not worth it.


### 2. Medium — O(n√n) : Chunk-based sorting

**Principle:** 

1. Split the normalized ranks into `k` chunks of consecutive ranges.
2. Push to `b` chunk by chunk (smallest chunk first). Inside a chunk, elements of the lower half are rotated toward the bottom of `b` (`rb`), so `b` stays roughly ordered in descending chunks.
3. Rebuild `a` by repeatedly finding the cheapest element in `b` to push back. The algorithm calculates the shortest combination of rotations (including combined `rr`/`rrr`) to bring the target position in `a` and the target element in `b` to the top, then pushes (`pa`).
4. Finally, align the minimum element to the top of `a`.

**The √n/2 optimization:** 

Theoretically, using exactly `k = √n` chunks minimizes the mathematical sum of push and pull operations. However, in practice, the constant factors of the operations differ (e.g., scanning A during the push phase vs. calculating costs during the pull phase). By setting `k ≈ √n / 2`, we reduce the number of chunks, which increases the chunk size. This empirically yields a better balance for the 42 evaluator's test cases, reducing the total number of rotations by minimizing the overhead of the pull-back cost calculations and leveraging combined rotations more effectively.

**Why it is O(n√n) in operations.**

- Phase 1: each element is pushed once; finding the next element belonging to the current chunk costs at most O(√n) rotations amortized, giving O(n√n).
- Phase 2: because `b` is roughly ordered by chunk, the next maximum is never farther than O(√n) positions from an end of `b`, so each of the n extractions costs O(√n) rotations → O(n√n).

### 3. Complex — O(n log n) : `Three Way Quicksort`

**Principle:** Split the stacks into three partitions (MAX, MID, MIN), and then use recursion until each partition is sorted (Base case: a partition that is empty or has one elemenent is considered sorted)

1. Split the two stack into four locations leverage the fact that we can take a peek at the tail of the stack (TOP_A, BOTTOM_A, TOP_B, BOTTOM_B).
2. Start at TOP_A where all numbers are located and then put each number to the partition it belongs to by mutating the stacks (e.g. MID.lo == 33 and the current number I am looking at is 35, we move the number to the location of the MID partition)
3. Once all numbers are divided on their respective partition, we start by sorting the MAX partition to ensure that it will be put first into stack A. And then we do the same for the rest of the partitions using recursion.
4. Once the partition size is 0 or 1, we push the number to TOP_A assuming the rest of the recursion calls have put the numbers in order.

**Note:** The partitioning is only logical and does not create new stacks, it only moves nodes according to the requirement put by the partitioning. 

**Why we chose it.** The number of operations is nearly independent of the input order (stable, predictable), which makes it a safe choice for highly disordered stacks.

### 4. Adaptive (default) — selects a method from the measured disorder

The subject fixes the regimes; this is what we run in each one.

| Disorder | Required class | Method used | Why |
|----------|----------------|-------------|-----|
| `< 0.2` | O(n²) | Selection Style Sort | Pushing the minimum first leaves the largest on top of b, so the final pas rebuild a in order with no extra work. |
| `0.2 ≤ d < 0.5` | O(n√n) | Chunk-based sorting | It avoids the O(n²) of selection sort without the recursion and bookkeeping of a full divide-and-conquer sort. The only tuning parameter is the chunk count, so it's easy to experiment with and explain. |
| `≥ 0.5` | O(n log n) | Three Way Quicksort | Predictable operations independent of input size through the use of recursion |

**Rationale for the thresholds.** The values `0.2` and `0.5` come from the subject. We have noticed that the complex algorithm performs worse or on par with the simple algorithmat small number or at a low disorder, the real benefits of quicksort for example appears when the half of the stack is unsorted, that means that quicksort theoritically will have to sort 50%+ of the input size compared to 20%. So the disorder and input play a key role in the effeciency of a said algorithm. A simple selection sort is more effective than Radix sort in smaller number for example even if its upper bound is O(n²).

**Complexity argument.**

- *Time (in operations):* the adaptive strategy runs exactly one of the three methods above, so its cost is bounded by the bound of the selected method: O(n²) for `d < 0.2`, O(n√n) for `0.2 ≤ d < 0.5`, O(n log n) for `d ≥ 0.5`.
- *Space:* O(n) in all regimes (stacks + rank table); the disorder computation uses O(1) extra space.

**Forced strategies.** `--simple`, `--medium` and `--complex` bypass the selection and work for any input size or disorder.

---

## Data Structure

When we usually think of a stack, the first thing that comes out to mind is using an array or a singly linked list where you insert the new element as the new head, but since we can look into the last element and rotate to become the head, that is more like a stack-like data structure than an actual stack. Given this flexibility we thought that using a doubly circular linked list would be a really great choice for this purpose because `rra` is one assignement away, instead of having to store the tail pointer seperately and update it each time the tail changes, we can safely assume that `head->prev` is always going to be the tail of the stack and only think about the head, that accurately resembles how we would think about a stack but with the twist of push_swap it becomes much more convinient when its a circular data structure.

---

## Performance

Measured with the provided checker, averaged over `100` random runs using `shuf`.

| Input | Strategy | Avg. ops | Min | Max |
|-------|----------|----------|-----|-----|
| 100 random | simple | `1426` | `1315` | `1538` |
| 100 random | medium | `678` | `639` | `718` |
| 100 random | complex | `748` | `746` | `749` |
| 100 random | **adaptive** | `701` | `655` | `748` |
| 500 random | simple | `32426` | `31314` | `32560` |
| 500 random | medium | `5417` | `5249` | `5585` |
| 500 random | complex | `4888` | `4887` | `4890` |
| 100 random | **adaptive** | `5140` | `4890` | `5502` |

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

Edge cases we tested: no argument, a single value, already sorted input, reverse-sorted input, negative values, `INT_MIN` / `INT_MAX`, values outside the integer range, duplicates, non-numeric arguments, empty-string arguments, and every strategy flag on each of those. 

---

## Team contributions

`aboughad`'s contribution:
- Testing effective sorting strategies using Python to simulate the same constraints enforced by the subject to choose effecient algorithms based on real data.
- Duplicate integer checking and validation implementation.
- Disorder calculation
- Implementing the data structure and stack operations.
- Implementing the complex and adaptive sorting strategy. 
- Merging all four strategies.
- Testing edge cases.
- Implementing the checker program.

`albaz` 's contribution:
- Implementing the input parser.
- Implementing the simple sorting strategy.
- Implementing the medium sorting strategy.
- Testing edge cases and validating algorithm behavior.
- Resolving merge conflicts during integration.
- Identifying and fixing norm-related issues to ensure compliance with 42's coding standards.

---

## Bonus: the `checker` program
 
`checker` verifies that a list of operations actually sorts a given stack. It is built with `make bonus` and the bonus code lives in `*_bonus.{c,h}` files.
 
```bash
./checker <int> <int> <int> ...
```
 
### How it works
 
1. **Parsing.** The arguments are parsed and validated with the same functions as `push_swap`, and the first argument is the top of stack `a`. With no argument, the program stops and prints nothing.
2. **Reading.** Operations are read from `stdin` with `get_next_line`, one instruction per line (`\n`-terminated).
3. **Execution.** Each instruction is **executed immediately** on the stacks, using the same operation functions as `push_swap` (`sa`, `pb`, `rra`, ...). The subject describes reading all instructions first and then executing them, but we do not store them: since the only output is the final verdict, the observable behavior is the same and we avoid allocating a list of instructions.
4. **Verdict.** At end of input, `ft_machine_is_sorted` checks that stack `a` is sorted in ascending order **and** stack `b` is empty.
   - `OK\n` on `stdout` if both conditions hold,
   - `KO\n` on `stdout` otherwise.
5. **Errors.** `Error\n` is printed on `stderr` for non-integer arguments, values outside the integer range, duplicates, or an unknown / badly formatted instruction. Nothing else is printed before `Error`, so an invalid instruction found after valid ones still yields only `Error`, with all memory freed.
 
### Reusing the push_swap code
 
The stack structure and the operation functions are shared between both programs, so the checker validates the exact same implementation that generates the moves. The checker binary is compiled from _bonus.c files.

### Examples
 
```bash
$> ./checker 3 2 1 0
rra
pb
sa
rra
pa
OK
$> ./checker 3 2 1 0
sa
rra
pb
KO
$> ./checker 3 2 one 0
Error
$> ./checker "" 1
Error
 
# Used together with push_swap
$> ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
OK
```
 
---

### Coding style && Team organization

We have agreed on strict rules when working on this project to guarantee a good organized output from both of us:

- A branch for each feature to minimize merge conflicts.
- Compile the code with `-fsanitize=adderss,undefined` to catch errors early on.
- The use of fixed width integer types `stdint` to ensure portability and code readability.
- The use of Google Sheets to track project's progress.
- Clear commits divided into categories to make it easy to explain what happened in the commit.

## Resources

### References

- [Big O CheatSheet](https://www.bigocheatsheet.com/) - Understand the difference between complexities of various algorithms.
- The Algorithm Design Manual by Steven S. Skiena.
- [Sorting algorithm — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Stack (abstract data type) — Wikipedia](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- [Push Swap Visualizer](https://push-swap-visualizer.netlify.app/) by `idouiri`.
- [GeeksForGeeks](https://www.geeksforgeeks.org/) - To understand various concepts and theory.

### Use of AI

AI tools were used for:

- **Testing algorithms:** simulating various sorting algorithms to see which one is more effecient for each complexity class.
- **Understanding concepts:** explaining the inversion-based disorder metric and the intuition behind chunk and radix strategies.
- **Test ideas:** brainstorming edge cases and writing a shell script to generate random inputs and run the checker.
- **README:** proofreading and structuring this README.

AI was **not** used to write the core algorithms. All generated suggestions were reviewed, tested and discussed between both learners, and we can explain every part of the code.

