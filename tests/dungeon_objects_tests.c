/* Door recognition: actor snapshots plus optional verification against the user's CUSA10209 1.00 boot image.
 * No guest code is executed and no game data is stored in the repository. */
#include <assert.h>
#include <stdlib.h>
#include "../src/dungeon_objects.c"

static int assist_initialized;
void dungeon_assist_set_image(uint64_t base) { assert(base); ++assist_initialized; }

static void put64(void *p, uint64_t value) { memcpy(p, &value, sizeof(value)); }
static void put32(void *p, int32_t value) { memcpy(p, &value, sizeof(value)); }
static uint64_t addr(void *p) { return (uint64_t)(uintptr_t)p; }
static void refresh(uint64_t unit) { for (int i = 0; i < EVERY; ++i) dungeon_objects_observe_unit(unit); }

static void image_read(FILE *f, uint64_t offset, void *out, size_t size) {
    assert(fseek(f, (long)(0xbbf410 + offset), SEEK_SET) == 0);
    assert(fread(out, 1, size, f) == size);
}

static void verify_game_image(const char *path) {
    FILE *f = fopen(path, "rb");
    assert(f);
    static const struct { int kind; uint32_t constructor; } doors[] = {
        {DUNGEON_IRON_GATE, 0x21f5b0}, {DUNGEON_GARGOYLE_GATE, 0x1e4ba0},
        {DUNGEON_KEYHOLE, 0x225e20}, {DUNGEON_IRON_GATE_HAND, 0x221770},
    };
    for (unsigned i = 0; i < sizeof(doors) / sizeof(doors[0]); ++i) {
        const int kind = doors[i].kind;
        int32_t delta;
        image_read(f, 0x755920 + 4 * (kClasses[kind].class_id - 1), &delta, 4);
        const uint64_t factory_case = 0x755920 + (int64_t)delta;
        uint8_t call[5];
        image_read(f, factory_case + 0x14, call, sizeof(call));
        assert(call[0] == 0xe8);
        memcpy(&delta, call + 1, 4);
        assert(factory_case + 0x19 + (int64_t)delta == doors[i].constructor);
        uint8_t lea[7];
        image_read(f, doors[i].constructor + 0xe, lea, sizeof(lea));
        assert(lea[0] == 0x48 && lea[1] == 0x8d && lea[2] == 0x05);
        memcpy(&delta, lea + 3, 4);
        assert(doors[i].constructor + 0x15 + (int64_t)delta + 0x10 == kClasses[kind].vtable);
    }
    // The thief uses the registry, not the actor animation-map slot +0xd70.
    uint8_t registry_load[7];
    image_read(f, 0x448826, registry_load, sizeof(registry_load));
    assert(!memcmp(registry_load, "\x48\x8b\x8f\x48\x04\x00\x00", 7));
    uint64_t callback;
    image_read(f, 0xbd5150 + 0x40, &callback, 8);
    assert(callback == 0x453d10); // Event click thunk -> 453c70 -> thief request 337c0.
    uint8_t op[7];
    /* The factory writes its class id to +0x2980 (mov [r15+0x2980], ebx at 0x2bb18a). */
    image_read(f, 0x2bb18a, op, sizeof(op));
    assert(op[0] == 0x41 && op[1] == 0x89 && op[2] == 0x9f);
    uint32_t field;
    memcpy(&field, op + 3, 4);
    assert(field == ACTOR_CLASS);
    fclose(f);
    puts("Door factory and constructor image contracts: passed");
}

int main(int argc, char **argv) {
    const size_t image_size = 0xc00000;
    uint8_t *image = calloc(1, image_size);
    assert(image);
    memcpy(image + kTreasureName, "DcTreasureBox", 14);
    assert(dungeon_objects_set_image(image, image_size) && assist_initialized == 1);
    _Alignas(8) uint8_t unit[0x200] = {0}, player[0xa00] = {0}, world[0x300] = {0};
    _Alignas(8) uint8_t actors[DUNGEON_THIEF_EVENT + 1][0x3900] = {{0}};
    _Alignas(8) uint8_t entries[(DUNGEON_THIEF_EVENT + 1) * ENTRY_SIZE] = {0};
    put64(unit + UNIT_ACTOR, addr(player));
    put64(player + ACTOR_WORLD, addr(world));
    put64(world + WORLD_BEGIN, addr(entries));
    put64(world + WORLD_END, addr(entries) + sizeof(entries));
    for (int k = 0; k < DUNGEON_THIEF_EVENT; ++k) {
        put64(actors[k], addr(image) + kClasses[k].vtable);
        put32(actors[k] + ACTOR_CLASS, (int32_t)kClasses[k].class_id);
        put64(entries + k * ENTRY_SIZE + ENTRY_ACTOR, addr(actors[k]));
    }
    put64(actors[DUNGEON_THIEF_EVENT], addr(image) + 0x1234);
    put32(actors[DUNGEON_THIEF_EVENT] + ACTOR_CLASS, 0x7e); // Unrelated neighboring factory case.
    put64(entries + DUNGEON_THIEF_EVENT * ENTRY_SIZE + ENTRY_ACTOR, addr(actors[DUNGEON_THIEF_EVENT]));
    refresh(addr(unit));
    DungeonWorld snapshot;
    assert(dungeon_objects_snapshot(&snapshot) && snapshot.count == DUNGEON_THIEF_EVENT);
    for (int k = 0; k < DUNGEON_THIEF_EVENT; ++k) assert(snapshot.objects[k].kind == k);
    assert(snapshot.objects[DUNGEON_IRON_GATE_HAND].address == addr(actors[DUNGEON_IRON_GATE_HAND]));
    assert(snapshot.objects[DUNGEON_IRON_GATE_HAND].opened == -1); // Do not invent an open-state bit.
    // The factory class id still identifies doors if a concrete vtable changes.
    for (int k = 0; k < DUNGEON_THIEF_EVENT; ++k) {
        put64(actors[k], addr(image) + 0x1234);
        assert(object_kind(addr(actors[k])) == k);
        put64(actors[k], addr(image) + kClasses[k].vtable);
        put32(actors[k] + ACTOR_CLASS, -4); // Before the factory finalizes the actor.
        assert(object_kind(addr(actors[k])) == k);
    }
    assert(object_kind(addr(actors[DUNGEON_THIEF_EVENT])) == -1);
    // A newly empty room clears the list rather than leaving old doors in the dashboard.
    put64(world + WORLD_END, addr(entries));
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot) && snapshot.count == 0);
    // A handle at the end of a crowded actor list must survive the 48-row dashboard capacity.
    const int crowded_count = DUNGEON_MAX_OBJECTS + 1;
    uint8_t (*crowded)[0x3900] = calloc((size_t)crowded_count, sizeof(*crowded));
    uint8_t *crowded_entries = calloc((size_t)crowded_count, ENTRY_SIZE);
    assert(crowded && crowded_entries);
    for (int i = 0; i < crowded_count; ++i) {
        const int kind = i == crowded_count - 1 ? DUNGEON_IRON_GATE_HAND : DUNGEON_FLASK;
        put64(crowded[i], addr(image) + kClasses[kind].vtable);
        put32(crowded[i] + ACTOR_CLASS, (int32_t)kClasses[kind].class_id);
        put64(crowded_entries + i * ENTRY_SIZE + ENTRY_ACTOR, addr(crowded[i]));
    }
    put64(world + WORLD_BEGIN, addr(crowded_entries));
    put64(world + WORLD_END, addr(crowded_entries) + (uint64_t)crowded_count * ENTRY_SIZE);
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot) && snapshot.count == DUNGEON_MAX_OBJECTS);
    int handles = 0;
    for (int i = 0; i < snapshot.count; ++i) handles += snapshot.objects[i].kind == DUNGEON_IRON_GATE_HAND;
    assert(handles == 1);
    // Native registered stage actions supply doors absent from the actor list.
    _Alignas(8) uint8_t game[0xc0] = {0}, manager[0x460] = {0}, event[0xb00] = {0};
    uint64_t actions[2] = {addr(event) + 0x340, addr(actors[DUNGEON_TREASURE_BOX]) + 0x38c0};
    put64(world + 0x20, addr(game));
    put64(game + 0xb8, addr(manager));
    put64(manager + 0x448, addr(actions));
    put64(manager + 0x450, addr(actions) + sizeof(actions));
    put64(event, addr(image) + 0xbd4c10);
    event[0x360] = 1; event[0x361] = 3; event[0x5c] = 1;
    actors[0][0x38e0] = 3; actors[0][0x38e1] = 3; // Type3 and ready bits (not an opened flag).
    assert(!dungeon_objects_thief_action(addr(game), addr(actors[0]), DUNGEON_TREASURE_BOX));
    actors[0][ACTOR_STATUS] = 1; // Native 0x3e1e70 ignores status 0, even with ready action bits.
    assert(dungeon_objects_thief_action(addr(game), addr(actors[0]), DUNGEON_TREASURE_BOX) == actions[1]);
    actors[0][0x38e1] = 2;
    assert(!dungeon_objects_thief_action(addr(game), addr(actors[0]), DUNGEON_TREASURE_BOX));
    actors[0][0x38e1] = 3;
    put32(actors[0] + ACTOR_SUBTYPE, 5); // Native click handler excludes this subtype.
    assert(!dungeon_objects_thief_action(addr(game), addr(actors[0]), DUNGEON_TREASURE_BOX));
    put32(actors[0] + ACTOR_SUBTYPE, 0);
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot) && snapshot.count == DUNGEON_MAX_OBJECTS);
    int stage_targets = 0;
    for (int i = 0; i < snapshot.count; ++i) {
        if (snapshot.objects[i].kind == DUNGEON_THIEF_EVENT) {
            assert(snapshot.objects[i].address == addr(event) && snapshot.objects[i].thief_ready);
            ++stage_targets;
        }
    }
    assert(stage_targets == 1);
    assert(dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT) == actions[0]);
    event[0xa10] = 0x10; // Rune: same event class, never select automatically.
    assert(!dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT));
    event[0xa19] = 25;
    assert(!dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT));
    event[0xa19] = 26; // Same pointer flag, but not a rune alphabet ID: keep native thief interactions.
    assert(dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT) == actions[0]);
    event[0xa10] = 0;
    event[0x361] = 2; // Completed/disabled record.
    assert(!dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT));
    event[0x361] = 3; event[0x5c] = 3;
    assert(dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT) == actions[0]);
    event[0x5c] = 0; // Registered availability, not the rune unit's state, controls thief eligibility.
    assert(dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT) == actions[0]);
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot));
    stage_targets = 0;
    for (int i = 0; i < snapshot.count; ++i) stage_targets += snapshot.objects[i].kind == DUNGEON_THIEF_EVENT;
    assert(stage_targets == 1);
    event[0x5c] = 1;
    put64(manager + 0x450, addr(actions)); // No longer registered even though its memory still looks valid.
    assert(!dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT));
    put64(manager + 0x450, addr(actions) + 1); // Reject malformed list bounds.
    assert(!dungeon_objects_thief_action(addr(game), addr(event), DUNGEON_THIEF_EVENT));
    put64(manager + 0x450, addr(actions) + sizeof(actions));
    put64(world + WORLD_BEGIN, addr(entries));
    put64(world + WORLD_END, addr(entries) + ENTRY_SIZE);
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot));
    assert(snapshot.objects[0].kind == DUNGEON_TREASURE_BOX && snapshot.objects[0].thief_ready);
    assert(snapshot.objects[0].opened == 0); // Available chest must not be mislabeled as already open.
    actors[0][0x38e1] = 2;
    refresh(addr(unit));
    assert(dungeon_objects_snapshot(&snapshot) && !snapshot.objects[0].thief_ready);
    assert(snapshot.objects[0].opened == -1); // Unavailable does not prove visually opened.
    free(crowded_entries);
    free(crowded);
    free(image);
    puts("Dungeon door recognition snapshots: passed");
    if (argc > 1) verify_game_image(argv[1]);
}
