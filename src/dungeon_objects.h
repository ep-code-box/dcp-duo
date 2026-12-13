/* The dungeon's interactive objects (treasure boxes, gates, keyholes, caskets...) for the bottom-screen dashboard:
 * the stage's actor list is read from the local player's unit each frame it is observed, and published as a snapshot. */
#ifndef DCP_DUNGEON_OBJECTS_H
#define DCP_DUNGEON_OBJECTS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { DUNGEON_MAX_OBJECTS = 48 };

typedef enum {
    DUNGEON_TREASURE_BOX,
    DUNGEON_IRON_GATE,
    DUNGEON_GARGOYLE_GATE,
    DUNGEON_KEYHOLE,
    DUNGEON_CASKET,
    DUNGEON_FLASK,
    DUNGEON_WOODEN_BOX,
    DUNGEON_IRON_GATE_HAND,
    DUNGEON_THIEF_EVENT, /* Registered stage interaction (e.g. a wooden door), not an actor class. */
    DUNGEON_KIND_COUNT
} DungeonKind;

typedef struct {
    uint64_t address;
    int kind;            /* DungeonKind */
    int status;          /* the actor's status byte (+0x103) */
    int subtype;         /* +0x7b8 */
    int thief_ready;     /* Present in the native thief-action registry and accepting a request. */
    int opened;          /* 1 opened, 0 closed, -1 not known for this class */
    float x, y, z;       /* world position */
} DungeonObject;

typedef struct {
    unsigned frame;
    int count;
    float player_x, player_y;
    DungeonObject objects[DUNGEON_MAX_OBJECTS];
} DungeonWorld;

/* Enables the reader for this image when it is the build whose class layout is known; 1 when enabled. */
int dungeon_objects_set_image(const uint8_t *image, uint64_t size);
/* A local player's unit, as the player observers see it every frame. */
void dungeon_objects_observe_unit(uint64_t unit);
/* Copies the latest snapshot; returns its sequence (0: none yet). */
unsigned dungeon_objects_snapshot(DungeonWorld *out);
const char *dungeon_kind_name(int kind);
/* Returns the live registered action record, or zero. Read on the game thread only. */
uint64_t dungeon_objects_thief_action(uint64_t game, uint64_t object, int kind);

#ifdef __cplusplus
}
#endif
#endif
