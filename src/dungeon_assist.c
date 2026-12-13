/* See dungeon_assist.h. Layout of CUSA10209 1.00 (the build dungeon_objects recognises), read from the executable:
 *
 * Pointer. world (+0x1a0 + party slot * 0x20) -> the slot's cursor actor; cursor +0x9b8 -> its DcAI_SysObj_Cursor
 *   controller (vtable 0xb55898). The controller keeps the pointer at +0xabc/+0xac0 with a velocity at +0xac4/+0xac8;
 *   its update (0x39a3c9) maps that point with 0x56f5e0(out, layer 0x28, layer 0x29, &point) into the actor's +0x3f0,
 *   where the touch test (0x7990) measures it against an object's position plus its hit offset (+0x2c00..+0x2c08, z
 *   folded into y). The layers are offset by the controller context's +0x74 * 0x2b (0x7d0a0). The map is affine, so
 *   three calls give it and its inverse: the pointer is written where the actor lands on the object.
 *
 * Rune window. unit vfunc 0xd0 -> game, game +0x80 -> party; seat = party + 0xa8 + slot * 0x23b0; seat +0x21d0 ->
 *   holder, holder +0x90 -> table, table + 0x120 + seat[+0x21d8] * 0x20 -> player object, +0x39e8 -> the rune window
 *   (vtable 0xbfc768), as the RUNESTONE_ON notification (0x2d10f) finds it. Window: +0xab state (2: taking runes),
 *   +0x1a70 three rune ids, +0x1a98 their count, +0x64e4 carried runes already used, +0x1aa0 the rune grid whose
 *   +0x4a44/+0x4a48 bits disable a rune (0x4898a0). Clicking a carried rune (0x4fd6f7) sets its +0x64e4 bit and sends
 *   RUNESTONE_ON with 0x328a0(party, -1, unit +0xa70, rune, unit vfunc 0x150); the notification adds it to the window
 *   (0x4fe5b0), and with three the window looks the word up in the table at 0x6a7a70 (0x4b7f0: 21 entries of
 *   {word, rune, rune, rune}, any order) and casts it. */
#include "dungeon_assist.h"

#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "dungeon_objects.h"
#include "guest_hook.h"

enum {
    FN_SCREEN_TO_WORLD = 0x56f5e0, FN_RUNESTONE_ON = 0x328a0, RUNE_WORDS = 0x6a7a70, RUNE_WINDOW_VTABLE = 0xbfc768,
    CURSOR_AI_VTABLE = 0xb55898,
    UNIT_SLOT = 0xa70, UNIT_CONTEXT = 0xd0, UNIT_ONLINE_FLAG = 0x150, UNIT_ACTOR = 0x1e0, ACTOR_WORLD = 0x998,
    GAME_PARTY = 0x80, SEAT_BASE = 0xa8, SEAT_SIZE = 0x23b0, SEAT_HOLDER = 0x21d0, SEAT_INDEX = 0x21d8,
    HOLDER_TABLE = 0x90, TABLE_BASE = 0x120, TABLE_STRIDE = 0x20, PLAYER_RUNE_WINDOW = 0x39e8,
    WINDOW_STATE = 0xab, WINDOW_RUNES = 0x1a70, WINDOW_COUNT = 0x1a98, WINDOW_USED = 0x64e4, WINDOW_GRID = 0x1aa0,
    GRID_OFF_A = 0x4a44, GRID_OFF_B = 0x4a48, WINDOW_TAKING = 2,
    WORLD_CURSORS = 0x1a0, CURSOR_STRIDE = 0x20, CURSOR_CONTROLLER = 0x9b8, CONTROLLER_POINT = 0xabc,
    CONTROLLER_VELOCITY = 0xac4, CONTROLLER_CONTEXT = 0xd0, CONTEXT_SCREEN = 0x74, LAYER_A = 0x28, LAYER_B = 0x29,
    ACTOR_POSITION = 0x3f0, ACTOR_HIT = 0x2c00, ACTOR_LAYER = 0x274, ACTOR_POINT_COPY = 0x38fc, ACTOR_ACTIVE = 0x1bb,
    GAME_EVENTS = 0xb8, EVENT_CHILD = 0x28, EVENT_NEXT = 0x40, RUNE_EVENT_VTABLE = 0xbd4c10,
    EVENT_SOURCE = 0x1f8, EVENT_FLAGS = 0xa10, EVENT_HIDDEN = 0xa18, EVENT_RUNE = 0xa19, EVENT_STATE = 0x5c,
    SEAT_RUNES = 0x92, WINDOW_SOURCES = 0x1a88, MAX_EVENTS = 1024, MAX_RUNE_SOURCES = 64,
};

/* Pointer phases use local-player frames; retry cadence uses monotonic milliseconds. */
enum {
    RETRY_MS = 1000, SEARCH_MS = 100, AIM_LEAD_MS = 100,
    JOB_FINGER = 3, JOB_CLICK = 5, JOB_RELEASE = 9, JOB_END = 12, MAX_TRACKED = 64, RUNE_REFRESH = 6,
    USER_QUIET_MS = 1500,
};
static atomic_ullong user_input_ms;
static const float kReachX = 800.0f, kReachY = 500.0f, kLanded = 48.0f;

typedef uint64_t (GUEST_HOOK_ABI *Getter)(uint64_t);
typedef uint64_t (GUEST_HOOK_ABI *ScreenToWorld)(uint64_t out, int32_t layer_a, int32_t layer_b, uint64_t point);
typedef void (GUEST_HOOK_ABI *RunestoneOn)(uint64_t party, int32_t source, int32_t player, int32_t rune, int32_t flag);

static uint64_t image;
static atomic_int auto_open = 1;
static atomic_int pad_phase;
static atomic_int pending_word = -1;
/* Status for the dashboard: what (STATUS_*) and the object kind. */
enum { STATUS_IDLE, STATUS_OFF, STATUS_AIMING, STATUS_MISSED, STATUS_NO_POINTER, STATUS_RUNES, STATUS_THIEF_GOING };
static atomic_int status_code, status_kind = -1;

static RuneSnapshot rune_published;
static atomic_uint rune_seq;
static int rune_words[RUNE_WORD_COUNT][3];
static int words_ready;

static int plausible(uint64_t a) { return a >= 0x10000 && a < 0x800000000000ull && !(a & 7); }
static uint64_t u64(uint64_t a) { uint64_t v; memcpy(&v, (const void *)(uintptr_t)a, 8); return v; }
static int32_t i32(uint64_t a) { int32_t v; memcpy(&v, (const void *)(uintptr_t)a, 4); return v; }
static float f32(uint64_t a) { float v; memcpy(&v, (const void *)(uintptr_t)a, 4); return v; }
static void put_f32(uint64_t a, float v) { memcpy((void *)(uintptr_t)a, &v, 4); }
static uint64_t ptr(uint64_t a) { if (!plausible(a)) return 0; const uint64_t v = u64(a); return plausible(v) ? v : 0; }

static uint64_t call_virtual(uint64_t object, uint32_t slot) {
    const uint64_t vtable = ptr(object);
    const uint64_t function = vtable ? u64(vtable + slot) : 0;
    if (!function || function < image) return 0;
    return GUEST_CALL(uint64_t, (Getter)(uintptr_t)function, object);
}

static int bytes_at(uint64_t offset, const uint8_t *bytes, size_t count) {
    return !memcmp((const void *)(uintptr_t)(image + offset), bytes, count);
}

void dungeon_assist_set_image(uint64_t image_base) {
    /* The functions this calls, by their first instructions. */
    static const uint8_t kScreenToWorld[] = {0x55, 0x48, 0x89, 0xe5, 0x41, 0x57, 0x41, 0x56, 0x53, 0x50, 0xc5, 0xfa, 0x10, 0x01};
    static const uint8_t kRunestoneOn[] = {0x55, 0x48, 0x89, 0xe5, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x53,
                                           0x48, 0x83, 0xec, 0x48};
    static const uint8_t kRunestoneCommand[] = {0xbe, 0x0d, 0x06, 0x00, 0x00}; /* mov esi, 0x60d at +0x26 */
    image = image_base;
    if (!bytes_at(FN_SCREEN_TO_WORLD, kScreenToWorld, sizeof(kScreenToWorld)) ||
        !bytes_at(FN_RUNESTONE_ON, kRunestoneOn, sizeof(kRunestoneOn)) ||
        !bytes_at(FN_RUNESTONE_ON + 0x26, kRunestoneCommand, sizeof(kRunestoneCommand))) {
        printf("Dungeon Assist: the functions it calls are not where this build has them, off\n");
        image = 0;
        return;
    }
    words_ready = 1;
    for (int w = 0; w < RUNE_WORD_COUNT; ++w) {
        const uint64_t entry = image + RUNE_WORDS + (uint64_t)w * 16;
        if (i32(entry) != w) words_ready = 0;
        for (int k = 0; k < 3; ++k) {
            rune_words[w][k] = i32(entry + 4 + 4u * (unsigned)k);
            if (rune_words[w][k] < 0 || rune_words[w][k] >= RUNE_COUNT) words_ready = 0;
        }
    }
    printf("Dungeon Assist: ready (rune words %s)\n", words_ready ? "read" : "NOT recognised");
}

/* ---------- Rune words ---------- */

static uint64_t rune_window(uint64_t unit, int slot, uint64_t *party_out) {
    const uint64_t game = call_virtual(unit, UNIT_CONTEXT);
    const uint64_t party = plausible(game) ? ptr(game + GAME_PARTY) : 0;
    if (!party) return 0;
    *party_out = party;
    const uint64_t seat = party + SEAT_BASE + (uint64_t)slot * SEAT_SIZE;
    const uint64_t holder = ptr(seat + SEAT_HOLDER);
    const uint64_t table = holder ? ptr(holder + HOLDER_TABLE) : 0;
    const int32_t index = i32(seat + SEAT_INDEX);
    if (!table || index < 0 || index > 3) return 0;
    const uint64_t player = ptr(table + TABLE_BASE + (uint64_t)index * TABLE_STRIDE);
    const uint64_t window = player ? u64(player + PLAYER_RUNE_WINDOW) : 0;
    return plausible(window) && u64(window) == image + RUNE_WINDOW_VTABLE ? window : 0;
}

static uint32_t usable_runes(uint64_t window) {
    const uint64_t grid = window + WINDOW_GRID;
    const uint32_t off = (uint32_t)i32(grid + GRID_OFF_A) | (uint32_t)i32(grid + GRID_OFF_B) |
                         (uint32_t)i32(window + WINDOW_USED);
    return ~off & ((1u << RUNE_COUNT) - 1);
}

/* Carried stones and field runes have different request sources. Field runes are reusable only after the
 * current invocation ends; the window records their event ids at +0x1a88. Event traversal is the same child/sibling
 * tree as FindEvent (0x4475d0). DcEventRune's update is 0x451f40, its rune byte is +0xa19, event id +0x1f8.
 * States 1/2 are selectable; state 3 has been used and state 5 is hidden. */
typedef struct { int rune, source; } RuneSource;
static RuneSource sources[MAX_RUNE_SOURCES];
static int source_count;

static uint32_t collect_runes(uint64_t unit, uint64_t party, int slot, uint64_t window, int taking) {
    source_count = 0;
    uint32_t carried = 0;
    const uint64_t seat = party + SEAT_BASE + (uint64_t)slot * SEAT_SIZE;
    const uint32_t off = taking ? ~usable_runes(window) : 0;
    for (int r = 0; r < RUNE_COUNT; ++r) {
        if (!*(const uint8_t *)(uintptr_t)(seat + SEAT_RUNES + r) || (off & (1u << r))) continue;
        carried |= 1u << r;
    }
    uint64_t pending[MAX_EVENTS];
    int count = 0, visited = 0;
    const uint64_t game = call_virtual(unit, UNIT_CONTEXT);
    const uint64_t root = plausible(game) ? ptr(game + GAME_EVENTS) : 0;
    if (root) pending[count++] = root;
    while (count && visited++ < MAX_EVENTS) {
        const uint64_t event = pending[--count];
        const uint64_t next = ptr(event + EVENT_NEXT), child = ptr(event + EVENT_CHILD);
        if (next && count < MAX_EVENTS) pending[count++] = next;
        if (child && count < MAX_EVENTS) pending[count++] = child;
        if (u64(event) != image + RUNE_EVENT_VTABLE || !(i32(event + EVENT_FLAGS) & 0x10) ||
            (*(const uint8_t *)(uintptr_t)(event + EVENT_HIDDEN) & 0x40)) continue;
        const unsigned state = *(const uint8_t *)(uintptr_t)(event + EVENT_STATE);
        const unsigned rune = *(const uint8_t *)(uintptr_t)(event + EVENT_RUNE);
        const int source = i32(event + EVENT_SOURCE);
        if ((state != 1 && state != 2) || rune >= RUNE_COUNT || source < 0) continue;
        int used = 0;
        for (int k = 0; taking && k < 3; ++k) used |= i32(window + WINDOW_SOURCES + 4u * k) == source;
        if (!used && source_count < MAX_RUNE_SOURCES) sources[source_count++] = (RuneSource){(int)rune, source};
    }
    /* Prefer a field rune over spending a carried stone. */
    for (int r = 0; r < RUNE_COUNT && source_count < MAX_RUNE_SOURCES; ++r)
        if (carried & (1u << r)) sources[source_count++] = (RuneSource){r, -1};
    return carried;
}

/* Match each missing letter to a distinct source (TTF may use a field T and a carried T). */
static int missing_runes(int word, const int *selected, int count, RuneSource out[3]) {
    int left[3] = {rune_words[word][0], rune_words[word][1], rune_words[word][2]};
    for (int s = 0; s < count; ++s) {
        int found = 0;
        for (int k = 0; k < 3 && !found; ++k)
            if (left[k] == selected[s]) { left[k] = -1; found = 1; }
        if (!found) return -1;
    }
    int n = 0;
    uint64_t taken = 0;
    for (int k = 0; k < 3; ++k) {
        if (left[k] < 0) continue;
        int found = -1;
        for (int j = 0; j < source_count; ++j)
            if (!(taken & (UINT64_C(1) << j)) && sources[j].rune == left[k]) { found = j; break; }
        if (found < 0) return -1;
        taken |= UINT64_C(1) << found;
        out[n++] = sources[found];
    }
    return n;
}

static void publish_runes(const RuneSnapshot *s) {
    const unsigned seq = atomic_load_explicit(&rune_seq, memory_order_relaxed);
    atomic_store_explicit(&rune_seq, seq + 1, memory_order_release);
    atomic_thread_fence(memory_order_release);
    rune_published = *s;
    atomic_store_explicit(&rune_seq, seq + 2, memory_order_release);
}

unsigned dungeon_assist_rune_snapshot(RuneSnapshot *out) {
    for (int tries = 0; tries < 8; ++tries) {
        const unsigned a = atomic_load_explicit(&rune_seq, memory_order_acquire);
        if (a & 1) continue;
        *out = rune_published;
        atomic_thread_fence(memory_order_acquire);
        if (atomic_load_explicit(&rune_seq, memory_order_relaxed) == a) return a / 2;
    }
    return 0;
}

void dungeon_assist_cast(int word) {
    if (word >= 0 && word < RUNE_WORD_COUNT) atomic_store(&pending_word, word);
}

static int last_window_open;
/* A preview starts with one stone, allowing AddRune to initialize the native window before carried clicks. */
static int preview_word = -1;
static uint64_t preview_window;
static unsigned preview_until;
static int preview_count, preview_rune;

/* Match duplicate letters in display order, giving field glyphs the first slot. */
static uint8_t stone_positions(int word, uint64_t window, const RuneSnapshot *s, const RuneSource *need, int n) {
    uint8_t mask = 0;
    for (int i = 0; i < s->count + n; ++i) {
        const int selected = i < s->count;
        const int source = selected ? i32(window + WINDOW_SOURCES + 4u * i) : need[i - s->count].source;
        if (source >= 0) continue;
        const int rune = selected ? s->selected[i] : need[i - s->count].rune;
        for (int j = 2; j >= 0; --j) {
            if (rune_words[word][j] == rune && !(mask & (1u << j))) {
                mask |= 1u << j;
                break;
            }
        }
    }
    return mask;
}

/* Returns whether the rune window is open (Auto Open waits while it is). */
static int rune_tick(uint64_t unit, int slot, unsigned tick) {
    uint64_t party = 0;
    const uint64_t window = words_ready ? rune_window(unit, slot, &party) : 0;
    /* The window object lives as long as the player: it is open only while it takes runes or casts. */
    const int state = window ? *(const uint8_t *)(uintptr_t)(window + WINDOW_STATE) : -1;
    const int open = state == WINDOW_TAKING || state == WINDOW_TAKING + 1;
    last_window_open = open;
    const uint32_t carried = window ? collect_runes(unit, party, slot, window, open) : 0;
    const int available = window && (state == 0 || state == WINDOW_TAKING);
    RuneSnapshot s;
    memset(&s, 0, sizeof(s));
    memcpy(s.words, rune_words, sizeof(s.words));
    if (available || open) {
        s.open = open || source_count > 0;
        s.state = state;
        s.count = open ? i32(window + WINDOW_COUNT) : 0;
        if (s.count < 0 || s.count > 3) s.count = 0;
        for (int k = 0; k < 3; ++k) s.selected[k] = k < s.count ? i32(window + WINDOW_RUNES + 4u * (unsigned)k) : -1;
        s.usable = carried;
        for (int w = 0; w < RUNE_WORD_COUNT; ++w) {
            RuneSource need[3];
            const int n = available && s.count < 3 ? missing_runes(w, s.selected, s.count, need) : -1;
            s.castable[w] = n > 0;
            if (n > 0) s.stone_mask[w] = stone_positions(w, window, &s, need, n);
        }
    }
    /* Detection only publishes choices. Input is sent exclusively after a dashboard tap. */
    int word = atomic_exchange(&pending_word, -1);
    if (preview_word >= 0) {
        /* A command is asynchronous. Never submit a second stone until the
         * window has acknowledged the exact letter at the requested index. */
        if (window != preview_window || state == 3 || (int)(tick - preview_until) > 0 ||
            (state == 0 && preview_count > 0)) {
            preview_word = -1;
        } else if (state == WINDOW_TAKING && s.count > preview_count) {
            if (word < 0 && s.count < 3 && s.count == preview_count + 1 && s.selected[preview_count] == preview_rune)
                word = preview_word;
            preview_word = -1;
        } else {
            word = -1; /* ignore duplicate taps during the transition */
        }
    }
    if (word >= 0) {
        RuneSource need[3];
        const int n = available ? missing_runes(word, s.selected, s.count, need) : -1;
        if (n <= 0) {
            printf("Dungeon Assist: rune word %d unavailable in state %d after %d letters\n", word, state, s.count);
        } else {
            /* RMZ is displayed in spelling order, but Z is the field stone
             * that opens the window for the two inventory stones R and M. */
            int next = 0;
            if (!open) for (int k = 0; k < n; ++k)
                if (need[k].source >= 0) { next = k; break; }
            const RuneSource pick = need[next];
            const int player = i32(unit + UNIT_SLOT);
            const int flag = (int)(call_virtual(unit, UNIT_ONLINE_FLAG) & 0xff);
            if (pick.source == -1 && open) {
                uint32_t used;
                memcpy(&used, (const void *)(uintptr_t)(window + WINDOW_USED), 4);
                used |= 1u << pick.rune;
                memcpy((void *)(uintptr_t)(window + WINDOW_USED), &used, 4);
            }
            preview_word = word;
            preview_count = s.count;
            preview_rune = pick.rune;
            preview_window = window;
            preview_until = tick + 120;
            GUEST_CALL(void, (RunestoneOn)(uintptr_t)(image + FN_RUNESTONE_ON), party, pick.source, player, pick.rune, flag);
            printf("Dungeon Assist: rune word %d step %d sent %c source %d for player %d\n",
                   word, s.count + 1, 'A' + pick.rune, pick.source, player);
            atomic_store(&status_code, STATUS_RUNES);
        }
    }
    if (window || tick % 6 == 0) publish_runes(&s);
    return open;
}

/* ---------- Auto Open ---------- */

typedef struct {
    uint64_t object;
    int tries;
} Tracked;

static struct {
    uint64_t object, vtable;
    int kind, step;
} job;
static Tracked tracked[MAX_TRACKED];
static int tracked_count;
static uint64_t tracked_world;
static unsigned ticks;
static uint64_t next_pick_ms, next_click_ms, focus_object;

static uint64_t monotonic_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + (uint64_t)ts.tv_nsec / 1000000;
}

static Tracked *track(uint64_t object, int add) {
    for (int i = 0; i < tracked_count; ++i)
        if (tracked[i].object == object) return &tracked[i];
    if (!add || tracked_count == MAX_TRACKED) return NULL;
    tracked[tracked_count] = (Tracked){object, 0};
    return &tracked[tracked_count++];
}

/* Keep retrying the same live target once a second, including while the thief is moving.
 * The native touch handler decides whether a repeated request is currently accepted. */
static int begin_click(uint64_t now_ms) {
    if (now_ms < next_click_ms) return 0;
    next_click_ms = now_ms + RETRY_MS;
    next_pick_ms = next_click_ms - AIM_LEAD_MS;
    Tracked *t = track(job.object, 0);
    if (t && t->tries < 0x7fffffff) ++t->tries;
    return 1;
}

/* The thief's AI (constructor 0x3d0b30, vtable 0xb77fa8). A request message (0x3d4b70) makes it look the record up with
 * 0x3d18a0(ai, id, ai + 0xa70), which stores the target and its record id (record +0x22) at +0xa88; it goes back to -1
 * when the job ends (0x3d4b43). So +0xa88 says which object the thief has taken on. */
enum { THIEF_AI_VTABLE = 0xb77fa8, THIEF_TARGET_ID = 0xa88, RECORD_ID = 0x22, WORLD_BEGIN = 0xa0, WORLD_END = 0xa8 };
static uint64_t thief_ai, thief_world;
static int thief_logged;

static int is_thief_ai(uint64_t a) { return plausible(a) && u64(a) == image + THIEF_AI_VTABLE; }

static uint64_t find_thief(uint64_t world) {
    if (thief_world == world && is_thief_ai(thief_ai)) return thief_ai;
    thief_world = world;
    thief_ai = 0;
    const uint64_t begin = u64(world + WORLD_BEGIN), end = u64(world + WORLD_END);
    int count = 0;
    if (plausible(begin) && end >= begin && !((end - begin) % 0x20) && (end - begin) / 0x20 <= 4096)
        for (uint64_t e = begin; e < end && !thief_ai; e += 0x20, ++count) {
            const uint64_t actor = u64(e + 8);
            if (!plausible(actor)) continue;
            if (is_thief_ai(actor)) thief_ai = actor;
            else if (is_thief_ai(ptr(actor + CURSOR_CONTROLLER))) thief_ai = ptr(actor + CURSOR_CONTROLLER);
        }
    if (thief_logged < 4) {
        ++thief_logged;
        printf("Dungeon Assist: thief AI %s (%d actors looked at)\n", thief_ai ? "found" : "not found", count);
    }
    return thief_ai;
}

/* The record id the thief is working on, or -1 (also when the thief is not known). */
static int thief_target(uint64_t world) {
    const uint64_t ai = find_thief(world);
    return ai ? i32(ai + THIEF_TARGET_ID) : -1;
}

static int eligible_kind(int kind) {
    return kind == DUNGEON_TREASURE_BOX || kind == DUNGEON_THIEF_EVENT;
}

typedef struct {
    uint64_t actor, controller;
    int32_t layer_a, layer_b;
} Pointer;

static int pointer_of(uint64_t world, int slot, Pointer *p) {
    memset(p, 0, sizeof(*p));
    p->actor = ptr(world + WORLD_CURSORS + (uint64_t)slot * CURSOR_STRIDE);
    p->controller = p->actor ? ptr(p->actor + CURSOR_CONTROLLER) : 0;
    if (!p->controller || u64(p->controller) != image + CURSOR_AI_VTABLE) return 0;
    const uint64_t context = call_virtual(p->controller, CONTROLLER_CONTEXT);
    if (!plausible(context)) return 0;
    const int32_t screen = i32(context + CONTEXT_SCREEN);
    p->layer_a = LAYER_A + screen * 0x2b;
    p->layer_b = LAYER_B + screen * 0x2b;
    return 1;
}

static void pointer_map(const Pointer *p, float x, float y, float out[2]) {
    float in[2] = {x, y};
    out[0] = out[1] = 0.0f;
    (void)GUEST_CALL(uint64_t, (ScreenToWorld)(uintptr_t)(image + FN_SCREEN_TO_WORLD), (uint64_t)(uintptr_t)out, p->layer_a, p->layer_b,
                                                              (uint64_t)(uintptr_t)in);
}

/* The pointer point whose actor lands on (tx, ty); 0 when the map cannot be inverted. */
static int pointer_for(const Pointer *p, float tx, float ty, float point[2]) {
    const float px = f32(p->controller + CONTROLLER_POINT), py = f32(p->controller + CONTROLLER_POINT + 4);
    const float d = 64.0f;
    float q0[2], qx[2], qy[2];
    pointer_map(p, px, py, q0);
    pointer_map(p, px + d, py, qx);
    pointer_map(p, px, py + d, qy);
    const float a = (qx[0] - q0[0]) / d, c = (qx[1] - q0[1]) / d; /* d world / d point x */
    const float b = (qy[0] - q0[0]) / d, e = (qy[1] - q0[1]) / d; /* d world / d point y */
    const float det = a * e - b * c;
    if (!isfinite(det) || fabsf(det) < 1e-6f) return 0;
    const float rx = tx - q0[0], ry = ty - q0[1];
    point[0] = px + (e * rx - b * ry) / det;
    point[1] = py + (a * ry - c * rx) / det;
    return isfinite(point[0]) && isfinite(point[1]);
}

static void object_target(const Pointer *p, uint64_t object, int kind, float *tx, float *ty) {
    if (kind == DUNGEON_THIEF_EVENT) {
        /* Same cached hit point/layer used by the native event touch test at 0x453bb0. */
        const float in[2] = {f32(object + 0xa84), f32(object + 0xa88)};
        int layer = *(const uint8_t *)(uintptr_t)(object + 0x24c) + 1;
        if (layer <= 0x2a) layer += p->layer_a - LAYER_A;
        float out[2];
        (void)GUEST_CALL(uint64_t, (ScreenToWorld)(uintptr_t)(image + FN_SCREEN_TO_WORLD), (uint64_t)(uintptr_t)out, p->layer_a, layer,
                                                              (uint64_t)(uintptr_t)in);
        *tx = out[0]; *ty = out[1];
        return;
    }
    const float x = f32(object + ACTOR_POSITION), y = f32(object + ACTOR_POSITION + 4), z = f32(object + ACTOR_POSITION + 8);
    float in[2] = {x + f32(object + ACTOR_HIT), y + f32(object + ACTOR_HIT + 4) + z + f32(object + ACTOR_HIT + 8)};
    int16_t layer;
    memcpy(&layer, (const void *)(uintptr_t)(object + ACTOR_LAYER), sizeof(layer));
    float out[2];
    (void)GUEST_CALL(uint64_t, (ScreenToWorld)(uintptr_t)(image + FN_SCREEN_TO_WORLD), (uint64_t)(uintptr_t)out, p->layer_a, layer,
                                                          (uint64_t)(uintptr_t)in);
    *tx = out[0];
    *ty = out[1];
}

/* Cursor update 0x39a947 reads +0x1bb. When it is zero, 0x39aa5e..0x39aba9 replaces the
 * click point with the player's feet even if we placed the pointer on the chest. Own activation
 * for the whole click sequence, just as a human pointer does, then restore the previous value. */
static struct { uint64_t actor, vtable; uint8_t previous; } pointer_activation;

static void activate_pointer(const Pointer *p) {
    uint8_t *active = (uint8_t *)(uintptr_t)(p->actor + ACTOR_ACTIVE);
    if (pointer_activation.actor != p->actor) {
        pointer_activation.actor = p->actor;
        pointer_activation.vtable = u64(p->actor);
        pointer_activation.previous = *active;
    }
    *active = 1;
}

static void release_pointer(uint64_t world, int slot) {
    if (!pointer_activation.actor) return;
    /* Resolve the live cursor again: never dereference the saved actor after a room/scene transition. */
    const uint64_t current = ptr(world + WORLD_CURSORS + (uint64_t)slot * CURSOR_STRIDE);
    if (current == pointer_activation.actor && u64(current) == pointer_activation.vtable)
        *(uint8_t *)(uintptr_t)(current + ACTOR_ACTIVE) = pointer_activation.previous;
    pointer_activation.actor = 0;
}

static void end_job(int status, uint64_t world, int slot) {
    release_pointer(world, slot);
    job.object = 0;
    atomic_store(&pad_phase, 0);
    atomic_store(&status_code, status);
}

static void run_job(uint64_t world, int slot, uint64_t now_ms) {
    Pointer p;
    if (!pointer_of(world, slot, &p)) {
        printf("Dungeon Assist: no pointer for slot %d, Auto Open waits\n", slot);
        end_job(STATUS_NO_POINTER, world, slot);
        return;
    }
    if (u64(job.object) != job.vtable) {
        end_job(STATUS_IDLE, world, slot);
        return;
    }
    if (job.step < JOB_RELEASE && !dungeon_objects_thief_action(u64(world + 0x20), job.object, job.kind)) {
        end_job(STATUS_IDLE, world, slot);
        return;
    }
    if (job.step == 0 || job.step == JOB_CLICK) {
        const uint64_t record = dungeon_objects_thief_action(u64(world + 0x20), job.object, job.kind);
        if (record && *(const uint8_t *)(uintptr_t)(record + RECORD_ID) == thief_target(world)) {
            printf("Dungeon Assist: the thief took the %s, pointer released\n", dungeon_kind_name(job.kind));
            end_job(STATUS_THIEF_GOING, world, slot);
            return;
        }
    }
    activate_pointer(&p);
    float tx, ty, point[2] = {0.0f, 0.0f};
    object_target(&p, job.object, job.kind, &tx, &ty);
    /* Inspect the point left by the game on the preceding frame, before placing it again. */
    const float previous_x = f32(p.actor + ACTOR_POSITION), previous_y = f32(p.actor + ACTOR_POSITION + 4);
    if (job.step < JOB_RELEASE) {
        if (!pointer_for(&p, tx, ty, point)) {
            printf("Dungeon Assist: pointer map not invertible, %s skipped\n", dungeon_kind_name(job.kind));
            end_job(STATUS_MISSED, world, slot);
            return;
        }
        /* An idle controller does not copy its point to the actor (+0xae8 == 0). Place both copies,
         * as the native cursor movement does at 0x39a3ce, so the hover/click sees the same point. */
        put_f32(p.actor + ACTOR_POSITION, tx);
        put_f32(p.actor + ACTOR_POSITION + 4, ty);
        put_f32(p.actor + ACTOR_POINT_COPY, tx);
        put_f32(p.actor + ACTOR_POINT_COPY + 4, ty);
        put_f32(p.controller + CONTROLLER_POINT, point[0]);
        put_f32(p.controller + CONTROLLER_POINT + 4, point[1]);
        put_f32(p.controller + CONTROLLER_VELOCITY, 0.0f);
        put_f32(p.controller + CONTROLLER_VELOCITY + 4, 0.0f);
    }
    if (job.step == JOB_FINGER) {
        /* The controller has moved the actor by now: the click only goes when it is on the object. */
        const float ax = previous_x, ay = previous_y;
        const float miss = hypotf(ax - tx, ay - ty);
        printf("Dungeon Assist: %s at (%.0f, %.0f): pointer (%.1f, %.1f), actor (%.0f, %.0f), off by %.0f\n",
               dungeon_kind_name(job.kind), tx, ty, point[0], point[1], ax, ay, miss);
        if (miss > kLanded) {
            end_job(STATUS_MISSED, world, slot);
            return;
        }
    }
    if (job.step == JOB_CLICK && !begin_click(now_ms)) {
        atomic_store(&pad_phase, 1); // Keep the resting finger, never emit an early or catch-up click.
        return;
    }
    atomic_store(&pad_phase, job.step >= JOB_CLICK && job.step < JOB_RELEASE ? 2 : job.step >= JOB_FINGER ? 1 : 0);
    if (++job.step >= JOB_END) {
        printf("Dungeon Assist: clicked %s\n", dungeon_kind_name(job.kind));
        end_job(STATUS_IDLE, world, slot);
    }
}

static void pick(uint64_t world, uint64_t now_ms) {
    if (now_ms < next_pick_ms) return;
    next_pick_ms = now_ms + SEARCH_MS;
    const uint64_t game = u64(world + 0x20);
    DungeonWorld w;
    if (!dungeon_objects_snapshot(&w) || !w.count) {
        atomic_store(&status_code, STATUS_IDLE);
        return;
    }
    /* The thief is already on its way to one of them: leave the pointer alone until that job ends. */
    const int busy = thief_target(world);
    if (busy >= 0) {
        for (int i = 0; i < w.count; ++i) {
            const uint64_t record = eligible_kind(w.objects[i].kind) ? dungeon_objects_thief_action(game, w.objects[i].address, w.objects[i].kind) : 0;
            if (record && *(const uint8_t *)(uintptr_t)(record + RECORD_ID) == busy) {
                atomic_store(&status_kind, w.objects[i].kind);
                atomic_store(&status_code, STATUS_THIEF_GOING);
                return;
            }
        }
    }
    const DungeonObject *best = NULL;
    float best_distance = 0.0f;
    for (int i = 0; i < w.count; ++i) {
        const DungeonObject *o = &w.objects[i];
        if (!eligible_kind(o->kind) || !o->thief_ready || o->opened == 1) continue;
        const float dx = fabsf(o->x - w.player_x), dy = fabsf(o->y - w.player_y);
        if (dx > kReachX || dy > kReachY) continue;
        const uint64_t action = dungeon_objects_thief_action(game, o->address, o->kind);
        if (!action) continue;
        if (o->address == focus_object) { best = o; break; }
        if (!best || dx < best_distance) best = o, best_distance = dx;
    }
    if (!best) {
        atomic_store(&status_code, STATUS_IDLE);
        return;
    }
    Tracked *t = track(best->address, 1);
    focus_object = best->address;
    next_pick_ms = now_ms + RETRY_MS; // Also rate-limit unsuccessful aiming attempts.
    job.object = best->address;
    job.vtable = u64(best->address); /* the snapshot may be frames old: the job ends if the object goes */
    job.kind = best->kind;
    job.step = 0;
    atomic_store(&status_kind, best->kind);
    atomic_store(&status_code, STATUS_AIMING);
    printf("Dungeon Assist: Auto Open: %s at (%.0f, %.0f), try %d\n", dungeon_kind_name(best->kind), best->x, best->y,
           t ? t->tries + 1 : 1);
}

/* The dashboard needs choices at 10 Hz, not a full event-tree walk and guest calls at 60 Hz.
 * A tap always bypasses the cadence and revalidates its sources; a preview polls until AddRune has opened the window. */
static int rune_refresh_due(unsigned tick) {
    return tick % RUNE_REFRESH == 0 || atomic_load(&pending_word) >= 0 || preview_word >= 0;
}

static void tick_body(uint64_t unit, int slot);
static _Atomic uint64_t tick_ns, tick_calls;

static uint64_t monotonic_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
}

/* Time spent in the tick since the last call (for the Perf line), and the number of ticks. */
uint64_t dungeon_assist_hook_ns_take(uint64_t *calls) {
    if (calls) *calls = atomic_exchange(&tick_calls, 0);
    return atomic_exchange(&tick_ns, 0);
}

void dungeon_assist_tick(uint64_t unit, int slot) {
    const uint64_t start = monotonic_ns();
    tick_body(unit, slot);
    atomic_fetch_add(&tick_ns, monotonic_ns() - start);
    atomic_fetch_add(&tick_calls, 1);
}

static void tick_body(uint64_t unit, int slot) {
    if (!image || !plausible(unit) || slot < 0 || slot > 3) return;
    ++ticks;
    const uint64_t now_ms = monotonic_ms();
    const int window_open = rune_refresh_due(ticks) ? rune_tick(unit, slot, ticks) : last_window_open;
    const uint64_t actor = ptr(unit + UNIT_ACTOR);
    const uint64_t world = actor ? ptr(actor + ACTOR_WORLD) : 0;
    if (!world) return;
    if (world != tracked_world) {
        release_pointer(world, slot);
        Pointer p;
        const int found = pointer_of(world, slot, &p);
        printf("Dungeon Assist: new stage (world %#llx), slot %d pointer %s (actor %#llx, controller vtable %#llx, layers %d/%d)\n",
               (unsigned long long)world, slot, found ? "found" : "NOT found", (unsigned long long)p.actor,
               p.controller ? (unsigned long long)(u64(p.controller) - image) : 0ull, found ? p.layer_a : -1,
               found ? p.layer_b : -1);
        tracked_world = world;
        tracked_count = 0;
        thief_ai = thief_world = 0;
        next_pick_ms = next_click_ms = focus_object = 0;
        job.object = 0;
        atomic_store(&pad_phase, 0);
    }
    const int user_busy = now_ms < atomic_load(&user_input_ms) + USER_QUIET_MS;
    if (job.object) {
        if (window_open || !atomic_load(&auto_open) || user_busy) {
            end_job(STATUS_IDLE, world, slot);
            return;
        }
        run_job(world, slot, now_ms);
        return;
    }
    if (!atomic_load(&auto_open)) {
        atomic_store(&status_code, STATUS_OFF);
        return;
    }
    if (window_open || user_busy) return;
    pick(world, now_ms);
}

void dungeon_assist_set_auto_open(int on) { atomic_store(&auto_open, on ? 1 : 0); }
int dungeon_assist_auto_open(void) { return atomic_load(&auto_open); }
int dungeon_assist_pad_phase(void) { return atomic_load(&pad_phase); }
void dungeon_assist_note_user_input(void) { atomic_store(&user_input_ms, monotonic_ms()); }

void dungeon_assist_status(char *out, int size) {
    static const char *kNames[DUNGEON_KIND_COUNT] = {"보물상자", "철문", "가고일 문", "열쇠구멍", "관", "플라스크", "나무상자", "철문 손잡이", "도둑 작업 대상"};
    const int kind = atomic_load(&status_kind);
    const char *name = kind >= 0 && kind < DUNGEON_KIND_COUNT ? kNames[kind] : "?";
    switch (atomic_load(&status_code)) {
    case STATUS_OFF: snprintf(out, (size_t)size, "도둑 오토 꺼짐"); break;
    case STATUS_AIMING: snprintf(out, (size_t)size, "%s 여는 중 (포인터 이동)", name); break;
    case STATUS_MISSED: snprintf(out, (size_t)size, "%s: 포인터가 닿지 않음 (화면 밖?)", name); break;
    case STATUS_NO_POINTER: snprintf(out, (size_t)size, "포인터를 찾지 못함"); break;
    case STATUS_THIEF_GOING: snprintf(out, (size_t)size, "도둑이 %s 여는 중", name); break;
    case STATUS_RUNES: snprintf(out, (size_t)size, "룬을 보냈습니다"); break;
    default: snprintf(out, (size_t)size, "대기 중: 터치하면 도둑이 대응하는 상자·문을 찾습니다"); break;
    }
}
