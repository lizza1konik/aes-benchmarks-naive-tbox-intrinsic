//
// Created by liz.konik on 19.11.2024.
//

#ifndef AES_FULL_AES_INTRINSIC_H
#define AES_FULL_AES_INTRINSIC_H

void expandKey(uint8_t k[16], uint32_t ek[44]);
void aes(uint8_t *in, uint8_t *out, uint8_t k[16]);
void aes_wrapper(uint8_t* in, uint8_t* out, uint32_t* expKey, uint8_t* key);

#endif //AES_FULL_AES_INTRINSIC_H
