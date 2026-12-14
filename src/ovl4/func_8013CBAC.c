#include "common.h"

typedef struct Move {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    s8 unk1A;
    char pad1B[0x5];
    s32 unk20;
} Move;                                 /* 0x24 */
typedef struct Entry {
    s16 id;
    s16 types[4];
} Entry;
typedef struct Fixed {
    s16 id;
    s16 type;
    s16 index;
} Fixed;
typedef struct Derived {
    s16 id;
    s16 to;                             /* or minus the number of moves after id */
    s16 step;
} Derived;
typedef struct Bit {
    s16 id;
    s32 bit;
} Bit;
typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
    s32 unk38;
    u16 unk3C;
} Looks;
extern Entry *D_800442DC[2];
extern s16 D_800442E4[];
extern s16 *D_80045500[];
extern s16 D_8008FA70[][0x224];
#ifdef TARGET_PC
/* PC: D_8009FF90 is inside the object at D_8009FF78. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_8009FF78[];
#define D_8009FF90 ((s16 (*)[0x224])(D_8009FF78 + 0x18))
#else
extern s16 D_8009FF90[][0x224];
#endif
extern s8 D_800A5720[][0x224];
#ifdef TARGET_PC
/* PC: D_800AA090 is inside the object at D_800AA050. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800AA050[];
#define D_800AA090 ((Move (*)[0x224])(D_800AA050 + 0x40))
#else
extern Move D_800AA090[][0x224];
#endif
extern Fixed D_8014DCE0[];
extern Derived D_8014DD34[];
extern Bit D_8014DE2C[];
extern Bit D_8014DEB4[];
extern s16 D_80162A90[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016B344 */
extern Move *D_8016B344;
#endif
u64 bits_read(u8 *, s32, s32);

/* unpacks the moves of man n */
void func_8013CBAC(s32 n, u8 *stream, Looks *looks) {
    s16 *order;
    Move *moves;
    Entry *entry;
    u64 val;
    u64 mask;
    u32 flags;
    s32 bits;
    s32 count;
    s32 move;
    s32 index;
    s32 id;
    s32 i;
    s32 j;

    for (i = 0; i < 0x224; i++) {
        D_800AA090[n][i].unk0 = 0;
        D_800AA090[n][i].unk2 = 0;
        D_800AA090[n][i].unk4 = 0;
        D_800AA090[n][i].unk6 = 0;
        D_800AA090[n][i].unk7 = 0;
        D_800AA090[n][i].unk8 = 0;
        D_800AA090[n][i].unk9 = 0;
        D_800AA090[n][i].unkA = 0;
        D_800AA090[n][i].unkB = 0;
        D_800AA090[n][i].unkC = 0;
        D_800AA090[n][i].unkD = 0;
        D_800AA090[n][i].unkE = 0;
        D_800AA090[n][i].unkF = 0;
        D_800AA090[n][i].unk10 = 0;
        D_800AA090[n][i].unk11 = 0;
        D_800AA090[n][i].unk12 = 0;
        D_800AA090[n][i].unk13 = 0;
        D_800AA090[n][i].unk14 = 0;
        D_800AA090[n][i].unk15 = 0;
        D_800AA090[n][i].unk16 = 0;
        D_800AA090[n][i].unk17 = 0;
        D_800AA090[n][i].unk18 = 0;
        D_800AA090[n][i].unk19 = 0;
        D_800AA090[n][i].unk1A = 0;
        D_800AA090[n][i].unk20 = 0;
        D_800A5720[n][i] = 0;
        D_8008FA70[n][i] = 0;
        D_8009FF90[n][i] = 0;
    }
    order = D_80162A90;
    moves = D_8016B344;
    if (looks->unk34 & 2) {
        entry = D_800442DC[1];
    } else {
        entry = D_800442DC[0];
    }
    bits_read(NULL, 0, 0);
    while (entry->id != -1) {
        bits = 0;
        for (i = 0; i < 4; i++) {
            if (bits < D_800442E4[entry->types[i]]) {
                bits = D_800442E4[entry->types[i]];
            }
        }
        val = bits_read(stream, bits + 5, 1);
        mask = 0;
        for (i = 0; i < bits; i++) {
            mask <<= 1;
            mask |= 1;
        }
        move = D_80045500[entry->types[(val >> bits) & 3]][val & mask];
        D_8008FA70[n][entry->id] = move;
        index = order[move];
        D_8009FF90[n][entry->id] = index;
        D_800AA090[n][entry->id] = moves[index];
        flags = val >> (bits + 2);
        if (flags & 4) {
            D_800AA090[n][entry->id].unk20 |= 0x8000;
        }
        entry++;
    }
    for (i = 0; D_8014DCE0[i].id != -1; i++) {
        move = D_80045500[D_8014DCE0[i].type][D_8014DCE0[i].index];
        D_8008FA70[n][D_8014DCE0[i].id] = move;
        index = order[move];
        D_8009FF90[n][D_8014DCE0[i].id] = index;
        D_800AA090[n][D_8014DCE0[i].id] = moves[index];
    }
    for (i = 0; D_8014DD34[i].id != -1; i++) {
        if (D_8014DD34[i].to > 0) {
            move = D_8008FA70[n][D_8014DD34[i].id] + D_8014DD34[i].step;
            D_8008FA70[n][D_8014DD34[i].to] = move;
            index = order[move];
            D_8009FF90[n][D_8014DD34[i].to] = index;
            D_800AA090[n][D_8014DD34[i].to] = moves[index];
        } else {
            id = D_8014DD34[i].id;
            move = D_8008FA70[n][id];
            j = D_8014DD34[i].to;
            do {
                id++;
                move += D_8014DD34[i].step;
                D_8008FA70[n][id] = move;
                index = order[move];
                D_8009FF90[n][id] = index;
                D_800AA090[n][id] = moves[index];
                j++;
            } while (j < 0);
        }
    }
    count = 0;
    for (i = 0; i < 0x124; i++) {
        if (D_800AA090[n][i].unk20 & 0x1E00) {
            D_800A5720[n][i] = count;
            move = D_8008FA70[n][i] + 1;
            D_8008FA70[n][count + 0x124] = move;
            index = order[move];
            D_8009FF90[n][count + 0x124] = index;
            D_800AA090[n][count + 0x124] = moves[index];
            count++;
            if (count >= 0x100) {
                break;
            }
        }
    }
    for (i = 0; D_8014DE2C[i].id != -1; i++) {
        if (D_8008FA70[n][D_8014DE2C[i].id] != 0) {
            looks->unk3C |= D_8014DE2C[i].bit;
        }
    }
    for (i = 0; D_8014DEB4[i].id != -1; i++) {
        if (D_8008FA70[n][D_8014DEB4[i].id] != 0) {
            looks->unk38 |= D_8014DEB4[i].bit;
        }
    }
    if (D_800AA090[n][0xEB].unk20 & 8) {
        looks->unk38 |= 1;
    }
    if (D_800AA090[n][0x109].unk20 & 0x20) {
        looks->unk38 |= 4;
    }
    if (D_800AA090[n][0x10A].unk20 & 0x20) {
        looks->unk38 |= 8;
    }
}
