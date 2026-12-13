/* Dungeon assists for the bottom-screen dashboard (Android, Retroid Pocket Duo):
 *  - Auto Open: the local player's pointer is put on a closed treasure box, gate, keyhole or casket near the player and
 *    the pointer interaction (touchpad click) is pressed, so Rannie goes to open it, as if the player had clicked it.
 *  - Rune Words: field and carried runes publish available words even before the first stone is selected, and
 *    a word picked on the dashboard sends the missing runes the way the rune window does when they are clicked.
 * Everything that touches the game runs on the game thread, in the local player's per-tick observer. */
#ifndef DCP_DUNGEON_ASSIST_H
#define DCP_DUNGEON_ASSIST_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { RUNE_COUNT = 26, RUNE_WORD_COUNT = 21 };

typedef struct {
    int open;                 /* rune choices are available, or the native window is taking runes/casting */
    int state;                /* the window's state (0 opening, 1 shown, 2 taking runes, 3 casting) */
    int count;                /* runes already in the window (0..3) */
    int selected[3];          /* their ids, A=0 .. Z=25 */
    uint32_t usable;          /* carried runes actually owned and usable now, bit per rune id */
    int words[RUNE_WORD_COUNT][3];
    uint8_t stone_mask[RUNE_WORD_COUNT]; /* word positions supplied by carried stones */
    int castable[RUNE_WORD_COUNT]; /* 1: the selected runes are part of the word and the rest are usable */
} RuneSnapshot;

/* The image of the build whose layout is known (called by dungeon_objects_set_image). */
void dungeon_assist_set_image(uint64_t image_base);
/* The local player's unit, every tick, on the game thread. */
void dungeon_assist_tick(uint64_t unit, int slot);

/* Dashboard (any thread). */
void dungeon_assist_set_auto_open(int on);
int dungeon_assist_auto_open(void);
/* What Auto Open is doing, for the dashboard: a short Korean line. */
void dungeon_assist_status(char *out, int size);
unsigned dungeon_assist_rune_snapshot(RuneSnapshot *out);
/* Asks the game thread to complete this rune word (index into words). */
void dungeon_assist_cast(int word);

/* Pad sampler of player 1: 0 nothing, 1 a resting finger on the touch surface, 2 the finger and the touchpad click. */
int dungeon_assist_pad_phase(void);
/* Player 1 is working the pointer themselves (L1/R1, touch, right stick): Auto Open lets go of the pointer and waits
 * until that input has been quiet for a moment. Any thread. */
void dungeon_assist_note_user_input(void);

#ifdef __cplusplus
}
#endif
#endif
