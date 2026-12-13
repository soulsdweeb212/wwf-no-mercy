/* func_80003754: starts a song, after stopping the one that is playing, unless the sound is shut down. Suggested
 * name: startSong(song).
 *
 *     if (D_80043626 != 0) return 0;           set by func_800036DC once all sound has been stopped
 *     if (song != 0) {
 *         func_800037BC(0);                    MusHandleStop(D_80043620, 0) if a song handle is held
 *         D_80043620 = func_80027214(song);    MusStartSong: the new song's handle
 *         D_80043624 = 0x80;                   the song volume that func_800039BC keeps (0 to 0x100)
 *     }
 *     return D_80043620;
 *
 * With song 0 it only returns the current handle. Setting D_80043624 calls no volume function, so it only records
 * the value; whether 0x80 is the volume the new song really plays at is not checked. Only caller: func_80017C64. */
#include "common.h"

s32 func_800037BC(s32);
#ifndef TARGET_PC /* on PC, func_80027214 is declared below: its parameter is an address */
s32 func_80027214(s32);
#endif
extern s32 D_80043620;
extern s16 D_80043624;
extern s16 D_80043626;

#ifdef TARGET_PC
/* PC: the song is an address, an s32 on the N64. */
s32 func_80027214(void *);

s32 func_80003754(void *arg0) {
#else
s32 func_80003754(s32 arg0) {
#endif
    if (D_80043626 != 0) {
        return 0;
    }
    if (arg0 != 0) {
        func_800037BC(0);
        D_80043620 = func_80027214(arg0);
        D_80043624 = 0x80;
    }
    return D_80043620;
}
