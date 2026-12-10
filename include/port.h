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
 * The display-list command (Gfx) and the address inside a command (DL_ADDR) come later, with the port's first display
 * lists: every game file that builds display lists still defines its own Gfx. */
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

#ifdef TARGET_PC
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
 * place where every resource it loads can be tracked, and later turned into the PC's byte order. */
void port_rom_read(void *dst, RomAddr src, u32 size);
void port_res_loaded(u32 id, void *buf, s32 size);

/* The game's heap on PC, implemented by the port; func_800007D4 and func_8000093C call them. The N64's heap cannot run
 * on a 64-bit PC as it is: its block header {next, size, magic} is 16 bytes there and 24 here, but func_800007D4 counts
 * the heap and each request in 16-byte units while it steps from block to block by a header's size, and the heap's
 * memory is a fixed N64 address (D_8016E000). port_heap_alloc returns a block of at least `bytes` bytes, aligned for
 * any type and filled with zeros (the N64 clears its whole heap before the first block), and stops the program when
 * the PC has no memory left. port_heap_free frees a block of port_heap_alloc. */
void *port_heap_alloc(u32 bytes);
void port_heap_free(void *block);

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
 *   itself, but a PC compiler's runtime may define the same names. */
#define sqrtf n64_sqrtf
#define bcopy port_bcopy
#define bzero port_bzero
#define strchr n64_strchr
#define ldiv n64_ldiv
#define lldiv n64_lldiv
#define __udivdi3 port_udivdi3
#define __umoddi3 port_umoddi3
#endif /* TARGET_PC */

#endif /* PORT_H */
