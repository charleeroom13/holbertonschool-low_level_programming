# Valgrind Analysis

## Setup
- **Environment:** Ubuntu (GitHub Codespaces), Valgrind 3.22.0
- **Build:** make CFLAGS="-Wall -Wextra -pedantic -std=gnu89 -g" heap_example aliasing_example
- -Werror left out so the deliberate errors can be built. Source unchanged.
- **Run:** valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program

## Summary
| Issue | Program | Type | Line | Object |
|---|---|---|---|---|
| 1 | aliasing_example.c | use-after-free read | 42 | H1 |
| 2 | aliasing_example.c | use-after-free write | 44 | H1 |
| 3 | aliasing_example.c | use-after-free read | 45 | H1 |
| 4 | heap_example.c | leak due to lost ownership | 41 (from 69) | HAn |

| Program | In use at exit | Allocs / frees | Bytes allocated | Errors |
|---|---|---|---|---|
| aliasing_example | 0 bytes | 2 / 2 | 1,044 | 3 |
| heap_example | 6 bytes in 1 block | 5 / 4 | 1,066 | 1 |

## Issue 1: aliasing_example.c line 42
- **Valgrind:** Invalid read of size 4. Address 0x4a77488 is 8 bytes inside a block of size 20 free'd.
- **Type:** use-after-free (read)
- **Object:** H1, array of 5 ints (20 bytes).
- **Lifetime:** allocated line 12 (make_numbers, called from line 30), freed line 38.
- **Cause:** line 34 copies H1's address into b. Line 38 ends H1's lifetime, but b is not reassigned. Line 42 reads b[2] (8 bytes / 4 = index 2).
- **Memory map check:** matches Task 0, where a and b dangle after line 38. The value read was 22 here and 5 on my Mac run, so it cannot be relied on.

## Issue 2: aliasing_example.c line 44
- **Valgrind:** Invalid write of size 4. Address 0x4a7748c is 12 bytes inside a block of size 20 free'd.
- **Type:** use-after-free (write)
- **Object:** H1, array of 5 ints (20 bytes).
- **Lifetime:** allocated line 12 (called from line 30), freed line 38.
- **Cause:** line 44 stores 1234 in b[3] (12 bytes / 4 = index 3) after H1 died. The program no longer owns this memory, so the write could corrupt allocator data or a later allocation.
- **Memory map check:** matches Task 0, which marks line 44 as a use-after-free write. Index 3 is within 0-4, so the fault is lifetime, not bounds.

## Issue 3: aliasing_example.c line 45
- **Valgrind:** Invalid read of size 4. Address 0x4a7748c is 12 bytes inside a block of size 20 free'd.
- **Type:** use-after-free (read)
- **Object:** H1, array of 5 ints (20 bytes).
- **Lifetime:** allocated line 12 (called from line 30), freed line 38.
- **Cause:** line 45 reads b[3] through the dangling pointer b. Printing the 1234 written on line 44 does not make either access valid.
- **Memory map check:** matches Task 0. Same address as Issue 2, but a separate access.

## Issue 4: heap_example.c leak

```text
Before line 66
STACK           HEAP
main: alice --> HA struct (16 bytes), name --> HAn "Alice" (6 bytes)
      bob ----> HB struct (16 bytes), name --> HBn "Bob" (4 bytes)

After line 69
STACK           HEAP
main: alice --> HA FREED        HAn "Alice" still allocated, unreachable
      bob ----> HB FREED        HBn FREED
```

- **Valgrind:** 6 bytes in 1 blocks are definitely lost in loss record 1 of 1. Allocated by person_new (line 21), called from main (line 51).
- **Type:** memory leak due to lost ownership
- **Object:** HAn, the 6-byte copy of "Alice" including '\0'. It is owned through HA's name field.
- **Lifetime:** allocated line 21 (called from line 51), never freed.
- **Cause:** person_free_partial, called on line 69, frees only the struct on line 41. It never frees p->name first. This destroys the program's only path to HAn.
- **Memory map check:** Task 0 did not map this program, so the diagram above was checked against lines 51-69. HBn is freed on line 66 and HB on line 67. Valgrind's lines 21 and 51 show where HAn was allocated, not where it was lost.

## Other observations
- **Uninitialised memory:** none reported for either program.
- Line 40 of aliasing_example.c uses the value of freed pointer b. The compiler warned, but Valgrind reported nothing because no freed memory was read or written there.
- **heap_example:** the code allocates 4 blocks (42 bytes) and frees 3 (lines 66, 67, 41). The extra 1,024-byte allocation and free are most likely the printf output buffer.
- a and b on the stack are not leaks or errors by themselves. The errors come from using b after H1 was freed.

## AI Correction
- **Prompt used:** Pasted the project introduction with "Current project: AI Memory Visualizer + Valgrind Tracer" (Claude).
- **AI said:** "Memory leak: Heap block never freed"
- **Why incorrect:** It ignores whether any pointer to the block still exists. This makes it partially incorrect: too broad rather than completely wrong.
- **Correction:** Unfreed blocks differ: a definitely lost block has no pointer left, while a still reachable block has one. HAn is definitely lost, a leak due to lost ownership.
- **Evidence (lines):** Line 21 allocates HAn and stores its only pointer in `p->name`. Line 41, reached from line 69, frees the struct without freeing `p->name`. Valgrind reports "definitely lost: 6 bytes in 1 blocks" and "still reachable: 0 bytes in 0 blocks".

### Extra notes
- **Still reachable:** an unfreed block that a pointer still points to at exit, for example a global pointer. This program has none.
- **Treating all unfreed blocks the same can mislead:** a still reachable block can still be freed through its pointer, but a definitely lost one cannot.
- **Definitely lost:** no pointer to the block can be found, so the program cannot free it.