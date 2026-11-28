#include "common.h"

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    s32 unk8;
    s32 unkC;
    s32 buf;
} Node;
extern s32 D_8008D2E0;
extern Node *D_8008D2E4;
extern Node *D_8008D2E8;
extern s32 D_8008D2EC;
extern s32 D_8008D2F0;
extern s32 D_8008D2F4;
extern s32 D_8008D2F8;
extern char D_8008D300[];
extern s32 D_8008D318;
s32 func_8002B78C();
s32 func_8002B7E0();
s32 osCartRomInit();
s32 func_80036B60();
void func_8002B0B4();

void *func_8002AE70(s32 arg0, s32 arg1) {
    s32 buf;
    s32 size;
    s32 i;
    D_8008D318 = osCartRomInit();
    D_8008D2EC = func_8002B78C(arg0 * 0x30);
    D_8008D2F0 = func_8002B78C(arg0 * 8);
    size = arg0 * 0x14;
    D_8008D2E8 = (Node *)func_8002B78C(size);
    func_8002B7E0(D_8008D2E8, 0, size);
    for (i = 0; i < arg0 - 1; i++) {
        Node *n = (Node *)(i * 0x14 + (s32)D_8008D2E8);
        n->next = n + 1;
        n[1].prev = n;
        D_8008D2E8[i].buf = func_8002B78C(arg1);
        D_8008D2E8[i].unkC = -1;
    }
    buf = func_8002B78C(arg1);
    D_8008D2F4 = arg1;
    D_8008D2F8 = 0;
    D_8008D2E0 = 0;
    D_8008D2E8[i].buf = buf;
    D_8008D2E8[i].unkC = -1;
    D_8008D2E4 = D_8008D2E8;
    func_80036B60(D_8008D300, D_8008D2F0, arg0 * 2, &D_8008D2E8[i]);
    return func_8002B0B4;
}
