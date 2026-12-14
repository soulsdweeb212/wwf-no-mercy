/* context.h for WWF No Mercy: shared by every function. Agents grow it with edit_context:
 * add a prototype or struct the moment you work one out, so the next function benefits. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

/* 0x358-byte entries of the array at D_80159990, one for each of the match's four men (fields seen in func_8011D5D0).
 * Other fields, from the code and a running match:
 *     +0x8    number of the man he fights; +0xC his partner's, or his own (func_80115000)
 *     +0xA0   the wrestler's id, -1 = no man (1 = The Rock, 2 = Steve Austin)
 *     +0xAA   health, at most +0xAC (func_8011CD60), which falls too during a match (func_80112074); both normally
 *             start at 255
 *     +0x10C  the angle he faces, 0x1000 for a full turn
 *     +0x2C4  five floats that normally start at 50 and fall with hits (func_80114DBC) */
typedef struct Ent358 {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x84];
    s16 unkA0;
    char padA2[0x36];
    u16 unkD8;
    char padDA[0xF];
    u8 unkE9;
    char padEA[7];
    u8 unkF1;
    char padF2[0x266];
} Ent358;

/* 0xC0-byte record array at 0x80069F20: n at +2 indexes list at +8 (func_80013234) */
typedef struct { u8 pad0[2]; u8 n; u8 pad3[5]; s32 list[0x2E]; } Rec80069F20;
/* 0x7C-byte element, 23 per row, rows at 0x800A1130 (func_80013234) */
typedef struct { s32 a; s32 b; s32 c; u8 d[0x70]; } Elem7C;

/* fabsf: absolute value of a float (matched) */
f32 func_8012E0F0(f32 x);

/* sqrtf (0x80034B40: jr ra; sqrt.s, see src/main/sqrtf.c). Declared static here so plain sqrtf() calls
 * stay real calls (jal sqrtf), as the game's callers do. Code that the ROM shows with an
 * inline sqrt.s + NaN check + fallback jal uses __builtin_sqrtf(x) instead. */
#ifndef TARGET_PC /* on PC, port_decls.h declares sqrtf (port.h renames it n64_sqrtf), which src/main/sqrtf.c defines */
static f32 sqrtf(f32);
#endif

/* What the PC port needs (port.h). On N64 it expands to the original code. It comes after the types above, which it
 * uses. On PC, port_decls.h then declares the game's functions and variables that game files declare with other
 * types. */
#include "port.h"
#ifdef TARGET_PC
#include "port_decls.h"
#endif
