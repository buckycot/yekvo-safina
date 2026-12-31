# Chapter 4 Exercises: Registers, Stack, ABI and Calls

### Concept 1: ISA, ABI, or platform
* **ISA:** `addi`, jump/branch instructions.
* **ABI:** `a0` argument/return convention, `ra` link register, saving/restoring callee-saved registers.
* **Platform:** stack placement/memory layout (linker/startup contract).

### Concept 2: Three values, two live after a call
* Preserve only the two values still live after the call (in saved registers or stack); a dead value needs no preservation.

### Concept 3: Leaf versus non-leaf frames (observed in dumps)
* `helper_broken`: leaf, no frame.
* `helper_fixed`: leaf, 16 B frame (preserves `s1`).
* `main`: non-leaf, 16 B frame.
* `triple` (`-O0`): leaf, 32 B frame.

### Engineering 1: ABI bug hidden by a correct result
| Run | `s1` before | `s1` after | `abi_out` |
|---|---|---|---|
| `abi_broken` | `0x0` | `0xdead` | `42` |
| `abi_fixed` | `0x0` | `0x0` | `42` |

Both return `42`; only register inspection (`gdb_abi_broken.txt` vs. `gdb_abi_fixed.txt`) exposes the violation.

### Engineering 2: Stack bound for the call path
* `main` (16 B) + `helper_add1` (16 B) = 32 B; with 32 B margin = 64 B (`start.S` reserves 1024 B).
* Valid only for this build/flags without recursion, interrupts, or function pointers (`MODEL`).

### Build 4: C calls an assembly helper
* `helper_add1`: `x + 1` (`a0` input/output, `s1` scratch). Fault clobbers `s1`; repair saves/restores `s1` at `0(sp)` (`MODEL`).

## Additions
_Added after the lab runs; not a pre-run prediction._

### Concept 1: why mixing layers causes errors
The fix is searched in the wrong place. A clobbered saved register is an ABI violation even though every instruction executed exactly as the ISA defines.

### Concept 2: why not save every register
Only values needed after the call must survive. Saving everything costs stack space and instructions, and the dead value has no later reader.

### Concept 3: stack frames from the artifact (higher address at top)
```
main (16 B)            helper_fixed (16 B)
sp+12  ra              sp+12  unused
sp+8   s0              sp+8   unused
sp+4   unused          sp+4   unused
sp+0   unused          sp+0   saved s1
```
Source: `abi_fixed.dump`. `helper_broken` is a leaf with no frame.

### Engineering 1: expected first divergence (by ABI rule)
`s1` after the helper returns differs from `s1` before the call, while the return value is still 42.

### Build 4: frame requirement
The helper calls nothing, so `ra` need not be saved. It needs a frame only because it uses callee-saved `s1`; using a temporary register such as `t0` would need none.
