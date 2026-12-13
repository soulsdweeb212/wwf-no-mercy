#include "common.h"

void func_8000071C(s32);
void func_80002730(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80002FA4 */
s16 func_80002FA4(void *, s16, s16);
#endif
void func_800036DC(s32);
void func_800344C0(void);
s32 func_80036CD0(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80036E00 */
s32 func_80036E00(void *, void *, s32);
#endif
void func_80038410(f32);
void func_800387C0(s32);
extern s16 D_80043612;
extern u8 D_80060AA8[];
extern u8 D_80060B00[];
extern u8 D_80060B20[];
extern void **D_80060B3C;
extern s16 D_800619B4;
extern u8 D_8038F800[];
extern u8 D_803C7C00[];

void func_80003138(void) {
    s16 *msg;
    void **fb;
    s16 count;
    s16 field;
    s32 toggle;
    u32 pending;
    u32 retrace;
#ifdef TARGET_PC
    u32 slot = 0;
#endif

    toggle = 0;
    retrace = 2;
    pending = 0;
    field = 0;
    msg = NULL;
    for (;;) {
        func_80036CD0(D_80060B00, NULL, 1);
        fb = D_80060B3C;
        if (fb != NULL) {
            func_8000071C(0);
            if (toggle & 1) {
                *fb = D_803C7C00;
            } else {
                *fb = D_8038F800;
            }
            toggle ^= 1;
            func_80002730(field);
        }
#ifdef TARGET_PC
        /* PC: the message is a 32-bit word (port_decls.h). */
        func_80036E00(D_80060B20, 0, 1);
#else
        func_80036E00(D_80060B20, NULL, 1);
#endif
        while (retrace < 2) {
#ifdef TARGET_PC
            /* PC: a message has 4 bytes and holds the address as a handle (port.h). */
            func_80036CD0(D_80060AA8, &slot, 1);
            msg = SLOT_TO_PTR(slot);
#else
            func_80036CD0(D_80060AA8, &msg, 1);
#endif
            switch (*msg) {
            case 1:
                retrace++;
                break;
            case 2:
                pending--;
                break;
            case 4:
                D_80043612 = 1;
                pending += 0x40;
                func_80038410(1.0f);
                func_800387C0(1);
                func_800036DC(0);
                break;
            }
        }
        if (fb == NULL) {
            continue;
        }
        func_800344C0();
        retrace = 0;
        count = 0;
        do {
            while (count < D_800619B4 && pending < 2) {
                count = func_80002FA4(fb, field, count);
                pending++;
            }
#ifdef TARGET_PC
            /* PC: a message has 4 bytes and holds the address as a handle (port.h). */
            func_80036CD0(D_80060AA8, &slot, 1);
            msg = SLOT_TO_PTR(slot);
#else
            func_80036CD0(D_80060AA8, &msg, 1);
#endif
            switch (*msg) {
            case 1:
                retrace++;
                break;
            case 2:
                pending--;
                break;
            case 4:
                D_80043612 = 1;
                pending += 0x40;
                func_80038410(1.0f);
                func_800387C0(1);
                func_800036DC(0);
                break;
            }
        } while (count < D_800619B4 || pending != 0);
        field ^= 1;
    }
}
