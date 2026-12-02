# Memory Maps

## Key
- S = stack frame, H = heap block.
- **Stack:** local variables live until their function or block ends.
- **Heap:** blocks live from malloc until free.
- Addresses come from one macOS run and change between runs.

## 1. stack_example.c

### Deepest point (depth 3, inside dump_frame)
```text
STACK (higher addresses at top)
S0  main
S1  walk_stack(0,3)   marker=0    0x16f41ad14
S2  walk_stack(1,3)   marker=10   0x16f41acd4
S3  walk_stack(2,3)   marker=20   0x16f41ac94
S4  walk_stack(3,3)   marker=30   0x16f41ac54
D   dump_frame        local_int=103, local_buf, p_local -> local_int
HEAP: this code never calls malloc
STATIC: string literals "enter" and "exit" (live for whole program)
```

### Steps
| Step | Lines | Event | Live frames afterwards |
|---|---|---|---|
| 1 | 32-34 | main starts | S0 |
| 2 | 35, 19-21 | call depth 0, marker = 0 | S0, S1 |
| 3 | 22, 3-10 | enter dump_frame("enter", 0) | S0, S1, D |
| 4 | 17 | dump_frame returns | S0, S1 |
| 5 | 25-26 | call depth 1, then lines 21-22 repeat | S0-S2 |
| 6 | 25-26 | call depth 2, then lines 21-22 repeat | S0-S3 |
| 7 | 25-26 | call depth 3, then lines 21-22 repeat | S0-S4 |
| 8 | 25 | 3 < 3 is false, recursion stops | S0-S4 |
| 9 | 28-30 | new dump_frame("exit", 3), then depth 3 returns | S0-S3 |
| 10 | 28-30 | same for depth 2 | S0-S2 |
| 11 | 28-30 | same for depth 1 | S0, S1 |
| 12 | 28-30 | same for depth 0 | S0 |
| 13 | 36 | main returns | none |

Each dump_frame call creates D, and line 17 destroys it before the next step.

### Variables and lifetimes
| Frame | Name | Value | Lives until |
|---|---|---|---|
| walk_stack | depth, max_depth | copies (0-3, 3) | return, line 30 |
| walk_stack | marker | depth * 10 | return, line 30 |
| dump_frame | label | address of "enter" or "exit" | return, line 17 |
| dump_frame | depth | copy | return, line 17 |
| dump_frame | local_int | 100 + depth | return, line 17 |
| dump_frame | local_buf[16] | [0] letter, [1] '\0', rest unknown | return, line 17 |
| dump_frame | p_local | address of local_int (alias) | return, line 17 |

### Same address does not mean same object
- In dump_frame("enter", 0), local_buf covers 0x16f41acc8 to 0x16f41acd7.
- marker for depth 1 is at 0x16f41acd4, inside that range.
- So the first dump_frame was dead and its stack space was reused.
- dump_frame("exit", 0) is a new frame; lines 5-10 set its values again.
- No pointer to a local outlives its function, so no dangling stack pointer.

## 2. aliasing_example.c

### Allocation (lines 12-17, inside make_numbers)
```text
STACK                              HEAP
main:         a=NULL b=NULL n=5
make_numbers: n=5 i  arr --------> H1 [0][11][22][33][44]  (20 bytes)
```

### Return and alias (lines 19, 30, 34)
```text
STACK                              HEAP
main:  a ------------------------> H1 [0][11][22][33][44]
       b ------------------------> (same H1)
make_numbers frame is gone; H1 survives
```

### After free (line 38)
```text
STACK                              HEAP
main:  a ------------------------> H1 FREED
       b ------------------------> H1 FREED
```

### Steps
| Line | Event | a | b | H1 | Owner | Verdict |
|---|---|---|---|---|---|---|
| 24-26 | initialise locals | NULL | NULL | none | none | OK |
| 12 | malloc | NULL | NULL | alive, values unknown | arr | OK |
| 16-17 | fill block | NULL | NULL | alive, filled | arr | OK |
| 19, 30 | return into a | H1 | NULL | alive | a | OK |
| 34 | b = a | H1 | H1 | alive | a (b is alias) | OK |
| 36 | read a[2], b[2] | H1 | H1 | alive | a | OK, both 22 |
| 38 | free(a) | dangling | dangling | dead | none | OK, freed once |
| 40 | use value of b | dangling | dangling | dead | none | undefined behaviour |
| 42 | read b[2] | dangling | dangling | dead | none | use-after-free read |
| 44 | write b[3] | dangling | dangling | dead | none | use-after-free write |
| 45 | read b[3] | dangling | dangling | dead | none | use-after-free read |
| 47 | main returns | gone | gone | dead | none | no leak, no double free |

- **Ownership:** arr passes responsibility to a. C does not enforce this.
- Indexes 2 and 3 are in range (0-4). The bug is lifetime, not bounds.
- My run printed b[2]=5 after free, not 22. The value cannot be relied on.
- Early returns (lines 10 and 14) were not taken in this run.

## 3. AI Correction
- **AI said:** "`b` unchanged after `free(a)`" so "b is dangling" (only b listed).
- **Why incomplete:** AI missed that a and b hold the same address, and that block was freed, so a is also dangling after free(a).
- **Correction:** After line 38, both a and b are dangling because both hold the address of a freed block. Dangling depends on what a pointer holds, not whether we use it (same address, dead block, neither reassigned).
- **Evidence (lines):** Line 30 stores H1's address in `a`. Line 34 copies the address held by `a` into `b`, so both point to H1. Line 38 frees H1. No line after 38 assigns to `a` or `b`, so both still hold the old address, and `b` is then used on lines 40, 42, 44 and 45.

### Extra notes
- free(a) ends the lifetime of heap block H1.
- free releases the block; the stack variables a and b still exist.
- Naming only b is misleading because it suggests a is still safe to use (any use of either pointer after free is unsafe).
- Right after line 38, a holds H1's old address (no longer valid). free gets a copy of the address, so it cannot reset a.
- Moving free(a) below line 45, then set a and b to NULL leaves no unsafe use and no stale address (use first, free once, then clear every alias).
- **Analogy:** copying the address written on a note is different from saying where the note is kept.