#ifndef MD5_H
#define MD5_H

#include <stdint.h>

void MD5__init(uint32_t hash[4]);
void MD5__update(uint32_t hash[4], uint8_t chunk[64]);
void MD5__finalise(uint32_t hash[4], uint8_t chunk[64], uint8_t len, uint64_t n_bits);
void MD5__print(uint32_t hash[4]);

#endif // MD5_H
