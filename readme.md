# micrm

micrm stands for massive inefficient cpu running minecraft. its the sequel to the 8-bit cpu, and the whole goal is to build something capable of running a dumbed-down version of minecraft.

its being built both as a custom cpu architecture (hardware-style logic in turing complete) and as a cycle-by-cycle simulator in c.

---

## quick specs

| feature | spec |
| --- | --- |
| data width | 16-bit |
| integer register file | 32 x 16-bit (`register_file_A`) |
| floating-point register file | 32 x 16-bit (`register_file_B`) |
| float format | ieee 754 binary16 (fp16) |
| data cache | 64 x 16-bit direct-mapped (128 bytes) |
| instruction cache | 64 x 25-bit direct-mapped |
| branch prediction | 4-bit branch predictor |
| rom addressing | up to 32-bit addressable rom |
| pc / sp / ir | 32-bit |
| pipeline | 4 stages (`fetch`, `decode`, `execute`, `write back`) |
| i/o ports | 16 x 16-bit in, 16 x 16-bit out |

---

## massive upgrades over the 8-bit cpu

### 1. 16-bit data path and dual 32-register files
- bumped the cpu from 8-bit up to 16-bit data
- expanded the integer register file (`register_file_A`) to 32 x 16-bit registers
- added a separate 32 x 16-bit register file (`register_file_B`) for floating-point ops and conversions
- each register in the c simulator is a 2-byte `union` (`uint16_t u`, `int16_t s`, `_Float16 f`), so registers only store raw bits and the instruction decides how to read them

### 2. 16-bit floating-point unit (fpu / falu)
- ieee 754 binary16 (`fp16`) format: 1 sign bit, 5 exponent bits (bias 15), 10 fraction bits
- supports `FADD`, `FSUB`, `FMUL`, `FDIV`, plus `FLSH` (x2) and `FRSH` (/2) scaling ops
- all four conversions (`FTI`, `ITF`, `FTUI`, `UITF`) operate directly inside `register_file_B` instead of moving across register files
- tracks falu flags inside the shared 16-bit `alu_flag_register`: `Z`, `NE`, `OF`, `UF`, `DZ`, `IV`, and `NX` (leaves the integer carry flag untouched)

### 3. hardware integer and floating-point multipliers
- includes both an integer multiplier (`MUL`) and a floating-point multiplier (`FMUL`), along with `DIV` and `FDIV`
- non-pipelined variable-latency execution units driven by countdown timers:
  - `ADD`, `SUB`, `FADD`, `FSUB`: 3 cycles
  - `AND`, `OR`, `XOR`, `LSH`, `RSH`, `FLSH`, `FRSH`, `FTI`, `ITF`, `FTUI`, `UITF`: 2 cycles
  - `MUL`, `DIV`, `FMUL`, `FDIV`: 10 cycles

### 4. direct-mapped data and instruction caches
- **64 x 16-bit data cache** (`data_cache[64]`, 128 bytes of data) — direct-mapped, 1 word per line, write-through, no-write-allocate with tags and valid bits (no dirty bits or lru complexity)
- **64 x 25-bit instruction memory cache** — direct-mapped cache sitting in front of instruction memory so fetches dont hit slow external rom every cycle
- main ram lives outside the cpu and communicates over the external memory/i/o boundary instead of sitting inside the cpu struct

### 5. 4-bit branch prediction
- adds a 4-bit branch predictor to cut down on stalls during loops and conditional branches (`JMP`, `BRH`)

### 6. up to 32-bit addressable rom support
- `program_counter`, `stack_pointer`, and `instruction_register` are all 32 bits wide
- supports up to 32-bit addressable roms so bigger programs and data tables actually have room to fit

### 7. 4-stage pipeline
- splits execution into 4 stages:
  1. **fetch** — pull the next instruction from the instruction cache / rom
  2. **decode** — unpack opcode, register indices, and control signals
  3. **execute** — run through the alu, falu, or memory/i/o interface
  4. **write back** — commit results and flags back to the register file
- *(in the c simulator, pipelining comes after all standalone modules are built and tested)*

---

## i/o and instruction set

- **i/o ports:** 16 x 16-bit input registers (`read_io_ports[16]`) and 16 x 16-bit output registers (`write_io_ports[16]`) using `IN`, `OUT`, and `IOST` for status polling
- **integer flags:** `Z`, `C`, `NE`, `DZ` (plus `V` planned for signed overflow)
- **instructions:** `ADD`, `SUB`, `AND`, `OR`, `XOR`, `MUL`, `DIV`, `LSH`, `RSH`, `FADD`, `FSUB`, `FMUL`, `FDIV`, `FLSH`, `FRSH`, `FTI`, `ITF`, `FTUI`, `UITF`, `JMP`, `BRH`, `PSH`, `PSHI`, `PSHF`, `PULI`, `PULF`, `RET`, `HLT`, `IN`, `OUT`, `IOST`, `INS`, `DES`

---

## c simulator files

- `cpu.h` — main `CPU` struct and state
- `register_file.h` — `Register` 16-bit union (`u`, `s`, `f`)
- `instructions.h` — `INSTRUCTIONS` and `FLAGS` enums
- `alu.h` / `alu.c` — integer alu and cycle countdown
- `falu.h` / `falu.c` — fp16 falu, conversions, and float flags
- *(still to add: cache controller, external ram, i/o handshake, control unit, and pipeline)*

---

## architecture diagram (still in progress)

![architecture diagram](./assests/schematic.png)
