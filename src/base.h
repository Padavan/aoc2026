#ifndef BASE_H__
#define BASE_H__

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8; // 0 to 255
typedef uint16_t u16; // 0 to 65,535
typedef uint32_t u32; // 0 to 4,294,967,295
typedef uint64_t u64; // 0 to 0 to 18,446,744,073,709,551,615
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef float f32;
typedef double f64;
typedef int32_t rune;

extern int MAX_LINES;
extern int MAX_CHARS;

typedef struct {
    char* str;
    u64 size;
} String8;
typedef struct {
    String8* items;
    u16 size;
} TextLines;
char* str8_to_cstr(String8 s);
void readfile(char* filepath, TextLines* text_lines);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define STR8_LIT(s) \
    (String8) { (char*)(s), sizeof((s)-1) }
#define STR8_FMT(s8) (int)(s8).size, (s8).str

#endif /*  BASE_H__  */
