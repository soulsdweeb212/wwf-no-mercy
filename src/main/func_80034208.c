#include "common.h"

typedef struct Cmd {
    struct Cmd *next;
    char pad4[0xC];
    s32 unk10;
} Cmd;
typedef struct Player {
    Cmd *unk0;
    char pad4[0x1C];
    s32 unk20;
} Player;

/* the entry of the list that is due first */
s32 func_80034208(Player *player, Cmd **found) {
    s32 best;
    Cmd *cmd;

    *found = NULL;
    best = 0x7FFFFFFF;
    for (cmd = player->unk0; cmd != NULL; cmd = cmd->next) {
        if (cmd->unk10 - player->unk20 < best) {
            *found = cmd;
            best = cmd->unk10 - player->unk20;
        }
    }
    return (*found)->unk10;
}
