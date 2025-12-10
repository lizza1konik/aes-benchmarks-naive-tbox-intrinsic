//
// Created by liz.konik on 12.11.2024.
//

#ifndef AES_TBOX_H
#define AES_TBOX_H

void expandKey(uint8_t key[16], uint32_t expKey[44]);
void aes(uint8_t *in, uint8_t *out, uint32_t *expKey);
void aes_wrapper(uint8_t* in, uint8_t* out, uint32_t* expKey, uint8_t* key);

#endif //AES_FULL_AES_TBOX_H
