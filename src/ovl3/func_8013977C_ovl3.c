#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    s8 unk7;
} Unlock;

typedef struct {
    u8 pad0[0x18];
    u64 unk18;
    u64 unk20;
} S800AA050;

typedef struct {
    u8 pad0[0x2462];
    u8 unk2462;
    u8 pad2463[0x5A];
    s8 unk24BD;
} S800A1974;

void func_800D9DD0_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 and func_800D9A10_ovl1 */
u8 func_800D9AB0_ovl1(s16, s16, s16);
void func_800D9A10_ovl1(s32);
#endif
void func_800E2C44_ovl1(void);
void func_800E4540_ovl1(void);
s32 func_8013998C_ovl3(void);
s32 func_800173C0(s32);
void func_8012D2EC_ovl3(s32);
extern Unlock D_80150780[];
extern S800AA050 D_800AA050;
#ifdef TARGET_PC
/* PC: D_800A1974 has 0x244C bytes; its +0x2462 is +0x16 of the first row of D_800A3DC0 (port_decls.h's EntrantRow)
 * and its +0x24BD is D_800A3E31, variables of their own. */
extern EntrantRow D_800A3DC0[4];
extern s8 D_800A3E31;
#else
extern S800A1974 D_800A1974;
#endif
#ifdef TARGET_PC
/* PC: D_800A9460 and D_800A9461 are bytes +4 and +5 of D_800A945C, as func_800EA774_ovl1 reaches them (names inside
 * another object). */
extern s8 D_800A945C[];
#define D_800A9460 D_800A945C[4]
#define D_800A9461 D_800A945C[5]
#else
extern s8 D_800A9460;
extern s8 D_800A9461;
#endif
#ifdef TARGET_PC
/* PC: D_80090B94 is the s32 at +4 of D_80090B90, as func_800E451C_ovl1 reaches it (a name inside another object). */
extern u8 D_80090B90[];
#define D_80090B94 (*(s32 *)(D_80090B90 + 4))
#else
extern s32 D_80090B94;
#endif
#ifdef TARGET_PC
/* PC: D_8015A0A0 is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015A0A0 (D_80158360[24])
#else
extern Menu D_8015A0A0;
#endif
extern s32 D_80158160;
extern s32 D_8015829C;

/* func_8013977C_ovl3 - name: finishSurvivalRun(won)
 *
 * With won: opens the hidden wrestlers of D_80150780 that the run reached (bits of D_800AA050 +0x18 and +0x20 for
 * wrestlers 20, 30, ... 100; setProgressBit func_800D9A10_ovl1), saves (func_800E2C44_ovl1), counts the result
 * (func_8013998C_ovl3) into D_80158160 and D_80090B94, and plays sound 0x7D at 100. Without: func_8012D2EC_ovl3 of
 * D_800A9460. Returns the screen to go to.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *
 * Worth knowing:
 *   - That this ends a survival run is inferred from the rows of 20 to 100 it shares with orderSurvivalEntrants.
 */
s32 func_8013977C_ovl3(s32 arg0) {
    s32 i;
    s32 n;
    s32 sh;
    s32 k;
    s32 r;
    u64 mask;
    Unlock *p;

    if (arg0 != 0) {
        func_800D9DD0_ovl1();
        p = D_80150780;
        for (i = 0x14; i <= 100; i += 10) {
            n = i - 1;
            if (n < 0x40) {
                mask = D_800AA050.unk18;
                sh = 0x3F - n;
            } else {
                mask = D_800AA050.unk20;
                sh = 0x7F - n;
            }
            if (p->unk0 == i && ((mask >> sh) & 1) && func_800D9AB0_ovl1(0, p->unk2, 0) == 0) {
                func_800D9A10_ovl1(p->unk7);
            }
            p++;
        }
        func_800E2C44_ovl1();
        func_800D9DD0_ovl1();
        D_80158160 = func_8013998C_ovl3();
#ifdef TARGET_PC
        /* PC: the first row of D_800A3DC0 and D_800A3E31 (see above). */
        D_8015829C = D_800A3DC0[0].unk16;
#else
        D_8015829C = D_800A1974.unk2462;
#endif
        if (D_80158160 != 0) {
            D_8015A0A0.unk14->unk4C = 0x3C;
        } else {
            D_8015A0A0.unk14->unk4C = 0;
        }
        D_8015A0A0.unk4 = 0;
        r = 0x18;
        if (D_8015829C == 100) {
            func_800173C0(0x7D);
        }
        D_80090B94 += D_80158160;
        func_800E4540_ovl1();
    } else {
        func_8012D2EC_ovl3(D_800A9460);
        r = D_800A9460;
    }
    k = -D_800A9460;
#ifdef TARGET_PC
    /* PC: as above. */
    D_800A3E31 = k;
#else
    D_800A1974.unk24BD = k;
#endif
    D_800A9461 = D_800A9460 - 2;
    return r;
}
