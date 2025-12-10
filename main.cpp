#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <chrono>
#include <iostream>
#define ITERATIONS 1000000


#ifdef VERSION_NAIVE
#include "aes_naive.h"
#elif defined(VERSION_TBOX)
#include "aes_tbox.h"
#elif defined(VERSION_INTRINSIC)
#include "aes_intrinsic.h"
#endif

int main(int argc, char* argv[])
{
    uint8_t key[16] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
    uint8_t in[16] =  { 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89};

    uint8_t out[16] = { 0, /*...*/ };
    uint32_t expKey[11 * 4];
    expandKey(key, expKey);

    auto start = std::chrono::high_resolution_clock::now();
    for(int i = 1; i <= ITERATIONS; i++)
    {
        aes_wrapper(in, out, expKey, key);
        std::memcpy(in, out, 16);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Time for " << ITERATIONS << " iterations: " << duration << " ms" << std::endl;
    std::cout << std::endl;

    return key[0];
}