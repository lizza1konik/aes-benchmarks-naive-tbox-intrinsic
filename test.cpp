#include <stdio.h>
#include <stdint.h>
#ifdef VERSION_NAIVE
#include "aes_naive.h"
#elif defined(VERSION_TBOX)
#include "aes_tbox.h"
#elif defined(VERSION_INTRINSIC)
#include "aes_intrinsic.h"
#endif

// MAIN function: AES testing
//****************************
int main(int argc, char* argv[])
{
    int test_failed = 0;
    typedef uint32_t t_state[4];

    // test key expansion
    printf("Testing expandKey\n");
    {
        uint8_t key_b[16] = { 0xef, 0xbe, 0xad, 0xde, 0xbe, 0xba, 0xfe, 0xca, 0x0D, 0xF0, 0xAD, 0xBA, 0x00, 0x11, 0x22, 0x33 };
        uint32_t key_w[44] = {  0 /*, ...*/ };
        uint32_t res_key_w[44] = {
                0xdeadbeef, 0xcafebabe, 0xbaadf00d, 0x33221100,
                0xbd6e2d6c, 0x779097d2, 0xcd3d67df, 0xfe1f76df,
                0x23d5ed56, 0x54457a84, 0x99781d5b, 0x67676b84,
                0x7c50682d, 0x281512a9, 0xb16d0ff2, 0xd60a6476,
                0x44a60f66, 0x6cb31dcf, 0xddde123d, 0x0bd4764b,
                0xf78d474e, 0x9b3e5a81, 0x46e048bc, 0x4d343ef7,
                0x9f6e5fdc, 0x0450055d, 0x42b04de1, 0x0f847316,
                0xd8180013, 0xdc48054e, 0x9ef848af, 0x917c3bb9,
                0x8e991071, 0x52d1153f, 0xcc295d90, 0x5d556629,
                0x2bd5ec59, 0x7904f966, 0xb52da4f6, 0xe878c2df,
                0xb54e504a, 0xcc4aa92c, 0x79670dda, 0x911fcf05,
        };
        expandKey(key_b, key_w);

        for (int i = 0; i < 44; i++) {
            if (key_w[i] != res_key_w[i]) {
                printf("Mismatch at key_w[%d]! Comparison interrupted.\n", i);  test_failed = 1;
                break;
            }
        }
    }

    // test aes encryption
    printf("Testing aes\n");
    {
        uint8_t key[16] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };
        uint8_t in[16] =  { 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89};
        uint8_t out[16] = { 0, /*...*/ };
        uint8_t res_out[16] = { 0xa3, 0x3a, 0xca, 0x68, 0x72, 0xa2, 0x27, 0x74, 0xbf, 0x99, 0xf3, 0x71, 0xaa, 0x99, 0xd2, 0x5a };

    }
    if (test_failed) {
        printf("|*********** SOME TEST(S) FAILED ***********|\n");
        printf("Please fix me!\n");
    }
    else {
        printf("============== All tests OK! ===============\n");
    }
    return  test_failed;
}