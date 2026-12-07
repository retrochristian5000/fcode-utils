/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "pcihdr.h"

int main(void)
{
    u8 b[8] = {0};
    const u32 values[] = {0, 1, 0x7fffffff, 0x80000000, 0x89abcdef, 0xffffffff};
    unsigned i, n = 0;

    for (i = 0; i < sizeof(values)/sizeof(values[0]); i++) {
        u32 v = values[i];
        /* Deliberately unaligned wire fields. */
        BIG_ENDIAN_LONG_STORE(b + 1, v);
        assert(b[1] == (u8)(v >> 24) && b[4] == (u8)v);
        assert(BIG_ENDIAN_LONG_FETCH(b + 1) == v);
        LITTLE_ENDIAN_LONG_STORE(b + 1, v);
        assert(b[1] == (u8)v && b[4] == (u8)(v >> 24));
        assert(LITTLE_ENDIAN_LONG_FETCH(b + 1) == v);
    }
    BIG_ENDIAN_LONG_STORE(b, 0x89abcdef);
    assert(!memcmp(b, "\x89\xab\xcd\xef", 4));
    assert(LITTLE_ENDIAN_LONG_FETCH(b) == 0xefcdab89);
    LITTLE_ENDIAN_LONG_STORE(b, 0x89abcdef);
    assert(!memcmp(b, "\xef\xcd\xab\x89", 4));
    BIG_ENDIAN_WORD_STORE(b, 0x8123);
    assert(!memcmp(b, "\x81\x23", 2) && BIG_ENDIAN_WORD_FETCH(b) == 0x8123);
    LITTLE_ENDIAN_WORD_STORE(b, 0x8123);
    assert(!memcmp(b, "\x23\x81", 2) && LITTLE_ENDIAN_WORD_FETCH(b) == 0x8123);
    CLASS_CODE_STORE(b, 0xabcdef);
    assert(!memcmp(b, "\xef\xcd\xab", 3) && CLASS_CODE_FETCH(b) == 0xabcdef);
    BIG_ENDIAN_LONG_STORE(b + n++, values[4]);
    assert(n == 1 && BIG_ENDIAN_LONG_FETCH(b) == values[4]);
    assert(sizeof(rom_header_t) == 28 && offsetof(rom_header_t, data_ptr) == 24);
    assert(sizeof(pci_data_t) == 24 && offsetof(pci_data_t, ilen) == 16);
    return 0;
}
