# Crash Report: crash_example.c

## Description
- **Program:** crash_example.c, built with `-Wall -Wextra -Werror -pedantic -std=gnu89 -g`.
- **Crash:** a 4-byte write through a NULL pointer at line 32, `nums[0] = 42;`.
- **Signal:** SIGSEGV. Exit status 139 = 128 + 11 (signal 11).
- **Run on macOS (zsh):**
```text
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
zsh: segmentation fault  ./crash_example
139
```
- Lines 27-28 printed. Lines 34-37 never ran.
- Extra evidence on Ubuntu, run by my AI assistant on a copy of the unmodified source:
  - **Valgrind:** "Invalid write of size 4 at crash_example.c:32. Address 0x0 is not stack'd, malloc'd or (recently) free'd." Valgrind reports 1 allocation in total (4,096 bytes), not made by this program's code, because `malloc` on line 12 is never reached.
  - **gdb:** SIGSEGV at line 32, with `nums = 0x0` and `n = 0`.

## Memory map
```text
After line 30                          At line 32
STACK (main)                           STACK (main)
  n    = 0                               n    = 0
  nums = NULL ------> address 0          nums = NULL ------> address 0
HEAP                                   write of 4 bytes at address 0
  no program allocations                 -> page fault -> SIGSEGV
```

## Root cause
- Line 25 sets `n = 0`.
- Line 30 calls `allocate_numbers(0)`.
- Line 9 tests `n <= 0`, which is true, so line 10 returns NULL.
- `malloc` on line 12 is never reached, so no block is allocated.
- Line 30 stores the returned NULL in `nums`, a local variable in main's stack frame.
- Nothing checks `nums` before line 32.
- Line 32 writes through `nums`, which means a write to address 0.
- Underlying defect: the function reports failure by returning NULL, and the caller ignores it.

## Why the access is invalid
- **Memory object:** none. NULL points to no object.
- **Stack or heap:** the pointer `nums` lives on the stack. The write target is neither stack nor heap, because address 0 is not mapped. The heap is not involved.
- **Undefined behaviour category:** null pointer dereference. It is not an out-of-bounds access, a use-after-free or an uninitialised read, because line 24 sets `nums` to NULL and line 10 returns NULL on purpose.
- **Mechanism:** the CPU cannot translate address 0, raises a page fault, and the kernel sends SIGSEGV to the process. The segfault is the symptom. The bug is the unchecked NULL on line 32.
- **Not guaranteed:** C does not promise a crash. It is typical because the page at address 0 is unmapped on these systems.

## Cause chain
```text
n = 0 (line 25) -> n <= 0 true (line 9) -> return NULL (line 10)
-> nums = NULL (line 30) -> no check -> nums[0] = 42 (line 32)
-> write to address 0 -> page fault -> SIGSEGV
```
- Line 36 `free(nums)` is never reached. `free(NULL)` would be legal anyway.

## AI critique
- **Prompt used:** "This program segfaults. Without running it, list possible causes and possible fixes. Cite line numbers, and say whether stack or heap memory is involved." (Claude)

| AI claim | Verdict | Reason |
|---|---|---|
| NULL pointer dereference at line 32, via lines 25, 30, 9 and 10 | Correct | Matches my code trace, Valgrind (address 0x0) and gdb (`nums = 0x0`) |
| `nums` is on the stack, the heap is not involved | Correct | `malloc` is never called |
| `malloc` failure (line 14) is "possible in general" | Speculative here | Line 10 returns first, so line 14 cannot run in this program. It would cause the same crash in another run. |
| Uninitialised pointer, out-of-bounds loop, use-after-free and stack overflow are ruled out | Correct | Line 24 sets NULL, the loop never runs, nothing is freed before line 32, and there is no recursion |
| "The OS sends SIGSEGV" | Incomplete | It skips the page fault between the bad access and the signal. Added under "Mechanism". |
| Does not call the ignored NULL return the root defect | Incomplete | It names the dereference, but the missing check is the real flaw. Added under "Root cause". |
| Fix: check `nums` for NULL after line 30 | Correct | Handles the error path |
| Fix: change `n` to a positive number | Misleading as a fix | Hides the bug. A caller can still ignore a NULL return. |
| Fix: use `malloc(0)` | Risky | Its result is implementation-defined, and `nums[0]` would still be out of bounds |

- I found no factually wrong claim in this answer. The weaknesses are speculation, thin causal detail and weak fixes.

## Suggested fix (optional, not applied)
- After line 30, add `if (nums == NULL)`, print an error and return 1, before line 32.
- The code was not modified for this report.