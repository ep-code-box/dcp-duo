/* Host-side regression: a usable rune word waits indefinitely for a dashboard selection. */
#include <assert.h>
#include "../src/dungeon_assist.c"

static _Alignas(8) unsigned char test_unit[0xb00], test_vtable[0x200], test_game[0x100];
static _Alignas(8) unsigned char test_party[0x9000], test_holder[0xa0], test_table[0x180];
static _Alignas(8) unsigned char test_player[0x3a00], test_window[0x7000];
static int sent_count, sent[3], sent_sources[3];
static _Alignas(8) unsigned char test_event[0xb00];

static DungeonWorld pick_world;
static int pick_snapshot_enabled;
unsigned dungeon_objects_snapshot(DungeonWorld *out) {
    if (!pick_snapshot_enabled) return 0;
    *out = pick_world; return 1;
}
uint64_t dungeon_objects_thief_action(uint64_t game, uint64_t object, int kind) {
    (void)game;
    if (pick_snapshot_enabled && eligible_kind(kind))
        for (int i = 0; i < pick_world.count; ++i)
            if (object == pick_world.objects[i].address && pick_world.objects[i].thief_ready) return object;
    return 0;
}
const char *dungeon_kind_name(int kind) { (void)kind; return "test"; }

static void write_u64(void *dest, uint64_t value) { memcpy(dest, &value, sizeof(value)); }
static void write_i32(void *dest, int32_t value) { memcpy(dest, &value, sizeof(value)); }
static uint64_t address(void *p) { return (uint64_t)(uintptr_t)p; }
static uint64_t GUEST_HOOK_ABI get_game(uint64_t unit) { (void)unit; return address(test_game); }
static uint64_t GUEST_HOOK_ABI get_flag(uint64_t unit) { (void)unit; return 0; }
static void GUEST_HOOK_ABI send_rune(uint64_t party, int32_t source, int32_t player, int32_t rune, int32_t flag) {
    assert(party == address(test_party) && (source == -1 || source == 7 || source == 8) && player == 0 && flag == 0);
    assert(sent_count < 3);
    sent_sources[sent_count] = source;
    sent[sent_count++] = rune;
    int count = i32(address(test_window) + WINDOW_COUNT);
    write_i32(test_window + WINDOW_RUNES + count * 4, rune);
    write_i32(test_window + WINDOW_COUNT, ++count);
    test_window[WINDOW_STATE] = count == 3 ? 3 : WINDOW_TAKING;
}

static void reset_selection(void) {
    test_window[WINDOW_STATE] = WINDOW_TAKING;
    write_i32(test_window + WINDOW_COUNT, 1);
    write_i32(test_window + WINDOW_RUNES, 0); /* Stone A already selected. */
    write_i32(test_window + WINDOW_USED, 1);
    write_i32(test_window + WINDOW_GRID + GRID_OFF_A, 0);
    memset(test_party + SEAT_BASE + SEAT_RUNES, 1, RUNE_COUNT);
    sent_count = 0;
}

/* A scrolled dungeon uses a different layer from the screen cursor. The old code aimed at 2452
 * directly and the controller clamped it; the object must first be projected into the cursor's layer. */
static int singular_map;
static uint64_t GUEST_HOOK_ABI map_point(uint64_t out, int32_t dest, int32_t source, uint64_t input) {
    assert(dest == 40);
    const float *in = (const float *)(uintptr_t)input;
    float *p = (float *)(uintptr_t)out;
    if (source == 3) p[0] = (in[0] - 2000.0f) * 0.75f, p[1] = (in[1] - 100.0f) * 0.5f;
    else {
        assert(source == 41);
        p[0] = singular_map ? 0 : in[0] / 1.5f;
        p[1] = singular_map ? 0 : in[1] / 1.5f;
    }
    return out;
}

static void pointer_projection_test(void) {
    _Alignas(8) unsigned char object[0x2c10] = {0};
    image = (uint64_t)(uintptr_t)map_point - FN_SCREEN_TO_WORLD;
    const Pointer p = {.controller = address(test_unit), .layer_a = 40, .layer_b = 41};
    const int16_t layer = 3;
    memcpy(object + ACTOR_LAYER, &layer, sizeof(layer));
    put_f32(address(object) + ACTOR_POSITION, 2452);
    put_f32(address(object) + ACTOR_POSITION + 4, 308);
    put_f32(address(object) + ACTOR_POSITION + 8, 20);
    put_f32(address(object) + ACTOR_HIT, 8);
    put_f32(address(object) + ACTOR_HIT + 4, 12);
    float tx, ty, point[2], landed[2];
    object_target(&p, address(object), DUNGEON_TREASURE_BOX, &tx, &ty);
    assert(fabsf(tx - 345) < 0.01f && fabsf(ty - 120) < 0.01f);
    assert(pointer_for(&p, tx, ty, point));
    pointer_map(&p, point[0], point[1], landed);
    assert(hypotf(landed[0] - tx, landed[1] - ty) < 0.01f);
    assert(fabsf(point[0]) < 960); // Fits the controller's screen bounds despite world x > 2400.
    _Alignas(8) unsigned char door[0xb00] = {0};
    door[0x24c] = 2; // Native event layer = 2+1.
    put_f32(address(door) + 0xa84, 2460);
    put_f32(address(door) + 0xa88, 340);
    object_target(&p, address(door), DUNGEON_THIEF_EVENT, &tx, &ty);
    assert(fabsf(tx - 345) < 0.01f && fabsf(ty - 120) < 0.01f);
    singular_map = 1;
    assert(!pointer_for(&p, tx, ty, point));
}

/* Player 1's own pointer input makes Auto Open let go and wait until it has been quiet for USER_QUIET_MS. */
static void user_input_yield_test(void) {
    atomic_store(&user_input_ms, 0);
    assert(!(5000 < atomic_load(&user_input_ms) + USER_QUIET_MS));
    dungeon_assist_note_user_input();
    const uint64_t now = monotonic_ms();
    assert(now < atomic_load(&user_input_ms) + USER_QUIET_MS);
    assert(!(now + USER_QUIET_MS < atomic_load(&user_input_ms) + USER_QUIET_MS));
    atomic_store(&user_input_ms, 0);
}

static void thief_selection_test(void) {
    _Alignas(8) uint8_t world[0xb0] = {0}, chest[8] = {0}, other[8] = {0};
    pick_world = (DungeonWorld){.count = 1};
    pick_world.objects[0] = (DungeonObject){.address = address(chest), .kind = DUNGEON_TREASURE_BOX,
                                         .thief_ready = 1, .opened = 0, .x = 100};
    pick_snapshot_enabled = 1;
    tracked_count = 0; job.object = 0;
    next_pick_ms = next_click_ms = focus_object = 0;
    pick(address(world), 10000);
    assert(job.object == address(chest) && tracked_count == 1 && tracked[0].tries == 0);
    // Cancelled aiming does not count as a touch and still waits one second before trying again.
    end_job(STATUS_MISSED, address(world), 0);
    assert(tracked[0].tries == 0);
    pick(address(world), 10999);
    assert(!job.object);
    pick(address(world), 11000);
    assert(job.object == address(chest));
    assert(begin_click(11083));
    assert(tracked[0].tries == 1);
    end_job(STATUS_IDLE, address(world), 0);
    uint64_t pressed = 11083;
    // More than the old retry limit, with wildly varying frame counts: always a real-time second.
    for (int i = 0; i < 20; ++i) {
        ticks += i % 2 ? 15 : 120;
        pick(address(world), pressed + AIM_LEAD_MS); // Still too early to aim.
        assert(!job.object);
        pick(address(world), pressed + RETRY_MS - AIM_LEAD_MS);
        assert(job.object == address(chest));
        const int previous = tracked[0].tries;
        assert(!begin_click(pressed + 999) && tracked[0].tries == previous);
        assert(begin_click(pressed + 1000) && tracked[0].tries == previous + 1);
        pressed += 1000;
        end_job(STATUS_IDLE, address(world), 0);
    }
    // A pause does not produce a burst of overdue clicks on return.
    pick(address(world), pressed + 5000);
    assert(begin_click(pressed + 5000));
    assert(!begin_click(pressed + 5000) && !begin_click(pressed + 5001));
    pressed += 5000;
    end_job(STATUS_IDLE, address(world), 0);
    // Keep the same unopened target even when a different chest is closer.
    pick_world.count = 2;
    pick_world.objects[1] = (DungeonObject){.address = address(other), .kind = DUNGEON_TREASURE_BOX,
                                         .thief_ready = 1, .opened = 0};
    pick(address(world), pressed + 900);
    assert(job.object == address(chest));
    assert(begin_click(pressed + 1000));
    pressed += 1000;
    end_job(STATUS_IDLE, address(world), 0);
    pick_world.objects[0].opened = 1;
    pick(address(world), pressed + 900);
    assert(job.object == address(other)); // Completed target stops; proceed to another one.
    end_job(STATUS_IDLE, address(world), 0);
    pick_world.objects[1].thief_ready = 0;
    pick(address(world), pressed + 2000);
    assert(!job.object);
    pick_snapshot_enabled = 0;
}

static void pointer_activation_test(void) {
    _Alignas(8) unsigned char world[0x300] = {0}, cursor[0x400] = {0}, replacement[0x400] = {0};
    write_u64(world + WORLD_CURSORS, address(cursor));
    write_u64(cursor, address(test_vtable));
    const Pointer p = {.actor = address(cursor)};
    activate_pointer(&p);
    assert(cursor[ACTOR_ACTIVE] == 1); // Native 0x39a947 must keep our point instead of aiming at the player.
    activate_pointer(&p); // Holding the click must not replace the saved inactive state with 1.
    end_job(STATUS_IDLE, address(world), 0);
    assert(cursor[ACTOR_ACTIVE] == 0 && !pointer_activation.actor);
    cursor[ACTOR_ACTIVE] = 1;
    activate_pointer(&p);
    end_job(STATUS_MISSED, address(world), 0);
    assert(cursor[ACTOR_ACTIVE] == 1); // A pointer already active before automation stays active.
    cursor[ACTOR_ACTIVE] = 0;
    activate_pointer(&p);
    write_u64(world + WORLD_CURSORS, address(replacement));
    release_pointer(address(world), 0);
    assert(replacement[ACTOR_ACTIVE] == 0 && !pointer_activation.actor);
    assert(cursor[ACTOR_ACTIVE] == 1); // No write through a stale cursor after the live slot changes.
}

int main(void) {
    image = (uint64_t)(uintptr_t)send_rune - FN_RUNESTONE_ON;
    words_ready = 1;
    write_u64(test_unit, address(test_vtable));
    write_u64(test_vtable + UNIT_CONTEXT, (uint64_t)(uintptr_t)get_game);
    write_u64(test_vtable + UNIT_ONLINE_FLAG, (uint64_t)(uintptr_t)get_flag);
    write_u64(test_game + GAME_PARTY, address(test_party));
    write_u64(test_party + SEAT_BASE + SEAT_HOLDER, address(test_holder));
    write_u64(test_holder + HOLDER_TABLE, address(test_table));
    write_u64(test_table + TABLE_BASE, address(test_player));
    write_u64(test_player + PLAYER_RUNE_WINDOW, address(test_window));
    write_u64(test_window, image + RUNE_WINDOW_VTABLE);
    rune_words[0][0] = rune_words[1][0] = 0;
    rune_words[0][1] = rune_words[1][1] = 1;
    rune_words[0][2] = 2;
    rune_words[1][2] = 3;
    reset_selection();

    // Both choices remain available well past the former 45-frame automatic activation delay.
    for (unsigned tick = 1; tick <= 2000; ++tick) rune_tick(address(test_unit), 0, tick);
    RuneSnapshot s;
    assert(dungeon_assist_rune_snapshot(&s));
    assert(s.open && s.castable[0] && s.castable[1] && !s.castable[2]);
    assert(sent_count == 0 && atomic_load(&pending_word) == -1);

    // A tap on the second choice sends only its missing B and D, never the first choice's C.
    dungeon_assist_cast(1);
    rune_tick(address(test_unit), 0, 2001);
    assert(sent_count == 1);
    rune_tick(address(test_unit), 0, 2002);
    assert(sent_count == 2 && sent[0] == 1 && sent[1] == 3);
    assert(test_window[WINDOW_STATE] == 3);
    rune_tick(address(test_unit), 0, 2002);
    assert(sent_count == 2);

    // A stale choice must be revalidated when it reaches the game thread.
    reset_selection();
    dungeon_assist_cast(1);
    write_i32(test_window + WINDOW_GRID + GRID_OFF_A, 1 << 3);
    rune_tick(address(test_unit), 0, 2003);
    assert(sent_count == 0);
    write_i32(test_window + WINDOW_GRID + GRID_OFF_A, 0);
    rune_tick(address(test_unit), 0, 2004);
    assert(sent_count == 0); /* Rejected taps never replay later. */

    dungeon_assist_cast(0);
    test_window[WINDOW_STATE] = 1;
    rune_tick(address(test_unit), 0, 2005);
    reset_selection();
    rune_tick(address(test_unit), 0, 2006);
    assert(sent_count == 0);
    // Before selecting any rune, the event tree supplies field stones and the seat supplies carried stones.
    reset_selection();
    memset(test_party + SEAT_BASE + SEAT_RUNES, 0, RUNE_COUNT);
    test_party[SEAT_BASE + SEAT_RUNES + 1] = 1;
    test_party[SEAT_BASE + SEAT_RUNES + 2] = 1;
    test_window[WINDOW_STATE] = 0;
    write_u64(test_game + GAME_EVENTS, address(test_event));
    write_u64(test_event, image + RUNE_EVENT_VTABLE);
    write_i32(test_event + EVENT_FLAGS, 0x10);
    write_i32(test_event + EVENT_SOURCE, 7);
    test_event[EVENT_STATE] = 1;
    test_event[EVENT_RUNE] = 0;
    rune_tick(address(test_unit), 0, 2010);
    dungeon_assist_rune_snapshot(&s);
    assert(s.open && s.state == 0 && s.count == 0 && s.castable[0] && !s.castable[1]);
    assert(sent_count == 0);
    dungeon_assist_cast(0);
    write_i32(test_window + WINDOW_COUNT, 0);
    rune_tick(address(test_unit), 0, 2011);
    assert(sent_count == 1 && sent_sources[0] == 7 && sent[0] == 0);
    rune_tick(address(test_unit), 0, 2012);
    assert(sent_count == 2);
    rune_tick(address(test_unit), 0, 2013);
    assert(sent_count == 3);
    assert(sent_sources[1] == -1 && sent_sources[2] == -1);
    // A hidden / spent field rune cannot manufacture a choice, nor can absent carried letters.
    sent_count = 0;
    test_window[WINDOW_STATE] = 0;
    test_event[EVENT_HIDDEN] = 0x40;
    rune_tick(address(test_unit), 0, 2012);
    dungeon_assist_rune_snapshot(&s);
    assert(!s.castable[0]);
    test_event[EVENT_HIDDEN] = 0;
    test_event[EVENT_STATE] = 3;
    rune_tick(address(test_unit), 0, 2013);
    dungeon_assist_rune_snapshot(&s);
    assert(!s.castable[0]);
    // A repeated letter needs two actual sources: one field A and one carried A.
    test_event[EVENT_STATE] = 1;
    rune_words[2][0] = rune_words[2][1] = 0;
    rune_words[2][2] = 1;
    rune_tick(address(test_unit), 0, 2014);
    dungeon_assist_rune_snapshot(&s);
    assert(!s.castable[2]);
    test_party[SEAT_BASE + SEAT_RUNES] = 1;
    rune_tick(address(test_unit), 0, 2015);
    dungeon_assist_rune_snapshot(&s);
    assert(s.castable[2]);
    assert(s.stone_mask[2] == 6); /* AAB: field A, carried A and B */
    reset_selection();
    memset(test_party + SEAT_BASE + SEAT_RUNES, 0, RUNE_COUNT);
    test_party[SEAT_BASE + SEAT_RUNES + 17] = test_party[SEAT_BASE + SEAT_RUNES + 12] = 1;
    test_event[EVENT_RUNE] = 25;
    test_window[WINDOW_STATE] = 0;
    write_i32(test_window + WINDOW_COUNT, 0);
    rune_words[20][0] = 17; rune_words[20][1] = 12; rune_words[20][2] = 25;
    dungeon_assist_cast(20);
    rune_tick(address(test_unit), 0, 2020);
    dungeon_assist_rune_snapshot(&s);
    assert(s.castable[20] && s.stone_mask[20] == 3);
    assert(sent_count == 1 && sent[0] == 25 && sent_sources[0] == 7);
    test_window[WINDOW_STATE] = 1;
    for (unsigned i = 2021; i < 2030; ++i) rune_tick(address(test_unit), 0, i);
    assert(sent_count == 1);
    test_window[WINDOW_STATE] = WINDOW_TAKING;
    rune_tick(address(test_unit), 0, 2030);
    assert(sent_count == 2 && sent[1] == 17 && sent_sources[1] == -1);
    write_i32(test_window + WINDOW_COUNT, 1);
    dungeon_assist_cast(20);
    rune_tick(address(test_unit), 0, 2031);
    assert(sent_count == 2);
    write_i32(test_window + WINDOW_COUNT, 2);
    rune_tick(address(test_unit), 0, 2032);
    assert(sent_count == 3 && sent[2] == 12 && sent_sources[2] == -1);
    rune_tick(address(test_unit), 0, 2033);
    assert(preview_word == -1);
    assert(eligible_kind(DUNGEON_TREASURE_BOX));
    assert(eligible_kind(DUNGEON_THIEF_EVENT));
    assert(!eligible_kind(DUNGEON_IRON_GATE));
    assert(!eligible_kind(DUNGEON_IRON_GATE_HAND));
    assert(!eligible_kind(DUNGEON_KEYHOLE));
    assert(!eligible_kind(DUNGEON_GARGOYLE_GATE));
    assert(!eligible_kind(DUNGEON_CASKET)); // Names alone never make a thief target.
    assert(dungeon_assist_auto_open() == 1); /* Door/chest automation retains its default. */
    // Idle observation is limited to 10 Hz; user input and a pending native-window transition bypass it.
    atomic_store(&pending_word, -1);
    preview_word = -1;
    int refreshes = 0;
    for (unsigned frame = 1; frame <= 600; ++frame) refreshes += rune_refresh_due(frame);
    assert(refreshes == 100);
    assert(!rune_refresh_due(601));
    dungeon_assist_cast(0);
    assert(rune_refresh_due(601));
    atomic_store(&pending_word, -1);
    preview_word = 0;
    assert(rune_refresh_due(601));
    preview_word = -1;
    pointer_projection_test();
    pointer_activation_test();
    user_input_yield_test();
    thief_selection_test();
    puts("Dungeon rune selection and pointer projection tests: passed");
}
