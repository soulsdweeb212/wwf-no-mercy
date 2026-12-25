/* port.h: what the game's C needs to build both for the N64 and for the PC port (Final Mutiny).
 * Adapted from include/port.h of the WCW/nWo Revenge decompilation (its port-groundwork branch, written for Turnbuckle
 * Dive), with No Mercy's own names.
 *
 * common.h includes this file at its end, after the types it uses, so every game file that includes common.h sees it.
 * The PC build compiles the game files with TARGET_PC defined; build.py, the N64 build, never defines it.
 * - On N64 every macro here stands for the original code (READ_BE32(p) is *(u32 *)(p), and so on) and the only other
 *   item is one typedef, so the compiler produces the same code and the ROM stays byte-identical.
 * - Under TARGET_PC the same names do the 64-bit, little-endian equivalent, and the PC-only part at the end renames the
 *   functions of the game that have the name of a C library function.
 * Always test TARGET_PC, never __GNUC__: the N64's compiler (KMC GCC 2.7.2) defines __GNUC__ too.
 * The PC's display-list command (Gfx) and the address inside a command (DL_ADDR) are defined below, PC only: a game
 * file that builds display lists keeps its own Gfx for the N64, behind #ifndef TARGET_PC. */
#ifndef PORT_H
#define PORT_H

#ifdef TARGET_PC
/* System headers go before the renames at the end of this file, which would otherwise rename their declarations too
 * (bzero in <strings.h>, for example). A game file that needs a system header includes it before common.h.
 * <stddef.h> gives game files offsetof, for their PC layout checks. It comes after common.h's NULL and replaces it with
 * its own, which is the same. */
#include <stddef.h>
#include <stdint.h>

/* Prints a printf-style message and stops the program. The port implements it; the PC code calls it where the N64
 * would hang or crash. */
_Noreturn void port_fatal(const char *fmt, ...);
#endif

/* uptr: an unsigned integer as wide as a pointer, for code that does arithmetic on addresses. The N64 code casts
 * pointers to u32; on a 64-bit PC that would cut the address in half. */
#ifdef TARGET_PC
typedef uintptr_t uptr;
#else
typedef u32 uptr;
#endif

/* READ_BE16, READ_BE32, READ_BE64: read a big-endian value, such as a field of a resource loaded from ROM. The N64 is
 * big-endian, so the game reads such a value with a plain *(u32 *)p; a PC is little-endian and would see its bytes
 * reversed. The PC versions put the value together one byte at a time, which also works at any alignment. */
#ifdef TARGET_PC
static inline u16 port_be16(const void *p) {
    const u8 *b = (const u8 *)p;
    return (u16)((b[0] << 8) | b[1]);
}
static inline u32 port_be32(const void *p) {
    const u8 *b = (const u8 *)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3];
}
static inline u64 port_be64(const void *p) {
    return ((u64)port_be32(p) << 32) | port_be32((const u8 *)p + 4);
}
#define READ_BE16(p) port_be16((const void *)(p))
#define READ_BE32(p) port_be32((const void *)(p))
#define READ_BE64(p) port_be64((const void *)(p))
/* WRITE_BE16, WRITE_BE32 (PC only): store a value in the N64's byte order, into data that stays big-endian on PC
 * (textures and palettes, which LibUltraShip's renderer reads big-endian). The N64 code stores such a value with a
 * plain assignment, so these are used only inside TARGET_PC blocks, and the N64 build has no form of them. */
static inline void port_write_be16(void *p, u16 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 8);
    b[1] = (u8)v;
}
static inline void port_write_be32(void *p, u32 v) {
    port_write_be16(p, (u16)(v >> 16));
    port_write_be16((u8 *)p + 2, (u16)v);
}
#define WRITE_BE16(p, v) port_write_be16((void *)(p), (u16)(v))
#define WRITE_BE32(p, v) port_write_be32((void *)(p), (u32)(v))
/* The PC code assumes a little-endian CPU, as the PCs the port runs on are (x86-64 Linux and Windows). Where the N64
 * code reads a value through a view of another width (a u64 as two u32, for example), its PC version is written for
 * that byte order. GCC and Clang, the compilers that build the game's C on PC, define __BYTE_ORDER__. */
_Static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__, "the PC code assumes a little-endian CPU");
#else
#define READ_BE16(p) (*(u16 *)(p))
#define READ_BE32(p) (*(u32 *)(p))
#define READ_BE64(p) (*(u64 *)(p))
#endif

/* PTR_TO_SLOT(p) and SLOT_TO_PTR(s): a pointer kept in a 4-byte field of a record whose layout other code depends on.
 * A 64-bit pointer does not fit there, so on PC the field holds a 32-bit handle, and the port's handle table turns
 * pointers into handles and back. On N64 both macros give back their argument. */
#ifdef TARGET_PC
/* The rules of handles on PC:
 * - A handle lives only in a 4-byte field whose width something outside its struct fixes: a field of a record that
 *   keeps its N64 layout, or a message in one of the game's message queues (4 bytes each). Every other record gets a
 *   PC layout with real pointers.
 * - A handle names an address, not an allocation: PTR_TO_SLOT gives the same handle for the same address every time,
 *   and a handle stays valid for the whole run (there is no release). A handle kept after its memory is freed means
 *   what the N64's stale 32-bit address meant.
 * - PTR_TO_SLOT(NULL) is 0 and SLOT_TO_PTR(0) is NULL. SLOT_TO_PTR of a value that PTR_TO_SLOT never gave stops the
 *   program (port_fatal), and so does a full table.
 * - A field that holds a handle is never stepped by arithmetic: code turns it into a pointer first and moves that.
 *   Never pass PTR_TO_SLOT the address of a local variable. */
u32 port_ptr_to_slot(void *p);
void *port_slot_to_ptr(u32 slot);
#define PTR_TO_SLOT(p) port_ptr_to_slot((void *)(p))
#define SLOT_TO_PTR(s) port_slot_to_ptr((u32)(s))
#else
#define PTR_TO_SLOT(p) (p)
#define SLOT_TO_PTR(s) (s)
#endif

/* SLOT_OF(T), SLOT_PTR(T, s) and PTR_SLOT(p): the same handles for a record that game files declare with a pointer
 * field and that keeps its N64 layout on the PC. They stand in lines that both builds read, because such fields are
 * used in hundreds of places:
 *
 *     typedef struct Task { u8 pad0[0x2C]; SLOT_OF(Man) man; } Task;     N64: Man * man;
 *     hp = SLOT_PTR(Man, task->man)->hp;                                 N64: hp = task->man->hp;
 *     task->man = PTR_SLOT(other);                                       N64: task->man = other;
 *
 * On the N64 each stands for exactly the original text, which tools/port_check.py proves: it puts that text back and
 * compares it with the original. On the PC the field is a u32: following it without SLOT_PTR does not compile. But
 * arithmetic on it, a comparison with another number and a call of a function without a prototype do compile, and would
 * use the handle's number, so each needs the macro too. Each macro with its arguments stands on one line, and s is a
 * plain field or element (no operator around it). */
#ifdef TARGET_PC
#define SLOT_OF(T) u32
#define SLOT_PTR(T, s) ((T *)port_slot_to_ptr(s))
#define PTR_SLOT(p) port_ptr_to_slot((void *)(p))
#else
#define SLOT_OF(T) T *
#define SLOT_PTR(T, s) s
#define PTR_SLOT(p) p
#endif

#ifdef TARGET_PC
/* ---- PC only: display lists ----
 * Gfx: one display-list command. Adapted from the Revenge decompilation's port.h.
 * - On N64 a command is two u32 words, 8 bytes. Each game file that builds display lists defines its own type for it,
 *   in one of seven spellings: Gfx in most files, Gfx96, GfxD8C, a union of two words, and others.
 * - On PC a command is two pointer-wide words, 16 bytes, laid out like LibUltraShip's Gfx. The second word can then
 *   hold a whole pointer, and a list that the game builds can be handed to Fast3D (LibUltraShip's renderer) as it is.
 * - Game files never include LibUltraShip's headers, whose Gfx would clash with theirs. A game file that defines a
 *   type named Gfx keeps it behind #ifndef TARGET_PC once it compiles for the PC, and uses this one there.
 * - A word holds a 32-bit command word: game code that writes one on PC casts it to u32 first, so that a negative int
 *   such as -0x604 becomes 0xFFFFF9FC there too, as on N64, not a 64-bit value. */
typedef struct Gfx {
    uintptr_t w0;
    uintptr_t w1;
} Gfx;
_Static_assert(sizeof(Gfx) == 16, "Gfx must be 16 bytes, like LibUltraShip's Gfx on a 64-bit PC");

/* DL_ADDR(p): the address of display-list data (another display list, vertices, a texture, a palette) as a command
 * word holds it, PC only. The N64 code writes the physical address: the pointer minus 0x80000000. On PC the word holds
 * the pointer itself, so it must be even: Fast3D reads a word with bit 0 set as a segmented address, takes its bits 24
 * and up as a segment number and looks that up in its table of 16 segments (Interpreter::SegAddr in LibUltraShip's
 * src/fast/interpreter.cpp). An odd address stops the program instead. Adapted from the Revenge decompilation. */
static inline uintptr_t port_dl_addr(const void *p) {
    if ((uintptr_t)p & 1) {
        port_fatal("DL_ADDR: odd address %p", p);
    }
    return (uintptr_t)p;
}
#define DL_ADDR(p) port_dl_addr((const void *)(p))

/* port_dl_write_addr(command, word0, address): writes one display-list command whose second word holds an address
 * (another display list to call, vertices, a texture, a palette), PC only. word0 is the first word as the N64 code
 * writes it (G_DL 0xDE..., G_VTX 0x04..., G_SETTIMG 0xFD...); address goes through DL_ADDR above. The N64 code writes
 * such a command with its own macro and the address as a number; a PC block calls this instead, one command a line,
 * with a comment that names the command. */
static inline void port_dl_write_addr(Gfx *command, u32 word0, const void *address) {
    command->w0 = word0;
    command->w1 = DL_ADDR(address);
}

/* ---- PC only: the ROM loader and the heap ---- */

/* A ROM address: an offset into the cartridge image, which the N64 code hands to the PI DMA. On PC the port keeps the
 * checked ROM in memory and port_rom_read copies from it. A RomAddr is never a host pointer. */
typedef u32 RomAddr;

/* The resource descriptor that func_80003BD0 writes and func_80003C94 returns. On N64 it is four s32s, and the first
 * two hold ROM addresses; on PC those two are RomAddr, and the record stays 16 bytes. */
typedef struct {
    RomAddr start; /* ROM address of the resource's data */
    RomAddr end;   /* ROM address where the next resource starts */
    s32 size;      /* size in RAM once loaded (unpacked) */
    s32 packed;    /* end - start if the resource is LZSS-compressed in ROM, else 0 */
} ResDesc;
_Static_assert(sizeof(ResDesc) == 16, "ResDesc must stay 16 bytes, like the N64 descriptor");

/* ROM addresses the PC code uses in place of the decompilation's ROM symbols (build.json), which the PC build does
 * not link: on PC, ROM data is reached only by offset, through port_rom_read. */
#define ROM_RES_BASE     0x001BD150u /* D_1BD150: the resources' data; the table's offsets count from here */
#define ROM_RES_TABLE    0x016C31D8u /* D_16C31D8: the resource table, a big-endian u32 per id, plus one */
#define ROM_RES_TABLE_SZ 0x1300Cu    /* its size in bytes */
#define RES_COUNT        0x4C02u     /* resource ids run from 1 to RES_COUNT */

/* Implemented by the port. port_rom_read copies size bytes of the checked ROM, starting at src, to dst; a range
 * outside the ROM stops the program. func_80003C94 calls port_res_loaded once a whole resource is in RAM: the one
 * place where every resource it loads can be tracked, and later turned into the PC's byte order. It calls
 * port_res_read first: when the port runs from the game's archive instead of the ROM, port_res_read gives the
 * resource's size bytes as they are once unpacked and returns 1; otherwise it returns 0 and the loader reads the ROM. */
void port_rom_read(void *dst, RomAddr src, u32 size);
void port_res_loaded(u32 id, void *buf, s32 size);
s32 port_res_read(u32 id, void *buf, s32 size);

/* The game's heap on PC, implemented by the port; func_800007D4 and func_8000093C call them. The N64's heap cannot run
 * on a 64-bit PC as it is: its block header {next, size, magic} is 16 bytes there and 24 here, but func_800007D4 counts
 * the heap and each request in 16-byte units while it steps from block to block by a header's size, and the heap's
 * memory is a fixed N64 address (D_8016E000). port_heap_alloc returns a block of at least `bytes` bytes, aligned for
 * any type and filled with zeros (the N64 clears its whole heap before the first block), and stops the program when
 * the PC has no memory left. port_heap_free frees a block of port_heap_alloc. */
void *port_heap_alloc(u32 bytes);
void port_heap_free(void *block);

/* Loading an overlay on PC, implemented by the port; func_8000073C calls it. row is the overlay's row of the overlay
 * table, nine words: where it starts and ends in the ROM, the N64 address it is loaded at, and where its code, its data
 * and its variables that start as zeros begin and end in N64 memory. The overlay's code is part of the PC program, so
 * this only gives the overlay's variables the values that the N64's load gives them: those of the ROM, and zeros. */
void port_overlay_load(const s32 *row);

/* Which overlay is loaded in a slot, implemented by the port. The N64 loads overlays into two slots: slot 1 at
 * 0x800D9960 holds overlay 1 or overlay 4, slot 2 at 0x80106760 holds overlay 2, 3 or 5 beside overlay 1. Overlay 4 is
 * so large that it fills both, so while it is loaded the answer for slot 2 is 0. Game code that calls an address where
 * several overlays have a function (the loaded overlay's entry, func_800007AC) asks this and calls that overlay's
 * function by name. */
#define PORT_SLOT_1 1
#define PORT_SLOT_2 2
s32 port_loaded_overlay(s32 slot);
/* port_match_man_port: the controller port that man reads in the match: overlay 4's D_8016B9D0[man], one 32-bit
 * number for each man. Call it only while overlay 4 is loaded (port_loaded_overlay(PORT_SLOT_1) == 4): the main
 * program's func_80017780 reads it to start a rumble, and overlay 2 can reach that code while D_8016B9D0's address is
 * overlay 2's own memory (the PC then starts no rumble; decided 2026-12-19). The port implements it (step 16, B-port). */
s32 port_match_man_port(s32 man);

/* ---- PC only: the layouts of game records that hold addresses ----
 * On N64 an address field is 4 bytes, on PC 8, so in these records every field from the first address on moves. Game
 * files read each record through views of their own; on PC those views follow the layouts here, which _Static_assert
 * lines in the files check. */

/* The display record of one model part, 0x34 bytes on N64 and 0x58 on PC. func_8000C398 loads a mesh into it, and
 * func_8000BEB0, func_8000F278, func_8000C8CC and func_8000E784 build its display lists and load its texture. */
typedef struct ModelPart {
    s8 loaded;   /* N64 +0x00: func_8000C398 sets it to 1, func_8000C4FC clears it */
    s8 triCount; /* +0x01: the mesh's triangles (its byte 2) */
    s8 vtxCount; /* +0x02: the mesh's vertices (its byte 1 without bit 7) */
    s8 firstVtx; /* +0x03: the first vertex the material list's cull command (func_8000F278) covers */
    s8 unk4;     /* +0x04: the high half of the mesh's byte 3 */
    s8 unk5;     /* +0x05: its low half */
    u8 unk6;     /* +0x06: bit 7 of the mesh's byte 1; func_8000E784 picks its colour combiner by it */
    u8 pad7;
    s16 texWidth;  /* +0x08: 1 << the texture's masks (func_8000E784) */
    s16 texHeight; /* +0x0A: 1 << its maskt */
    s32 texSize;   /* +0x0C: the bytes allocated for tex (func_8000C8CC) */
    void *block;   /* +0x10: the heap block that holds vtx, dl and tri (func_8000C314) */
    void *vtx;     /* +0x14: the vertices, 16 bytes each */
    Gfx *dl;       /* +0x18: the material list, which ends with a branch to tri */
    Gfx *tri;      /* +0x1C: the triangle list */
    u8 *tex;       /* +0x20: the texture: an 8-byte header, then the texels */
    u16 *pal;      /* +0x24: its palette, RGBA16 entries in the N64's byte order */
    struct WorkBlock *unk28; /* +0x28, +0x2C: two work blocks (func_8000D284) */
    struct WorkBlock *unk2C;
    struct ModelPool *pool; /* +0x30: the pool the vertices and lists come from (func_8000C398); NULL: the heap */
} ModelPart;
_Static_assert(sizeof(ModelPart) == 0x58, "ModelPart's PC layout");

/* A pool of vertices and commands that model parts take theirs from (16 bytes on N64): func_80010980 hands out
 * vertices, func_800109E8 commands, each from the next unused one, and each gives NULL once the pool runs out. The
 * N64 counts the commands in 8-byte units; on PC they are port.h's 16-byte Gfx. */
typedef struct ModelPool {
    u8 *vtx;     /* N64 +0x00: the vertices, 16 bytes each */
    u16 vtxCap;  /* +0x04: how many there are */
    u16 vtxUsed; /* +0x06: how many are handed out */
    Gfx *cmd;    /* +0x08: the commands */
    u16 cmdCap;  /* +0x0C */
    u16 cmdUsed; /* +0x0E */
} ModelPool;
_Static_assert(sizeof(ModelPool) == 0x20, "ModelPool's PC layout");

/* An effect sprite's two buffers (8 bytes on N64, the entries of D_80088198): func_8000F944 loads a texture and a
 * palette into them, and func_80023250 builds the sprite's material list from them. */
typedef struct SpritePair {
    u8 *tex;  /* the texture: an 8-byte header, then 4-bit texels */
    u16 *pal; /* its 16-entry palette, in the N64's byte order */
} SpritePair;

/* The records that a scene is drawn from. Game files declare them under many names, with N64 offsets; on the PC each
 * has this one layout, because its addresses take 8 bytes. A file reaches a field by its name here, never by a number,
 * and steps through an array by the type.
 * SceneNode, 0xDC bytes on the N64: a transform in a tree, with what it draws. */
typedef struct SceneNode {
    struct SceneNode *parent; /* N64 +0x00 */
    struct SceneNode *child;  /* +0x04: the first child */
    struct SceneNode *next;   /* +0x08: the next sibling */
    void *vtx;                /* +0x0C: the vertices; func_800017D0 computes their centre from them */
    Gfx *dl;                  /* +0x10: the display list, copied into the work block */
    struct WorkBlock *work;   /* +0x14: the first of a chain of work blocks */
    u8 unk18;                 /* +0x18 */
    u8 unk19;                 /* +0x19 */
    u8 unk1A;                 /* +0x1A */
    s8 unk1B;                 /* +0x1B */
    f32 local[4][4];          /* +0x1C: against the parent */
    f32 world[4][4];          /* +0x5C */
    f32 unk9C[4][4];          /* +0x9C */
} SceneNode;
_Static_assert(sizeof(SceneNode) == 0xF8, "SceneNode's PC layout");

/* WorkBlock, 0xB8 bytes on the N64 (the entries of D_80060B90): what func_800028B4 draws for a node. */
typedef struct WorkBlock {
    s32 key;                /* N64 +0x00 */
    struct SceneNode *node; /* +0x04: the node it belongs to */
    struct WorkBlock *next; /* +0x08: the next of the node's chain */
    f32 unkC[6];            /* +0x0C to +0x20 */
    f32 unk24;              /* +0x24 */
    f32 unk28;              /* +0x28: func_80002400 sorts by it */
    s16 vtxCount;           /* +0x2C */
    s16 firstVtx;           /* +0x2E */
    void *vtx;              /* +0x30 */
    Gfx *dl;                /* +0x34 */
    f32 mtx[2][16];         /* +0x38: a matrix for each of the two frames, in the N64's 0x40 bytes */
} WorkBlock;
_Static_assert(sizeof(WorkBlock) == 0xD0, "WorkBlock's PC layout");

/* FrameRecord, 8 bytes on the N64 (D_80158EB0's entries, for one): a frame buffer and the perspective's scale. */
typedef struct FrameRecord {
    void *buffer;  /* N64 +0x00 */
    u16 perspNorm; /* +0x04 */
} FrameRecord;
_Static_assert(sizeof(FrameRecord) == 0x10, "FrameRecord's PC layout");

/* GfxBuffer, 0x2F58 bytes on the N64 (the two that D_8005D8E0 holds): the commands of a display list, and behind them
 * the task that func_80002DE4 sends it with (Nintendo's OSScTask, with its OSTask) and the task's done message. There is
 * room for as many commands as on the N64, 0x2EE0 bytes of 8 each there. */
typedef struct GfxTask {
    struct GfxTask *next; /* N64 +0x00 */
    s32 state;            /* +0x04 */
    s32 flags;            /* +0x08 */
    void *framebuffer;    /* +0x0C */
    struct {
        u32 type, flags;
        u32 *ucode_boot; u32 ucode_boot_size;
        u32 *ucode; u32 ucode_size;
        u32 *ucode_data; u32 ucode_data_size;
        u32 *dram_stack; u32 dram_stack_size;
        u32 *output_buff; u32 *output_buff_size;
        void *data_ptr; u32 data_size;
        void *yield_data_ptr; u32 yield_data_size;
    } task;               /* +0x10 */
    void *doneQueue;      /* +0x50: the message queue that gets doneMsg */
    s16 *doneMsg;         /* +0x54 */
} GfxTask;
typedef struct GfxBuffer {
    Gfx list[0x2EE0 / 8]; /* N64 +0x0000 */
    GfxTask task;         /* +0x2EE0 */
    s16 done;             /* +0x2F38: what doneMsg points at */
} GfxBuffer;

/* ---- PC only: the game's functions that have the name of a C library function ----
 * The game defines these itself (src/main/NAME.c), and its files call them by these names. Each name is renamed in
 * every game file: calls, declarations and the game's own definition alike (src/main/bcopy.c then defines
 * port_bcopy). Under its own name, a game definition would clash with the C library's function of that name, or
 * quietly stand in for it, for the program's other code too (LibUltraShip's renderer calls sqrtf); and a game call
 * could reach the library's function by mistake, which may differ from the N64's.
 * - sqrtf: libultra's (src/main/sqrtf.c, one sqrt.s instruction), called by name from 16 files. sqrtf.c does not
 *   include common.h, so it renames itself the same way.
 * - bcopy, bzero: libultra's (src/main/bcopy.c, bzero.c), called from 102 and 91 files. A compiler can turn
 *   memset(p, 0, n) into a call to bzero, so a PC bzero written with memset could otherwise call itself.
 * - strchr, ldiv, lldiv: the C library parts of libultra's printf (src/main/_Printf.c calls strchr, _Ldtob.c calls
 *   ldiv, _Litob.c calls lldiv). No Mercy's ldiv and lldiv return the game's own structs.
 * - __udivdi3, __umoddi3: the N64 compiler's runtime routines for unsigned 64-bit division and remainder
 *   (src/main/__udivdi3.c, __umoddi3.c). The N64's compiler calls them for 64-bit '/' and '%'; a PC divides by
 *   itself, but a PC compiler's runtime may define the same names.
 * - osCartRomInit, osInvalDCache: libultra's, the only other functions of the N64's system library that the game's
 *   files call by the library's own names. The port supplies its versions, and LibUltraShip defines functions of the
 *   same names for itself. */
#define sqrtf n64_sqrtf
#define bcopy port_bcopy
#define bzero port_bzero
#define strchr n64_strchr
#define ldiv n64_ldiv
#define lldiv n64_lldiv
#define __udivdi3 port_udivdi3
#define __umoddi3 port_umoddi3
#define osCartRomInit port_osCartRomInit
#define osInvalDCache port_osInvalDCache
#endif /* TARGET_PC */

#endif /* PORT_H */
