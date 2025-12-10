#include <stdio.h>
#include <stdint.h>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <arm_neon.h>
#define ITERATIONS 10000000


const uint8_t Rcon[10] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};

void expandKey(uint8_t k[16], uint32_t ek[44])
{

    uint8x16_t key_register = vld1q_u8(k);
    vst1q_u32((uint32_t *)ek, vreinterpretq_u32_u8(key_register));

    for (int round = 0; round < 10; ++round)
    {
        uint8x16_t w4 = vextq_u8(key_register, key_register, 12); // RotWord
        uint8x16_t temp = vaeseq_u8(w4, vdupq_n_u8(0));
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 13), w4, 0);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 10), w4, 1);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 7), w4, 2);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 0), w4, 3);

        uint8x16_t rcon_vec = vdupq_n_u8(0);
        rcon_vec = vsetq_lane_u8(Rcon[round], rcon_vec, 0);
        w4  = veorq_u8(w4, rcon_vec);
        w4 = veorq_u8(key_register, w4);

        uint8x16_t w5 = veorq_u8(w4, vextq_u8(key_register, key_register, 4));
        uint8x16_t w6 = veorq_u8(w5, vextq_u8(key_register, key_register, 8));
        uint8x16_t w7 = veorq_u8(w6, vextq_u8(key_register, key_register, 12));

        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w4), 0), vreinterpretq_u32_u8(key_register), 0));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w5), 0), vreinterpretq_u32_u8(key_register), 1));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w6), 0), vreinterpretq_u32_u8(key_register), 2));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w7), 0), vreinterpretq_u32_u8(key_register), 3));

        vst1q_u32((uint32_t *)(ek + 4 * (round + 1)), vreinterpretq_u32_u8(key_register));
    }
}

void aes(uint8_t *in, uint8_t *out, uint8_t k[16])
{
    uint8x16_t state_register = vld1q_u8(in);
    uint8x16_t key_register = vld1q_u8(k);

    state_register = veorq_u8(state_register, key_register);

    for (int round = 0; round < 10; ++round)
    {
        uint8x16_t w4 = vextq_u8(key_register, key_register, 12);
        uint8x16_t temp = vaeseq_u8(w4, vdupq_n_u8(0));
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 13), w4, 0);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 10), w4, 1);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 7), w4, 2);
        w4 = vsetq_lane_u8(vgetq_lane_u8(temp, 0), w4, 3);

        uint8x16_t rcon_vec = vdupq_n_u8(0);
        rcon_vec = vsetq_lane_u8(Rcon[round], rcon_vec, 0);
        w4 = veorq_u8(w4, rcon_vec);
        w4 = veorq_u8(key_register, w4);

        uint8x16_t w5 = veorq_u8(w4, vextq_u8(key_register, key_register, 4));
        uint8x16_t w6 = veorq_u8(w5, vextq_u8(key_register, key_register, 8));
        uint8x16_t w7 = veorq_u8(w6, vextq_u8(key_register, key_register, 12));

        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w4), 0), vreinterpretq_u32_u8(key_register), 0));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w5), 0), vreinterpretq_u32_u8(key_register), 1));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w6), 0), vreinterpretq_u32_u8(key_register), 2));
        key_register = vreinterpretq_u8_u32(
                vsetq_lane_u32(vgetq_lane_u32(vreinterpretq_u32_u8(w7), 0), vreinterpretq_u32_u8(key_register), 3));


        if (round == 9)
        {
            state_register = vaeseq_u8(state_register, key_register);
            state_register = veorq_u8(state_register, key_register); // AddRoundKey
        }
        else
        {
            state_register = vaeseq_u8(state_register, key_register); // SubBytes, ShiftRows
            state_register = veorq_u8(state_register, key_register); // AddRoundKey
            state_register = vaesmcq_u8(state_register); // MixColumns
        }
    }
    vst1q_u8(out, state_register);
}

void aes_wrapper(uint8_t* in, uint8_t* out, uint32_t* expKey, uint8_t* key)
{
    aes(in, out, key);
}
