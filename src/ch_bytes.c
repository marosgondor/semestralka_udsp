#include <string.h>

#include "ch_bytes.h"

void ch_put_u16(unsigned char *dst, uint16_t value)
{
    dst[0] = (unsigned char)((value >> 8) & 0xFFu);
    dst[1] = (unsigned char)( value       & 0xFFu);
}

void ch_put_u32(unsigned char *dst, uint32_t value)
{
    dst[0] = (unsigned char)((value >> 24) & 0xFFu);
    dst[1] = (unsigned char)((value >> 16) & 0xFFu);
    dst[2] = (unsigned char)((value >>  8) & 0xFFu);
    dst[3] = (unsigned char)( value        & 0xFFu);
}

void ch_put_u64(unsigned char *dst, uint64_t value)
{
    for (int i = 0; i < 8; i++)
        dst[i] = (unsigned char)((value >> (56 - 8 * i)) & 0xFFu);
}

uint16_t ch_get_u16(const unsigned char *src)
{
    return (uint16_t)(((uint16_t)src[0] << 8) | (uint16_t)src[1]);
}

uint32_t ch_get_u32(const unsigned char *src)
{
    return ((uint32_t)src[0] << 24) | ((uint32_t)src[1] << 16) |
           ((uint32_t)src[2] <<  8) | ((uint32_t)src[3]);
}

uint64_t ch_get_u64(const unsigned char *src)
{
    uint64_t value = 0;
    for (int i = 0; i < 8; i++)
        value = (value << 8) | (uint64_t)src[i];
    return value;
}

void ch_put_f64(unsigned char *dst, double value)
{
    uint64_t bits;
    memcpy(&bits, &value, sizeof bits);
    ch_put_u64(dst, bits);
}

double ch_get_f64(const unsigned char *src)
{
    uint64_t bits = ch_get_u64(src);
    double   value;
    memcpy(&value, &bits, sizeof value);
    return value;
}

/* ------------------------------------------------------- endianita */

int ch_is_big_endian_ptr(void)
{
    const uint32_t value = 0x01020304u;
    const unsigned char *p = (const unsigned char *)&value;
    return p[0] == 0x01;
}

int ch_is_big_endian_union(void)
{
    union {
        uint32_t      value;
        unsigned char bytes[4];
    } probe;

    probe.value = 0x01020304u;
    return probe.bytes[0] == 0x01;
}

const char *ch_endian_name(void)
{
    return ch_is_big_endian_ptr() ? "big-endian" : "little-endian";
}