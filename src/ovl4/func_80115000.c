/* func_80115000 - name: placeMen() (inferred name)
 *
 * At a match's start it sets each man up: his role bits (man +0xE9), where he stands and whom he faces. When an area
 * change is under way (D_8016B598 bit 2) it only puts the men at the new area's entry points.
 *
 * Who plays each man:
 *   - man +0xE9 bit 0x08, "the computer plays him", is set when bit D_80146440[slot] (1, 2, 4, 8) of the match flags
 *     D_80097EC0 is set. (In 0x22000 matches also for a teammate who shares a controller.) At frame 1 +0xE9 is 0x18
 *     for a computer man and 0x10 for a played one, the same in Project64 and the PC port.
 *   - D_8016B9D0[slot] (func_80113E30) becomes the port to read: controller minus 1, and below 0 (the computer) becomes
 *     0. So a computer man reads port 0. In 0x1000 matches without 0x80000 and 0x400000, slots 2 and 3 are then set to
 *     ports 2 and 3. In 0xC000 matches the computer's men get ports above the highest controller instead, one each.
 *   - Seen in Project64: D_80097EC0 = 0x1002 and D_800A6028 = 1, 0, -1, -1 give ports 0, 0, 2, 3 at frame 1; 0x1000
 *     with 1, 2, -1, -1 gives 0, 1, 2, 3.
 * Terms: slot = one of the four men of a match, 0 to 3, index into D_80159990 (0x358 bytes each); port = a controller
 * socket, 0 to 3 (controller 1 is port 0). */
#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 x, z; } Point;
typedef struct { s16 x, z, angle; } Entry;
typedef struct Man {
    char pad0[8];
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
    char pad84[8];
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    s16 unkA0;
    char padA2[8];
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    char padB0[0x20];
    s16 unkD0;
    char padD2[6];
    u16 unkD8;
    char padDA[0xE];
    u8 unkE8;
    u8 unkE9;
    char padEA[5];
    u8 unkEF;
    char padF0;
    u8 unkF1;
    char padF2;
    u8 unkF3;
    char padF4[4];
    u8 unkF8;
    char padF9[3];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x178];
    Vec3 unk288;
    char pad294[0xC4];
} Man;                                  /* 0x358 */
/* what one man did in the matches: by the player, by the computer */
typedef struct Rec {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s32 unk18;
} Rec;                                  /* 0x1C */
typedef struct { char pad0[0x244C]; Rec unk244C[4]; } S800A1974;
typedef struct { char pad0[0x28]; s32 unk28[2]; } S800AA050;

extern Man D_80159990[];
#ifdef TARGET_PC
/* PC: D_800A1974 names an address before the object at D_800A3DC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_800A3DC0[];
#define D_800A1974 (*(S800A1974 *)((uptr)D_800A3DC0 - 0x244C))
#else
extern S800A1974 D_800A1974;
#endif
extern S800AA050 D_800AA050;
extern s32 D_800457AC;
extern s32 D_80097EC0;
extern u8 D_8009ED20[];
extern s32 D_800A8958[];
extern s32 D_800A9950;
extern s32 D_8014636C[];
extern Entry D_8014638C[];
extern s32 D_80146440[];
extern s32 D_80146450[];
extern Point D_80146460[];
extern s8 D_80146470[];
extern u16 D_801465C0[];
extern s32 D_8014D1E8[];
extern s32 D_80159210;
extern s32 D_80159214;
extern s32 D_80159608[4];
extern s32 D_80159628;
extern s32 D_8016B348;
extern s16 D_8016B570[];
extern u8 D_8016B598;
extern u16 D_8016B650;
extern s32 D_8016B9D0[];

void func_800159FC(s16, s16);
void func_8001A6AC(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EB704 */
void func_800EB6D4(Man *, s32);
void func_800EB704(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC484 */
void func_800EC484(Man *, s32);
#endif
s32 func_800ECA54(s32);
void func_80114DBC(s32, s32, s32);
void func_80115E54(Man *);
void func_80116378(s32);
s32 func_8012DFF4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
s32 func_8012EC28(Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 and func_80131C40 */
Vec3 *func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
f32 func_80131C40(Man *, s32);
#endif

void func_80115000(void) {
    Vec3 offset;
    Vec3 delta;
    Man *man;
    s32 i;
    s32 n;
    s32 place;
    Rec *rec;

    if (D_8016B598 & 2) {
        place = D_80159628;
        if (place < 10) {
            place = 0;
        } else if (place < 21) {
            if (place < 20) {
                if (D_8016B348 >= 20) {
                    place += 1;
                } else {
                    place -= 9;
                }
            } else {
                place = D_8016B348;
                if (place < 20) {
                    place = 25;
                } else {
                    place += 5;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_80159608[i] != -1) {
                man = &D_80159990[D_80159608[i] & 0xFF];
                if (man->unkA0 != -1) {
                    man->unk82 = 4;
                    man->unkEF = 0;
                    man->unk8C &= 0x7FFF;
                    func_80116378(man->unk9E);
                    if (man->unkF3 & 2) {
                        func_8001A6AC(man->unk9E);
                    }
                    man->unkFC.x = D_8014638C[place].x;
                    man->unkFC.z = D_8014638C[place].z;
                    man->unkFC.y = 0.0f;
                    man->unk10C = D_8014638C[place].angle;
                    if (D_80159608[i] & 0x100) {
                        func_800EB704(man, 0xBE);
                        func_8012EAC4(man->unk10C, func_80131C40(man, 8), &man->unk288);
                        man->unk18 = 1;
                        man->unkD0 = 20;
                    } else if (D_80159608[i] & 0x200) {
                        func_800EB704(man, 0xBE);
                        func_8012EAC4(man->unk10C, 9.0f, &man->unk288);
                        man->unk10C = func_8012E13C(man->unk10C, 0x800);
                        man->unk18 = 3;
                        man->unkD0 = 4;
                    } else if (D_80159608[i] & 0x400) {
                        func_800EB704(man, 0xBE);
                        offset.x = -45.0f;
                        offset.y = 0.0f;
                        offset.z = 50.0f;
                        func_8012E374(&D_80159990[D_80159608[i - 1] & 0xFF].unkFC, &offset, D_80159990[D_80159608[i - 1] & 0xFF].unk10C, &man->unkFC);
                        man->unk288 = D_80159990[0].unk288;
                        man->unk18 = 5;
                        man->unkD0 = 4;
                    } else if (man->unk14 == 0xA3) {
                        if (man->unk18 < 15) {
                            func_800EB6D4(man, 0xA3);
                            if (D_80097EC0 & 0x21000) {
                                man->unk18 = 13;
                            } else if (!(D_800A9950 & 0x40000)) {
                                man->unk18 = 4;
                            }
                            func_8012EAC4(func_8012E13C(man->unk10C, 0x800), 200.0f, &delta);
                            func_8012EE14(&man->unkFC, &delta, &man->unkFC);
                        } else {
                            D_8016B650 &= 0xFFF0;
                            if (D_80097EC0 & 0x4000) {
                                man->unkF1 |= 0x10;
                            }
                            func_800EB704(man, 1);
                        }
                    } else {
                        func_800EB704(man, 1);
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && D_80159990[D_80159990[i].unk8].unk14 == 0xA3) {
                func_800EC484(&D_80159990[i], 1);
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkA0 != -1 && D_80159990[i].unk14 != 0xBE) {
                D_80159990[i].unk10C = func_8012EA9C(&D_80159990[i].unkFC, &D_80159990[D_80159990[i].unk8].unkFC);
            }
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        man = &D_80159990[i];
        func_80114DBC(i, D_8016B570[i], 0);
        while (!func_800ECA54(i)) {
        }
        if (D_80097EC0 & D_80146440[i]) {
            man->unkE9 |= 8;
        }
        if (D_80097EC0 & D_8014636C[i]) {
            man->unkE9 |= 0x20;
        }
        if (D_80097EC0 & D_80146450[i]) {
            man->unkE9 |= 4;
        }
        if (D_80097EC0 & 0x1000) {
            if (man->unkE9 & 4) {
                man->unk82 |= 1;
                man->unkFC.x = -80.0f;
                man->unkFC.z = 80.0f;
                man->unk10C = 0x71C;
                man->unk8 = 0;
                man->unkC = i;
            } else if (man->unkE9 & 2) {
                man->unk82 |= 4;
                man->unkFC.x = 0.0f;
                man->unkFC.y = 0.0f;
                man->unkFC.z = 1500.0f;
                man->unk8 = (i & 1) ^ 1;
                man->unkC = i & 1;
            } else if (man->unkE9 & 1) {
                man->unk82 |= 4;
                man->unkFC.x = D_80146460[i].x;
                man->unkFC.z = D_80146460[i].z;
                man->unkFC.y = 0.0f;
                man->unk8 = i & 1;
                man->unkC = i & 1;
            } else {
                man->unkE9 |= 0x10;
                func_80115E54(man);
                man->unk8 = i ^ 1;
                if (D_80097EC0 & 0x90000) {
                    man->unkC = i;
                } else {
                    man->unkC = i | 2;
                }
            }
        }
        if (D_80097EC0 & 0xC000) {
            if (man->unkE9 & 4) {
                man->unk82 |= 1;
                man->unkFC.x = 100.0f;
                man->unkFC.z = -100.0f;
                man->unk10C = -0x200;
                man->unk8 = 0;
                man->unkC = i;
            } else {
                man->unkE9 |= 0x10;
                func_80115E54(man);
                if (D_80097EC0 & 0x4000) {
                    man->unk8 = i ^ 3;
                } else {
                    man->unk8 = D_80146470[i];
                }
                man->unkC = i;
            }
        }
        if (D_80097EC0 & 0x22000) {
            if (man->unkE9 & 4) {
                man->unk82 |= 1;
                man->unkFC.x = 100.0f;
                man->unkFC.z = -100.0f;
                man->unk10C = -0x200;
                man->unk8 = 0;
                man->unkC = i;
            } else if (man->unkE9 & 2) {
                man->unk82 |= 4;
                man->unkFC.x = 0.0f;
                man->unkFC.y = 0.0f;
                man->unkFC.z = 1500.0f;
                man->unk8 = 0;
                man->unkC = i ^ 1;
            } else {
                man->unkC = i ^ 1;
                if (i == 2 && (D_80097EC0 & 0x20000)) {
                    man->unkC = i;
                }
                func_80115E54(man);
                if (D_800A9950 & 0x40) {
                    man->unkE9 |= 0x10;
                    man->unk8 = i ^ 2;
                    if (i == 1 && (D_80097EC0 & 0x20000)) {
                        man->unk8 = 2;
                    }
                } else {
                    if (!(i & 1)) {
                        man->unkE9 |= 0x10;
                    }
                    man->unk8 = (i & 2) ^ 2;
                }
            }
            if (D_800A9950 & 0x40) {
                if ((i & 1) && D_8016B9D0[i] == D_8016B9D0[i ^ 1]) {
                    man->unkE9 |= 8;
                }
            } else {
                if (!(man->unkE9 & 0x10) && D_8016B9D0[i] == D_8016B9D0[i ^ 1]) {
                    man->unkE9 |= 8;
                }
            }
        }
        func_80116378(i);
    }
    for (i = 0; i < 4; i++) {
        man = &D_80159990[i];
        if (man->unk82 & 2) {
            man->unk10C = D_8014D1E8[func_8012EC28(&man->unkFC)];
        } else if (!(man->unkE9 & 4)) {
            man->unk10C = func_8012EA9C(&man->unkFC, &D_80159990[man->unk8].unkFC);
        }
    }
    if (D_80097EC0 & 0x1000) {
        for (i = 2; i < 4; i++) {
            n = i & 1;
            if (D_80159990[i].unkE9 & 2) {
                D_80159990[n].unkD8 = D_80159990[i].unkA0;
                D_80159990[n].unkC = n;
                D_80159990[i].unkA0 = -1;
                D_80159990[i].unkE8 = D_800A8958[i];
                if (D_800AA050.unk28[n] != 0) {
                    D_8016B650 |= D_801465C0[n];
                }
                func_800159FC(i, 0);
            }
        }
    }
    if (D_80097EC0 & 0x20000) {
        if (D_80159990[3].unkE9 & 2) {
            D_80159990[2].unkD8 = D_80159990[3].unkA0;
            D_80159990[3].unkA0 = -1;
            D_80159990[3].unkE8 = D_800A8958[3];
            if (D_800AA050.unk28[1] != 0) {
                D_8016B650 |= 0x40;
            }
            func_800159FC(3, 0);
        }
    }
    if (D_80097EC0 & 0x4000) {
        if (D_80097EC0 & 0x4000000) {
            for (i = 0; i < 4; i++) {
                if (D_8009ED20[4 + i] == 1) {
                    D_80159990[i].unkF1 |= 4;
                }
            }
        } else {
            D_80159214 = 4;
            D_80159210 = D_800457AC;
        }
    }
    if (D_80097EC0 & 0x2000000) {
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkE9 & 0x10) {
                D_80159990[i].unkAA = func_8012DFF4() & 0xFF;
                D_80159990[i].unkAC = D_80159990[i].unkAA;
                D_80159990[i].unkAE = func_8012DFF4() % 90 + 5;
            }
        }
    }
    if (D_80097EC0 & 0xC000) {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (D_8016B9D0[i] != 0 && n < D_8016B9D0[i]) {
                n = D_8016B9D0[i];
            }
        }
        n++;
        for (i = 0; i < 4; i++) {
            D_8016B9D0[i]--;
            if (D_8016B9D0[i] < 0) {
                D_8016B9D0[i] = n - 1;
                n++;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            D_8016B9D0[i]--;
            if (D_8016B9D0[i] < 0) {
                D_8016B9D0[i] = 0;
            }
        }
        if (D_80097EC0 & 0x1000) {
            if (!(D_80097EC0 & 0x80000)) {
                if (!(D_80097EC0 & 0x400000)) {
                    D_8016B9D0[2] = 2;
                    D_8016B9D0[3] = 3;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        /* empty in the ROM too */
    }
    if (D_80097EC0 & 0x4000) {
        for (i = 0; i < 4; i++) {
            rec = &D_800A1974.unk244C[i];
            if (D_80159990[i].unkE9 & 8) {
                rec->unk0 = 0;
                rec->unk1 = 1;
            } else {
                rec->unk0 = 1;
                rec->unk1 = 0;
            }
            rec->unk2 = 0;
            rec->unk3 = 0;
            rec->unk4 = 0;
            rec->unk5 = 0;
            rec->unk6 = 0;
            rec->unk7 = 0;
            rec->unk8 = 0;
            rec->unk9 = 0;
            rec->unkA = 0;
            rec->unkB = 0;
            rec->unkC = 0;
            rec->unkD = 0;
            rec->unkE = 0;
            rec->unkF = 0;
            rec->unk10 = 0;
            rec->unk11 = 0;
            rec->unk12 = 0;
            rec->unk13 = 0;
            rec->unk14 = 0;
            rec->unk15 = 0;
            rec->unk16 = 0;
            rec->unk17 = 0;
            rec->unk18 = D_80159990[i].unkF8;
        }
    }
}
