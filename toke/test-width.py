#!/usr/bin/env python3
"""Compile actual tokenizer helpers and check fixed-width numeric encoding."""
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

root = Path(__file__).resolve().parent
scanner = (root / "scanner.c").read_text()
emit = (root / "emit.c").read_text()
stack = (root / "stack.c").read_text()

def extract(source, signature):
    start = source.index(signature)
    return source[start:source.index("\n}", start) + 2]

helpers = "\n".join([
    extract(scanner, "static long number_bits_to_long("),
    extract(scanner, "static long parse_number("),
    extract(scanner, "static void ascii_right_number("),
    extract(scanner, "static void ascii_left_number("),
    extract(emit, "static void emit_num32("),
    extract(emit, "void emit_offset("),
    extract(stack, "bool min_stack_depth("),
    extract(stack, "static bool room_on_stack_for("),
])
harness = r'''
#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
typedef uint8_t u8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
static u32 delivered;
static u8 bytes[4];
static unsigned nbytes, errors;
static bool offs16;
static long slots[2], *startdstack = slots, *enddstack = slots + 2;
static long *dstack;
static void deliver_number(long n) { delivered = (u32)n; }
static void emit_byte(u8 n) { assert(nbytes < sizeof(bytes)); bytes[nbytes++] = n; }
static void stackerror(bool underflow) { (void)underflow; errors++; }
''' + helpers + r'''
static void check(const char *str, int base, bool invalid, u32 expected)
{
    u8 *end;
    bool overflow;
    long n = parse_number((u8 *)str, &end, base, true, &overflow);
    assert(!*end && overflow == invalid);
    if (!invalid) assert((u32)n == expected);
}
int main(void)
{
    check("0", 10, false, 0);
    check("7fffffff", 16, false, 0x7fffffff);
    check("80000000", 16, false, 0x80000000);
    check("ffffffff", 16, false, 0xffffffff);
    check("4294967295", 10, false, 0xffffffff);
    check("-2147483648", 10, false, 0x80000000);
    check("-1", 10, false, 0xffffffff);
    check("ffff.ffff", 16, false, 0xffffffff);
    check("100000000", 16, true, 0);
    check("-80000001", 16, true, 0);
    check("999999999999999999999999999999999999999", 10, true, 0);
    ascii_right_number("ABCDE"); assert(delivered == 0x42434445);
    ascii_left_number("CPU"); assert(delivered == 0x43505500);
    ascii_left_number("\xff" "ABC"); assert(delivered == 0xff414243);
    ascii_right_number("\xff" "ABC"); assert(delivered == 0xff414243);
    emit_num32(0x89abcdef); assert(nbytes == 4 && !memcmp(bytes, "\x89\xab\xcd\xef", 4));
    nbytes = 0; offs16 = true; emit_offset(-32768);
    assert(nbytes == 2 && bytes[0] == 0x80 && bytes[1] == 0);
    nbytes = 0; offs16 = false; emit_offset(-128);
    assert(nbytes == 1 && bytes[0] == 0x80);
    dstack = enddstack; assert(!min_stack_depth(1)); assert(room_on_stack_for(2));
    dstack = startdstack; assert(min_stack_depth(2)); assert(!room_on_stack_for(1));
    assert(!min_stack_depth(-1) && !room_on_stack_for(-1) && errors == 4);
    return 0;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp) / "width.c"
    exe = Path(tmp) / "width"
    src.write_text(harness)
    subprocess.run(shlex.split(os.environ.get("CC", "cc")) +
                   ["-std=c99", "-Wall", "-Wextra", "-Werror", str(src),
                    "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print("Tokenizer literal, offset and stack width checks passed")
