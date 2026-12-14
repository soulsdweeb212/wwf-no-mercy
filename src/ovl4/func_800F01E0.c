#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x1C - 4];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x5E - 0x24];
    s16 unk5E;
    u8 pad60[0x80 - 0x60];
    u8 unk80;
    u8 pad81[0x86 - 0x81];
    s16 unk86;
    u8 pad88[0xB0 - 0x88];
} Unk801596C0;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[2];
    s16 unk20;
} Unk80159C74Ptr;

typedef struct {
    SLOT_OF(Unk80159C74Ptr) unk0;
    u8 pad4[0x358 - 4];
} Unk80159C74;

typedef struct {
    u8 pad0[0x2AC];
    s16 unk2AC;
    u8 pad2AE[0x448 - 0x2AE];
} Unk8008F99C;

extern Unk801596C0 D_801596C0[];
#ifdef TARGET_PC
/* PC: D_80159C74 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159C74 ((Unk80159C74 *)(D_80159990 + 0x2E4))
#else
extern Unk80159C74 D_80159C74[];
#endif
#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((Unk8008F99C *)((uptr)D_8008FA70 - 0xD4))
#else
extern Unk8008F99C D_8008F99C[];
#endif
extern s16 D_8009ED0C[];
extern s32 D_80145284[];
extern s16 D_8015A700[];
extern s32 D_8016B580[];

void bzero(void *, s32);
void func_800FB038(s32);
void func_800FB2A4(s32);
void func_800FB35C(s32);
s32 func_8012DFF4(void);

void func_800F01E0(s32 arg0) {
    Unk801596C0 *s = &D_801596C0[arg0];
    s32 *p;
    Unk80159C74Ptr *q;
    s32 d;

    bzero(s, 0xB0);
    s->unk1C = D_8009ED0C[arg0 + 2];
    if (s->unk1C == 5) {
        s->unk1C = 3;
    }
    if (s->unk1C == 6) {
        s->unk1C = 4;
    }
    if (s->unk1C >= 5) {
        s->unk1C = 4;
    }
    s->unk20 = D_80145284[s->unk1C];
    d = func_8012DFF4() % 40 - 20;
    s->unk80 = 0;
    s->unk0 = 0;
    s->unk86 = 0;
    s->unk20 += d;
    if (s->unk20 < 10) {
        s->unk20 = 10;
    }
    if (s->unk20 > 0x3DE) {
        s->unk20 = 0x3DE;
    }
    s->unk5E = func_8012DFF4() % 8;
    func_800FB038(arg0);
    q = SLOT_PTR(Unk80159C74Ptr, D_80159C74[arg0].unk0);
    D_8016B580[arg0] = 0;
    if (q->unk1C != 0) {
        D_8016B580[arg0] = q->unk1C;
    } else if (q->unk20 != 0) {
        D_8016B580[arg0] = q->unk20;
    }
    if (D_8015A700[D_8008F99C[arg0].unk2AC] + 0x3322 == 0x3E3D) {
        D_8016B580[arg0] = 0xEC;
    }
    func_800FB2A4(arg0);
    func_800FB35C(arg0);
}
