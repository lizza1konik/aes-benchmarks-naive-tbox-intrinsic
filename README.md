# AES-128 Benchmark on ARM (Naive, T-Box, NEON Intrinsics)

This project implements three versions of the AES-128 encryption algorithm and includes a benchmarking environment to compare their performance on ARM platforms (e.g., Apple Silicon).

The main objective of this project is **performance comparison**, including:
- a classical **naive AES implementation**,
- an optimized **T-box (T-table) implementation**,
- an **ARM NEON / AES intrinsics implementation** using `arm_neon.h`,
- measuring **acceleration gained** by each optimization technique.

------------------------------------------------------------

## Project Structure

Each encryption method is compiled as a separate executable. The implementation is selected using preprocessor macros.

### aes_naive.cpp
- Implements SubBytes, ShiftRows, MixColumns, AddRoundKey.
- Classic key expansion using rCon.
- Uses t_state (4×32-bit words) to store AES state.

### aes_tbox.cpp
- Uses T-tables (T0–T3) to merge SubBytes, ShiftRows, MixColumns.
- Faster than naive implementation.
- Uses the same key schedule format (44 32-bit words).

### aes_intrinsic.cpp
- Uses ARM NEON + AES hardware intrinsics:
    - vld1q_u8, veorq_u8, vaeseq_u8, vaesmcq_u8, etc.
- Implements both key expansion and AES rounds using NEON.
- Achieves major speedup due to hardware AES instructions.

### main.cpp
Benchmark runner:
- Selects AES version via VERSION_NAIVE, VERSION_TBOX, VERSION_INTRINSIC.
- Prepares key, plaintext, and iterations loop.
- Measures execution time using std::chrono.
- Prints total time in milliseconds.

### test.cpp
Functional correctness tests:
- Verifies expandKey against reference output.
- Verifies AES encryption of a known block.
- Expected output:
  ============== All tests OK! ==============

### Makefile
Includes targets:
- make — builds all 3 AES implementations
- make tests — builds all test executables
- make run — runs tests + benchmarks
- make clean — removes executable files

------------------------------------------------------------

## Build Requirements

- C++17 compiler (clang++ or g++).
- ARM64 architecture with NEON.
- aes_intrinsic requires ARM AES instructions.

On Apple Silicon:
- NEON is always available.
- AES intrinsics are supported natively.
------------------------------------------------------------

## Building

From the project root:

### Build everything

make

This creates:
- aes_naive
- aes_tbox
- aes_intrinsic

### Build tests

make tests

### Run full benchmark suite

make run

### Clean build artifacts

make clean

------------------------------------------------------------

## Running

### Recommended: run tests + benchmarks

make run

### Run a specific implementation manually:

./aes_naive
./aes_tbox
./aes_intrinsic

Each executable:
- loads a fixed AES key and plaintext,
- runs encryption ITERATIONS times,
- feeds output back into input,
- prints execution time.

### Run only tests:

./test_naive
./test_tbox
./test_intrinsic

------------------------------------------------------------

## Benchmark Methodology

All implementations follow the same procedure:

1. Use a fixed AES-128 key:
   00 11 22 33 44 55 66 77 88 99 aa bb cc dd ee ff

2. Use a fixed 16-byte plaintext.

3. For naive and T-box:
   Call expandKey(key, expKey) once.

4. For each iteration (1..ITERATIONS):
    - call aes_wrapper(in, out, expKey, key)
    - copy out → in to avoid compiler optimization

5. Use std::chrono::high_resolution_clock for timing.

This ensures timing differences reflect **algorithmic optimizations**, not input variance.

------------------------------------------------------------

## Changing the Number of Iterations

Defined as:

#define ITERATIONS 1000000

Modify the value, then rebuild:

make clean
make run