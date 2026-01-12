/*
 * read_uid.c
 *
 *  Created on: Nov 9, 2025
 *      Author: Nhan
 */

#include"read_uid.h"



uint8_t read_uid(void)
{
    volatile uint32_t *uid = (volatile uint32_t *)UID_BASE;
    uint32_t u0 = uid[0];
    uint32_t u1 = uid[1];
    uint32_t u2 = uid[2];

    // Trộn UID cho "đều" hơn (mix nhanh, đủ dùng)
    uint32_t x = u0 ^ (u1 << 11) ^ (u1 >> 21) ^ (u2 << 7) ^ (u2 >> 25);

    // thêm 1 bước avalanche nhẹ
    x ^= x >> 16;
    x *= 0x7FEB352DUL;
    x ^= x >> 15;
    x *= 0x846CA68BUL;
    x ^= x >> 16;

    // Scale về 1..100
    return (uint8_t)((x % 100U) + 1U);
}

