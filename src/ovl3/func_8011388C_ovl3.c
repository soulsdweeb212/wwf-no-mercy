#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Light;

typedef struct Node {
    s32 unk0;
    s32 unk4;
    struct Node *unk8;
    u8 *unkC;
    u8 *unk10;
    Light *unk14;
    u8 pad18[0xC8];
} Node;

void func_800015B4(Node *, s32, f32, f32, f32);
void func_8000161C(Node *);
void func_80001684(Node *, s32);
extern u8 D_800F3688[];
extern u8 D_800F36C8[];
extern Node D_80105A38;
extern Node D_80105820;
extern Node D_80106530;

Node *func_8011388C_ovl3(s32 arg0, Node *arg1) {
    func_800015B4(&D_80105A38, 0, 0.0f, 0.0f, 0.0f);
    D_80105A38.unk8 = &D_80105820;
    D_80105A38.unk0 = arg0;
    D_80105A38.unkC = D_800F3688;
    D_80105A38.unk10 = D_800F36C8;
    func_80001684(&D_80105A38, 1);
    func_8000161C(&D_80105A38);
    D_80105A38.unk14->unk24 = 16384.0f;
    func_800015B4(&D_80105820, 3, 0.0f, 0.0f, 0.0f);
    D_80105820.unk8 = &D_80106530;
    D_80105820.unk0 = arg0;
    D_80105820.unkC = D_800F3688;
    D_80105820.unk10 = D_800F36C8;
    func_80001684(&D_80105820, 1);
    func_8000161C(&D_80105820);
    D_80105820.unk14->unk24 = 16384.0f;
    func_800015B4(&D_80106530, 5, 0.0f, 0.0f, 0.0f);
    D_80106530.unk8 = arg1;
    D_80106530.unk0 = arg0;
    D_80106530.unkC = D_800F3688;
    D_80106530.unk10 = D_800F36C8;
    func_80001684(&D_80106530, 1);
    func_8000161C(&D_80106530);
    D_80106530.unk14->unk24 = -16384.0f;
    return &D_80105A38;
}
