#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
s32 func_80036110(void);
extern u8 D_8016D9E0;
#ifdef TARGET_PC
/* PC: the two s32 counters D_80147950 and D_80147954 are the start of the s16 table D_80147950 (port_decls.h), which
 * other files read from entry 4 on. The counters stay between 0xB and 0x16, so their upper halves stay 0, and each
 * is the s16 of its lower half: entries 1 and 3. */
#define D_80147954 (D_80147950[3])
#else
extern s32 D_80147950;
extern s32 D_80147954;
#endif

void func_8011AF2C_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arg a;
    f32 sx;
    f32 sy;
    f32 size;
    s32 id;

    if (D_8016D9E0 != 0) {
        return;
    }
    a.n = 0xF;
    if (arg2 != 0) {
        size = func_80036110() % 20 + 10.0f;
        id = D_80147954;
        sx = a.x = 1.0f;
        a.y = size;
        sy = 0.0f;
    } else {
        size = func_80036110() % 20 + 15.0f;
#ifdef TARGET_PC
        /* PC: the counter D_80147950 is entry 1 of the table (above). */
        id = D_80147950[1];
#else
        id = D_80147950;
#endif
        sy = a.y = 1.0f;
        a.x = size;
        sx = 0.0f;
    }
    func_801409D4_ovl5(0, id, 2, arg0, arg1, 0);
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(0, id, 6, (intptr_t)&sx, (intptr_t)&sy, 0);
    func_801409D4_ovl5(0, id, 0xE, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(0, id, 6, &sx, &sy, 0);
    func_801409D4_ovl5(0, id, 0xE, &a, 0, 0);
#endif
    switch (arg3) {
    case 0:
        if (arg2 != 0) {
            a.x = arg0;
            a.y = arg1 + size * 5.0f - 5.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, id, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
#endif
        }
        break;
    case 1:
        if (arg2 == 0) {
            a.x = arg0 - size * 5.0f + 5.0f;
            a.y = arg1;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, id, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
#endif
        }
        break;
    case 2:
        if (arg2 != 0) {
            a.x = arg0;
            a.y = arg1 - size * 5.0f + 5.0f;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, id, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
#endif
        }
        break;
    case 3:
        if (arg2 == 0) {
            a.x = arg0 + size * 5.0f - 5.0f;
            a.y = arg1;
#ifdef TARGET_PC
            /* PC: as above. */
            func_801409D4_ovl5(0, id, 0xB, (intptr_t)&a, 0, 0);
#else
            func_801409D4_ovl5(0, id, 0xB, &a, 0, 0);
#endif
        }
        break;
    }
    func_801409D4_ovl5(0, id, 0xF, a.n, 0, 0);
    func_801409D4_ovl5(0, id, 0, 5, 0, 0);
    if (arg2 != 0) {
        if (++D_80147954 >= 0x17) {
            D_80147954 = 0x11;
        }
    } else {
#ifdef TARGET_PC
        /* PC: entry 1, as above. */
        if (++D_80147950[1] >= 0x11) {
            D_80147950[1] = 0xB;
        }
#else
        if (++D_80147950 >= 0x11) {
            D_80147950 = 0xB;
        }
#endif
    }
}
