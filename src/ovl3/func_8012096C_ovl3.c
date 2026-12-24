#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange (two s32s), the type of func_8011CA60_ovl3's x and y below. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: the N64 reads the bytes at D_800F612C + index * 4 themselves (lb and lhu at %lo(D_800F612C), with no lw of the
 * pointer first): for index 0 to 4 the four bytes of overlay 1's pointers D_800F612C to D_800F613C, for 5 the first
 * four of the bytes D_800F6140. Screen 14's entries with the codes 0x7B00 to 0x7B05 come here (func_80106B14_ovl3) with
 * index 0 to 5, the code's low byte (inferred). A NULL pointer is 0 on both machines; the N64 address that a pointer
 * holds otherwise has no PC counterpart, so the PC stops there. ovl1_save_word gives the N64's big-endian word. */
extern void *D_800F612C;
extern void *D_800F6130;
extern void *D_800F6134;
extern void *D_800F6138;
extern void *D_800F613C;
extern u8 D_800F6140[];

static u32 ovl1_save_word(s32 index) {
    void *pointer;

    switch (index) {
    case 0:
        pointer = D_800F612C;
        break;
    case 1:
        pointer = D_800F6130;
        break;
    case 2:
        pointer = D_800F6134;
        break;
    case 3:
        pointer = D_800F6138;
        break;
    case 4:
        pointer = D_800F613C;
        break;
    case 5:
        return ((u32)D_800F6140[0] << 24) | ((u32)D_800F6140[1] << 16) | ((u32)D_800F6140[2] << 8) | D_800F6140[3];
    default:
        port_fatal("func_8012096C_ovl3: the N64 reads the word at 0x800F612C + %d * 4, which the PC does not have",
                   index);
    }
    if (pointer != NULL) {
        port_fatal("func_8012096C_ovl3: the N64 reads overlay 1's pointer at 0x800F612C + %d * 4 as data",
                   index);
    }
    return 0;
}

/* PC: the cursor is a Gfx * (pc_rules 3.12), which func_8011CA60_ovl3 takes by its address, as its definition does.
 * port_decls.h declares func_800E0890_ovl1. */
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#else
extern u16 D_800F612C[][2];
s32 func_800E0890_ovl1(s32 *, s32, s32, s32, s32, s32);
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);
#endif

/* func_8012096C_ovl3 - name: drawBeltPictures(gfx, row, x, y)
 *
 * Draws one, two or three pictures side by side in the ranges (row 0x15: three of D_800F612C's rows 0 to 2; 0x16:
 * two; any other: row `row`), each picture's first texel row (func_800E0890_ovl1).
 *
 * Worth knowing:
 *   - D_800F612C is read two ways: here and in func_80120C00_ovl3 as a table of 4-byte rows at its own address
 *     (D_800F612C + row * 4), while func_80120D98_ovl3 reads the word as the address of 10-byte title rows and
 *     overlay 1's func_800E44C0_ovl1 frees it as a heap block. Which view these two functions meet is not known.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64; func_800E0890_ovl1 returns the picture's MenuPicture,
 * an address. */
void func_8012096C_ovl3(Gfx **arg0, s32 arg1, Range *arg2, Range *arg3) {
    Range x;
    Gfx *g;
    s32 n;
    s32 w;
    s32 i;

    g = *arg0;
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, ovl1_save_word(arg1 + i) >> 16, 1, 0, 6, 0) != 0) {
            x.min = arg2->min + (arg2->max - arg2->min) * i / n;
            x.max = arg2->min + (arg2->max - arg2->min) * (i + 1) / n;
            func_8011CA60_ovl3(&g, &x, arg3, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
#else
void func_8012096C_ovl3(s32 *arg0, s32 arg1, Range *arg2, Range *arg3) {
    Range x;
    s32 g;
    s32 n;
    s32 w;
    s32 i;

    g = *arg0;
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            x.min = arg2->min + (arg2->max - arg2->min) * i / n;
            x.max = arg2->min + (arg2->max - arg2->min) * (i + 1) / n;
            func_8011CA60_ovl3(&g, &x, arg3, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
#endif
