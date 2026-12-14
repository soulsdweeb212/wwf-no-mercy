#include "common.h"

#ifdef TARGET_PC
typedef SceneNode E; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct { char pad[0x24]; float f; } F;
typedef struct E { char p0[4]; struct E *u4; char p1[0xC]; F *u14; u8 u18; char p2[0xDC - 0x19]; } E;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
typedef ModelPart G;
#else
typedef struct { char p[0x34]; } G;
#endif
extern u8 D_8004804C[];
extern u8 D_80048060[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 and func_8000C58C */
void func_8000C548(void *, void *, int, float, float, float);
void func_8000C58C(void *, void *, int, int, int, int, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA58 */
void func_8000CA58(void *, int, int);
#endif
void func_8000EE30(void *, int);
void func_80015388(E *arg0, G *arg1) {
    u32 i;
    func_8000C548(arg0, arg1, 4, 0.0f, 0.0f, 0.0f);
#ifdef TARGET_PC
    arg0->child = arg0 + D_80048060[0];
#else
    arg0->u4 = arg0 + D_80048060[0];
#endif
    for (i = 1; i < 0x14; i++) {
        func_8000C548(&arg0[i], &arg1[i], 4, 0.0f, 0.0f, 0.0f);
        if (D_8004804C[i] == 0) {
#ifdef TARGET_PC
            arg0[i].unk18 = 0x80;
#else
            arg0[i].u18 = 0x80;
#endif
        } else {
            func_8000C58C(&arg0[i], &arg1[i], 0, 0x10EC, 0, 0, &arg0[i + 0] + D_80048060[i]);
            func_8000CA58(&arg1[i], 0x10ED, 0x10F4);
            func_8000EE30(&arg1[i], 0xB0);
#ifdef TARGET_PC
            arg0[i].work->unk24 = 50.0f;
#else
            arg0[i].u14->f = 50.0f;
#endif
        }
    }
#ifdef TARGET_PC
    arg0[19].next = NULL;
#else
    *(int *)((char *)arg0 + 0x105C) = 0;
#endif
}
