/* See dungeon_objects.h. Class layout of CUSA10209 1.00, from the stage loader (0x5d3d2: placement records, class id by
 * name at 0x4491b0) and the actor factory (0x2b8cbc: switch on class id - 1, constructors below):
 *   unit +0x1e0 -> actor; actor +0x998 -> world; world +0xa0/+0xa8: entries of 0x20 bytes, actor at +8;
 *   actor +0 vtable, +0x103 status, +0x3f0 position, +0x7b8 subtype.
 * Treasure box +0x38c0 is a native thief-action record. Its +0x21 bits are request
 * availability, not an opened bit: 0x79ed0 and 0x3d18a0 require both low bits set.
 * Do not label an available, unopened chest as already opened. */
#include "dungeon_objects.h"
#include "dungeon_assist.h"

#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

static const struct {
    uint32_t class_id, vtable;
    const char *name;
} kClasses[DUNGEON_KIND_COUNT] = {
    [DUNGEON_TREASURE_BOX] = {0x62, 0xb86a70, "TreasureBox"},
    [DUNGEON_IRON_GATE] = {0x3b, 0xa1f800, "IronGate"},
    [DUNGEON_GARGOYLE_GATE] = {0x33, 0x9fb550, "GargoyleGate"},
    [DUNGEON_KEYHOLE] = {0x60, 0xa257e0, "Keyhole"},
    [DUNGEON_CASKET] = {0x6f, 0x95b9f0, "Casket"},
    [DUNGEON_FLASK] = {0x71, 0x95e4a0, "Flask"},
    [DUNGEON_WOODEN_BOX] = {0x6e, 0x95a480, "WoodenBox"},
    [DUNGEON_IRON_GATE_HAND] = {0x7d, 0xa21830, "IronGateHand"},
    [DUNGEON_THIEF_EVENT] = {0xffffffff, 0, "ThiefInteraction"},
};
/* The class name the TreasureBox constructor stores, to recognise the build. */
static const uint32_t kTreasureName = 0x7945c8;

enum {
    UNIT_ACTOR = 0x1e0, ACTOR_WORLD = 0x998, WORLD_BEGIN = 0xa0, WORLD_END = 0xa8, ENTRY_SIZE = 0x20, ENTRY_ACTOR = 8,
    ACTOR_STATUS = 0x103, ACTOR_CLASS = 0x2980, ACTOR_POSITION = 0x3f0, ACTOR_SUBTYPE = 0x7b8, MAX_ENTRIES = 4096, EVERY = 10,
};

static uint64_t image_base;
static DungeonWorld published;
static atomic_uint published_seq;
static unsigned ticks, frames;

static uint64_t u64(uint64_t a) { uint64_t v; memcpy(&v, (const void *)(uintptr_t)a, 8); return v; }
static float f32(uint64_t a) { float v; memcpy(&v, (const void *)(uintptr_t)a, 4); return v; }
static int plausible(uint64_t a) { return a >= 0x10000 && a < 0x800000000000ull && !(a & 7); }

int dungeon_objects_set_image(const uint8_t *image, uint64_t size) {
    if (!image || size <= kTreasureName + 14 || memcmp(image + kTreasureName, "DcTreasureBox", 14)) {
        printf("Dungeon objects: unknown build, not read\n");
        return 0;
    }
    image_base = (uint64_t)(uintptr_t)image;
    printf("Dungeon objects: class layout known, reading the stage's objects\n");
    dungeon_assist_set_image(image_base);
    return 1;
}

const char *dungeon_kind_name(int kind) {
    return kind >= 0 && kind < DUNGEON_KIND_COUNT ? kClasses[kind].name : "?";
}

static void publish(const DungeonWorld *w) {
    unsigned seq = atomic_load_explicit(&published_seq, memory_order_relaxed);
    atomic_store_explicit(&published_seq, seq + 1, memory_order_release); /* odd: writing */
    atomic_thread_fence(memory_order_release);
    published = *w;
    atomic_store_explicit(&published_seq, seq + 2, memory_order_release);
}

unsigned dungeon_objects_snapshot(DungeonWorld *out) {
    for (int tries = 0; tries < 8; ++tries) {
        const unsigned a = atomic_load_explicit(&published_seq, memory_order_acquire);
        if (a & 1) continue;
        *out = published;
        atomic_thread_fence(memory_order_acquire);
        if (atomic_load_explicit(&published_seq, memory_order_relaxed) == a) return a / 2;
    }
    return 0;
}

/* The factory records class id at +0x2980 (0x2bb180..0x2bb18a), so recognition does not depend
 * solely on one concrete vtable. The known constructor vtables also cover objects before factory finalization.
 * IronGateHand is a separate 0x7d actor: factory 0x2b9def -> constructor 0x221770 -> vtable 0xa21830.
 * Class identity alone does not establish whether touching it requests the thief. */
static int object_kind(uint64_t object) {
    int32_t class_id;
    memcpy(&class_id, (const void *)(uintptr_t)(object + ACTOR_CLASS), sizeof(class_id));
    for (int k = 0; k < DUNGEON_KIND_COUNT; ++k)
        if (k != DUNGEON_THIEF_EVENT && class_id == (int32_t)kClasses[k].class_id) return k;
    const uint64_t vt = u64(object) - image_base;
    for (int k = 0; k < DUNGEON_KIND_COUNT; ++k)
        if (k != DUNGEON_THIEF_EVENT && vt == kClasses[k].vtable) return k;
    return -1;
}

/* Do not let decorative flasks/crates fill the snapshot before a later door entry is visited. */
static int object_priority(int kind) {
    if (kind == DUNGEON_IRON_GATE || kind == DUNGEON_GARGOYLE_GATE || kind == DUNGEON_KEYHOLE ||
        kind == DUNGEON_IRON_GATE_HAND || kind == DUNGEON_THIEF_EVENT) return 3;
    if (kind == DUNGEON_TREASURE_BOX || kind == DUNGEON_CASKET) return 2;
    return 1;
}

/* The actual thief request path is 0x337c0 -> 0x3d16f0 -> 0x3d18a0. It looks up
 * registered records in game->events (+0xb8), vector +0x448/+0x450 (0x448820).
 * Accepted record types: 1 = stage event +0x340, 3 = treasure actor +0x38c0.
 * Record +0x21 low bits must both be set. A rune also needs a valid alphabet id;
 * +0xa10 bit 0x10 alone is not enough (native 0x453800/0x453610). */
static int action_vector(uint64_t game, uint64_t *begin, uint64_t *end) {
    if (!plausible(game)) return 0;
    const uint64_t events = u64(game + 0xb8);
    if (!plausible(events)) return 0;
    *begin = u64(events + 0x448);
    *end = u64(events + 0x450);
    return plausible(*begin) && *end >= *begin && !((*end - *begin) % 8) &&
           (*end - *begin) / 8 <= MAX_ENTRIES;
}

static uint64_t action_owner(uint64_t record, int kind) {
    if (!plausible(record) || (*(const uint8_t *)(uintptr_t)(record + 0x21) & 3) != 3) return 0;
    const int type = *(const uint8_t *)(uintptr_t)(record + 0x20);
    if (kind == DUNGEON_TREASURE_BOX && type == 3 && record >= 0x38c0) {
        const uint64_t actor = record - 0x38c0;
        if (object_kind(actor) == DUNGEON_TREASURE_BOX &&
            *(const uint8_t *)(uintptr_t)(actor + ACTOR_STATUS) != 0 &&
            *(const int32_t *)(uintptr_t)(actor + ACTOR_SUBTYPE) != 5) return actor;
    }
    if (kind == DUNGEON_THIEF_EVENT && type == 1 && record >= 0x340) {
        const uint64_t event = record - 0x340;
        if (u64(event) != image_base + 0xbd4c10) return 0;
        const int rune = *(const int8_t *)(uintptr_t)(event + 0xa19);
        if ((*(const uint8_t *)(uintptr_t)(event + 0xa10) & 0x10) && rune >= 0 && rune < 26) return 0;
        /* The thief's native request checks the registered record, not unit +0x5c.
         * A door can remain requestable in states other than a rune's 1/2. */
        return event;
    }
    return 0;
}

uint64_t dungeon_objects_thief_action(uint64_t game, uint64_t object, int kind) {
    if (kind != DUNGEON_TREASURE_BOX && kind != DUNGEON_THIEF_EVENT) return 0;
    uint64_t begin, end;
    if (!action_vector(game, &begin, &end)) return 0;
    for (uint64_t e = begin; e < end; e += 8) {
        const uint64_t record = u64(e);
        if (action_owner(record, kind) == object) return record;
    }
    return 0;
}

void dungeon_objects_observe_unit(uint64_t unit) {
    if (!image_base || !plausible(unit) || ticks++ % EVERY) return;
    const uint64_t actor = u64(unit + UNIT_ACTOR);
    if (!plausible(actor)) return;
    const uint64_t world = u64(actor + ACTOR_WORLD);
    if (!plausible(world)) return;
    const uint64_t begin = u64(world + WORLD_BEGIN), end = u64(world + WORLD_END);
    if (!plausible(begin) || end < begin || (end - begin) % ENTRY_SIZE || (end - begin) / ENTRY_SIZE > MAX_ENTRIES) return;
    const uint64_t game = u64(world + 0x20);
    DungeonWorld w;
    memset(&w, 0, sizeof(w));
    w.frame = ++frames;
    w.player_x = f32(actor + ACTOR_POSITION);
    w.player_y = f32(actor + ACTOR_POSITION + 4);
    for (uint64_t e = begin; e < end; e += ENTRY_SIZE) {
        const uint64_t o = u64(e + ENTRY_ACTOR);
        if (!plausible(o)) continue;
        const int kind = object_kind(o);
        if (kind < 0) continue;
        const int thief_ready = dungeon_objects_thief_action(game, o, kind) != 0;
        int at = w.count;
        if (at == DUNGEON_MAX_OBJECTS) {
            at = -1;
            const int priority = thief_ready ? 4 : object_priority(kind);
            for (int i = 0; i < w.count; ++i) {
                const int previous = w.objects[i].thief_ready ? 4 : object_priority(w.objects[i].kind);
                if (previous < priority && (at < 0 || previous <
                    (w.objects[at].thief_ready ? 4 : object_priority(w.objects[at].kind)))) at = i;
            }
            if (at < 0) continue;
        } else {
            ++w.count;
        }
        DungeonObject *d = &w.objects[at];
        d->address = o;
        d->kind = kind;
        d->thief_ready = thief_ready;
        d->status = *(const uint8_t *)(uintptr_t)(o + ACTOR_STATUS);
        d->subtype = *(const int32_t *)(uintptr_t)(o + ACTOR_SUBTYPE);
        d->opened = kind == DUNGEON_TREASURE_BOX && d->thief_ready ? 0 : -1;
        d->x = f32(o + ACTOR_POSITION);
        d->y = f32(o + ACTOR_POSITION + 4);
        d->z = f32(o + ACTOR_POSITION + 8);
    }
    /* Doors may be stage events rather than actors, so the actor list cannot find them. */
    uint64_t actions_begin, actions_end;
    if (action_vector(game, &actions_begin, &actions_end)) {
        for (uint64_t e = actions_begin; e < actions_end; e += 8) {
            const uint64_t event = action_owner(u64(e), DUNGEON_THIEF_EVENT);
            if (!event) continue;
            int at = w.count;
            if (at == DUNGEON_MAX_OBJECTS) {
                at = -1;
                for (int i = 0; i < w.count; ++i)
                    if (!w.objects[i].thief_ready) { at = i; break; }
                if (at < 0) continue;
            } else ++w.count;
            DungeonObject *d = &w.objects[at];
            memset(d, 0, sizeof(*d));
            d->address = event;
            d->kind = DUNGEON_THIEF_EVENT;
            d->thief_ready = 1;
            d->opened = -1;
            d->status = *(const uint8_t *)(uintptr_t)(event + 0x5c);
            d->x = f32(event + 0xa84);
            d->y = f32(event + 0xa88);
        }
    }
    publish(&w);
}
