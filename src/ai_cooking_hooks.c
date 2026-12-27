/* AI Companion Cooking on the game: the camp snapshot, the per-seat virtual pads and the gates that let an AI seat's
 * native cursor take them. The sites are located by their bytes; the layout holds only where the camp's code is the
 * code the layout was read from. */
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ai_cooking.h"

#define LOG "AI Cooking: "
#define ANY (-1)

typedef struct {
    const short *bytes;
    size_t count;
    uint32_t anchor;
} SiteWindow;

/* Native code that must equal the reference once the displacements that move with the build are left out. */
typedef struct {
    const char *name;
    int site;
    uint32_t from_site, length;
    const uint8_t *relocations; /* gaps to each 4-byte displacement; 255 continues the gap */
    size_t relocation_count;
    uint64_t digest;
} Region;

#include "ai_cooking_regions.inc"

static const uint8_t kSiteLengths[AI_COOK_SITE_COUNT] = {6, 6, 7, 8, 8, 5, 5, 5, 5, 5, 6, 6, 5};
static const char *const kNames[AI_COOK_SITE_COUNT] = {
    "camp manager frame", "cursor pad",         "pad axis",          "cursor seat gate", "touch seat gate",
    "touch human test A", "touch human test B", "touch human test C", "confirm human test", "confirm pad",
    "station click handler", "plate click handler", "held device motion"};

/* The callees the replaced calls stand for: the local-human test and the seat's pad lookup. */
static const short kLocalHuman[] = {0x48, 0x8b, 0x8f, 0xe0, 0x21, 0x00, 0x00, 0x85, 0xc9, 0x75, 0x11, 0x48, 0x8d, 0x15, ANY, ANY,
                                    ANY,  ANY,  0x48, 0xc1, 0xe9, 0x20, 0xb0, 0x01, 0x85, 0x0a, 0x74, 0x02, 0x31, 0xc0, 0xc3};
static const short kSeatPad[] = {0x8b, 0xb7, 0xdc, 0x21, 0x00, 0x00, 0x81, 0xfe, 0xff, 0x00, 0x00, 0x00, 0x75, 0x03, 0x31,
                                 0xc0, 0xc3, 0x48, 0x8b, 0xbf, 0xd0, 0x21, 0x00, 0x00, 0xe9};
/* The camp's timer getter (the camp window's +0x738), called from before the manager frame. */
static const short kTimerGetter[] = {0x48, 0x8b, 0x87, 0x38, 0x07, 0x00, 0x00, 0xc3};
enum { TIMER_CALL_BEFORE_MANAGER = 0x11d1 };
/* A pad by index (stride 0x920, four pads) and the touch point's hit offsets. */
static const short kPadByIndex[] = {0x89, 0xf0, 0x48, 0x69, 0xc8, 0x20, 0x09, 0x00, 0x00, 0x31, 0xc0,
                                   0x48, 0x01, 0xf9, 0x83, 0xfe, 0x03, 0x48, 0x0f, 0x46, 0xc1, 0xc3};
static const short kHitX[] = {0x89, 0x45, 0xc8, 0x48, 0x8b, 0x83, 0xf0, 0x03, 0x00, 0x00, 0x48, 0x89, 0x45, 0xc0, 0xc5, 0xfa,
                              0x10, 0x83, 0x00, 0x2c, 0x00, 0x00, 0xc5, 0xfa, 0x58, 0x45, 0xc0, 0xc5, 0xfa, 0x11, 0x45, 0xc0};
static const short kHitYZ[] = {0xc5, 0xfa, 0x11, 0x45, 0xc0, 0xc5, 0xfa, 0x10, 0x83, 0x04, 0x2c, 0x00, 0x00, 0xc5,
                               0xfa, 0x58, 0x45, 0xc4, 0xc5, 0xfa, 0x11, 0x45, 0xc4, 0xc5, 0xfa, 0x10, 0x83, 0x08,
                               0x2c, 0x00, 0x00, 0xc5, 0xfa, 0x58, 0x45, 0xc8, 0xc5, 0xfa, 0x11, 0x45, 0xc8, 0xe8,
                               ANY,  ANY,  ANY,  ANY,  0x44, 0x0f, 0xbf, 0xab, 0x74, 0x02, 0x00, 0x00};

/* In the held-confirm path, the original cursor update calls the physical device
 * mover (0x3998d0 at 0x39a841 on HK 1.00). That routine ignores the virtual pad
 * and reads the real touch device via global 0x45260, overwriting +0xabc/+0xac0.
 * The existing complete cursor-region digest also covers this call and callee. */
static const short kHeldDeviceWindow[] = {
    0x41,0x8b,0x84,0x24,0xbc,0x0a,0x00,0x00,0x4c,0x89,0xe7,0x84,0xc9,
    0x41,0x89,0x84,0x24,0xb4,0x0a,0x00,0x00,0x41,0x8b,0x84,0x24,0xc0,0x0a,0x00,0x00,
    0x41,0x89,0x84,0x24,0xb8,0x0a,0x00,0x00,0x74,0x07,0xe8,ANY,ANY,ANY,ANY,
    0xeb,0x05,0xe8,ANY,ANY,ANY,ANY};
static const SiteWindow kHeldDeviceSite = {kHeldDeviceWindow, sizeof(kHeldDeviceWindow) / sizeof(short), 39};
static const short kHeldDeviceEntry[] = {
    0x55,0x48,0x89,0xe5,0x41,0x57,0x41,0x56,0x41,0x54,0x53,0x48,0x83,0xec,0x20,
    0x49,0x89,0xfc,0x49,0x8b,0x04,0x24,0xff,0x90,0xb0,0x07,0x00,0x00};

/* Where the sites were found in the builds whose executables were read; the other supported builds are searched. */
typedef struct {
    const char *game;
    uint32_t sites[AI_COOK_SITE_COUNT];
    uint32_t food_table;
} KnownBuild;

static const KnownBuild kBuilds[] = {
    {"CUSA10454-1.00",
     {0x37ce60, 0x39b880, 0x43cf0, 0x39ae86, 0x39b6df, 0x2b8c12, 0x2b8df6, 0x2b8ee6, 0x37e891, 0x37e89d, 0x3815a0, 0x389a50},
     0xbda4d0},
    {"CUSA10454-1.01",
     {0x37ce60, 0x39b880, 0x43cf0, 0x39ae86, 0x39b6df, 0x2b8c12, 0x2b8df6, 0x2b8ee6, 0x37e891, 0x37e89d, 0x3815a0, 0x389a50},
     0xbda4d0},
    {"CUSA07001-1.00",
     {0x37c3f0, 0x39ae00, 0x43640, 0x39a406, 0x39ac5f, 0x2b8122, 0x2b8306, 0x2b83f6, 0x37de21, 0x37de2d, 0x380b30, 0x388fe0},
     0xbd6180},
    {"CUSA07001-1.02",
     {0x37c750, 0x39b170, 0x436c0, 0x39a776, 0x39afcf, 0x2b84e2, 0x2b86c6, 0x2b87b6, 0x37e181, 0x37e18d, 0x380e90, 0x389340},
     0xbd6180},
    {"CUSA07001-1.03",
     {0x37c7a0, 0x39b1c0, 0x436c0, 0x39a7c6, 0x39b01f, 0x2b8532, 0x2b8716, 0x2b8806, 0x37e1d1, 0x37e1dd, 0x380ee0, 0x389390},
     0xbd6180},
    {"CUSA10209-1.00",
     {0x37c560, 0x39af70, 0x43700, 0x39a576, 0x39adcf, 0x2b82b2, 0x2b8496, 0x2b8586, 0x37df91, 0x37df9d, 0x380ca0, 0x389150},
     0xc1e200},
    {"CUSA10209-1.02", {0}, 0},
    {"CUSA10487-1.03", {0}, 0},
};

/* Where the camp keeps what the AI reads, relative to the objects named. */
typedef struct {
    uint32_t manager_owner, owner_units, units_game, game_party, game_ui, ui_timer, ui_window;
    uint32_t timer_frames, timer_paused, manager_state, manager_phase;
    int cooking_phase;
    uint32_t seat_base, seat_size, seat_kind, seat_flags, seat_pad;
    uint32_t units_cursors, cursor_stride, cursor_controller, cursor_active, cursor_x, cursor_y, cursor_held, held_offset;
    uint32_t units_begin, units_end, unit_entry, unit_object;
    uint32_t object_category, object_subtype, object_state, object_x, object_y, object_z, object_item, hit_x, hit_y, hit_z,
        record_class;
    uint32_t food_first, food_count, params_stride, params_value, params_special, params_duration;
    uint32_t params_bonus[2], params_seasoning, owner_camp;
    uint32_t vessel_food, utensil_level, utensil_placer;
    uint32_t game_pads, pad_size, pad_modal, pad_actions, action_size, action_raw, action_flag, action_count, action_disabled,
        action_blocked, action_source, action_total, pad_buttons, button_size;
    uint32_t manager_tutorial, manager_hover_units, manager_score, object_step, object_ai, ai_unit, unit_id_getter;
    uint32_t controller_press_latch;
    uint32_t controller_point, controller_velocity, cursor_point_copy;
    uint32_t plate_bites, food_target, food_quality;
    uint32_t station_controls[2]; /* min x, min y, max x, max y of the stir and remove controls */
    int stir_level_limit;
    int tutorial_done;
    int camp_category;
    int confirm_action;
} Layout;

static const Layout kLayout = {
    .manager_owner = 0x1e0, .owner_units = 0x998, .units_game = 0x20, .game_party = 0x80, .game_ui = 0xa8,
    .ui_timer = 0x738, .ui_window = 0x238, .timer_frames = 0x610, .timer_paused = 0x614,
    .manager_state = 0x5b, .manager_phase = 0x5c, .cooking_phase = 0,
    .seat_base = 0xa8, .seat_size = 0x23b0, .seat_kind = 0x21e0, .seat_flags = 0x21e4, .seat_pad = 0x21dc,
    .units_cursors = 0x1a0, .cursor_stride = 0x20, .cursor_controller = 0x9b8, .cursor_active = 0x1bb,
    .cursor_x = 0x3f0, .cursor_y = 0x3f4, .cursor_held = 0x3910, .held_offset = 0x3e8,
    .units_begin = 0xa0, .units_end = 0xa8, .unit_entry = 0x20, .unit_object = 8,
    .object_category = 0x2980, .object_subtype = 0x7b8, .object_state = 0x103, .object_x = 0x3f0,
    .object_y = 0x3f4, .object_z = 0x3f8, .object_item = 0x29c4, .hit_x = 0x2c00, .hit_y = 0x2c04, .hit_z = 0x2c08,
    .record_class = 0x27,
    .food_first = 113, .food_count = 40, .params_stride = 0x54, .params_value = 4,
    .params_special = 0x18, .params_duration = 0x30, .params_bonus = {0x08, 0x1c}, .params_seasoning = 0x40,
    .owner_camp = 0x4418,
    .vessel_food = 0x38c0, .utensil_level = 0x38c2, .utensil_placer = 0x4cb0,
    .game_pads = 0x110, .pad_size = 0x920, .pad_modal = 0x8dd, .pad_actions = 0xa0, .action_size = 0x30,
    .action_raw = 0, .action_flag = 0x14, .action_count = 0x15, .action_disabled = 0x11, .action_blocked = 0x13,
    .action_source = 0x28, .action_total = 0x2b, .pad_buttons = 0x28, .button_size = 5,
    .camp_category = 2,
    .confirm_action = 0x2a,
    .manager_tutorial = 0x5d, .manager_hover_units = 0xae0, .manager_score = 0xaec, .object_step = 0x104,
    .object_ai = 0x9b8, .ai_unit = 0x70, .unit_id_getter = 0xf8,
    .controller_press_latch = 0xb1b,
    /* The cursor update (0x39a332 in CUSA10209 1.00): the controller's own point += velocity, converted to the camp's space
     * (0x56f5e0) and stored in the cursor at +0x38fc and +0x3f0, only on frames the stick moved it. */
    .controller_point = 0xabc, .controller_velocity = 0xac4, .cursor_point_copy = 0x38fc,
    .plate_bites = 0x3bb8, .food_target = 0x3bb8, .food_quality = 0x3bbc,
    .station_controls = {0x3bbc, 0x3bd0},
    .stir_level_limit = 3,
    .tutorial_done = 0x13,
};

static const KnownBuild *find_build(const char *game) {
    for (size_t i = 0; game && i < sizeof(kBuilds) / sizeof(kBuilds[0]); ++i)
        if (!strcmp(game, kBuilds[i].game)) return &kBuilds[i];
    return NULL;
}

static int window_at(const uint8_t *image, uint64_t size, uint64_t at, const short *bytes, size_t count) {
    if (at > size || size - at < count) return 0;
    for (size_t i = 0; i < count; ++i)
        if (bytes[i] != ANY && image[at + i] != (uint8_t)bytes[i]) return 0;
    return 1;
}

/* How often the window occurs (counting stops at 2); `found` is its first match. */
static int count_window(const uint8_t *image, uint64_t size, const short *bytes, size_t count, uint64_t *found) {
    int matches = 0;
    if (count > size) return 0;
    for (const uint8_t *p = image, *end = image + (size - count) + 1; matches < 2 && (p = memchr(p, bytes[0], (size_t)(end - p)));
         ++p) {
        if (!window_at(image, size, (uint64_t)(p - image), bytes, count)) continue;
        if (!matches++) *found = (uint64_t)(p - image);
    }
    return matches;
}

static int call_target(const uint8_t *image, uint64_t size, uint64_t at, uint64_t *target) {
    int32_t rel;
    if (at + 5 > size || image[at] != 0xe8) return 0;
    memcpy(&rel, image + at + 1, sizeof(rel));
    const int64_t to = (int64_t)at + 5 + rel;
    if (to < 0 || (uint64_t)to >= size) return 0;
    *target = (uint64_t)to;
    return 1;
}

static int calls_shape(const uint8_t *image, uint64_t size, uint64_t at, const short *bytes, size_t count) {
    uint64_t target;
    return call_target(image, size, at, &target) && window_at(image, size, target, bytes, count);
}

static uint64_t region_digest(const uint8_t *code, const Region *r) {
    uint64_t hash = 0xcbf29ce484222325ull;
    uint32_t next = 0, skip = 0;
    size_t reloc = 0;
    while (reloc < r->relocation_count && r->relocations[reloc] == 255) next += 255, ++reloc;
    if (reloc < r->relocation_count) next += r->relocations[reloc++];
    else next = UINT32_MAX;
    for (uint32_t i = 0; i < r->length; ++i) {
        if (i == next) {
            skip = 4;
            uint32_t gap = 0;
            while (reloc < r->relocation_count && r->relocations[reloc] == 255) gap += 255, ++reloc;
            next = reloc < r->relocation_count ? next + gap + r->relocations[reloc++] : UINT32_MAX;
        }
        hash ^= skip ? 0u : code[i];
        hash *= 0x100000001b3ull;
        if (skip) --skip;
    }
    return hash;
}

uint64_t ai_cooking_find_food_table(const uint8_t *image, uint64_t size) {
    const uint64_t record = kLayout.params_stride, span = record * kLayout.food_count;
    uint64_t found = 0;
    int matches = 0;
    for (uint64_t at = 0; image && span <= size && at + span <= size; at += 4) {
        uint32_t index = 0;
        for (; index < kLayout.food_count; ++index) {
            int32_t value;
            memcpy(&value, image + at + index * record, sizeof(value));
            if (value != (int32_t)index) break;
        }
        if (index != kLayout.food_count) continue;
        if (matches++) return 0;
        found = at;
    }
    return found;
}

/* 0x56f5e0 as ai_cooking_locate found it, before any patch: a hook installed there later changes its first bytes. */
static const uint8_t *located_transform;
static uint64_t located_play_data;

/* The play data getter (0x81220 in CUSA10209 1.00) and the eaten-dish record it is used by (0x71d42..0x71d84): after the
 * last bite the game sets bit (food record) of +4/+0x27 for the frying pan or +8/+0x28 for the cooking pot, and unlocks
 * trophy 2 once all 40 + 40 are set. */
static const short kPlayDataGetter[] = {0x0f, 0xb6, 0x87, 0x15, 0xeb, 0x20, 0x00, 0x48, 0x8d, 0x0d, ANY,
                                        ANY,  ANY,  ANY,  0x48, 0x8b, 0x04, 0xc1, 0xc3};
static const short kEatenRecord[] = {0xbe, 0x01, 0x00, 0x00, 0x00, 0x44, 0x89, 0xe1, 0x41, 0x0f, 0xb6, 0xc7, 0xd3, 0xe6, 0x09,
                                     0x74, 0x82, 0x04, 0xeb, 0x1a, 0x41, 0x0f, 0xb6, 0xc7, 0xbf, 0x01, 0x00, 0x00, 0x00, 0x44,
                                     0x89, 0xe1, 0x0f, 0xb6, 0x74, 0x02, 0x27, 0xd3, 0xe7, 0x09, 0xf7, 0x40, 0x88, 0x7c, 0x02,
                                     0x27};

uint64_t ai_cooking_find_play_data(const uint8_t *image, uint64_t size) {
    uint64_t at = 0, record = 0;
    if (!image || count_window(image, size, kPlayDataGetter, sizeof(kPlayDataGetter) / sizeof(*kPlayDataGetter), &at) != 1 ||
        count_window(image, size, kEatenRecord, sizeof(kEatenRecord) / sizeof(*kEatenRecord), &record) != 1) return 0;
    int32_t rel;
    memcpy(&rel, image + at + 10, sizeof(rel));
    const int64_t table = (int64_t)at + 14 + rel;
    return table > 0 && (uint64_t)table + 8 * 256 <= size ? (uint64_t)table : 0;
}

int ai_cooking_read_eaten(uint64_t play_data_table, uint64_t game, uint64_t eaten[2]) {
    uint64_t save, data;
    uint32_t low[2];
    if (!play_data_table || !game) return 0;
    memcpy(&save, (const void *)(uintptr_t)(game + 0xe8), sizeof(save));
    if (!save || memcmp((const void *)(uintptr_t)(save + 4), "DCSD", 4)) return 0;
    const uint8_t user = *(const uint8_t *)(uintptr_t)(save + 0x20eb15);
    memcpy(&data, (const void *)(uintptr_t)(play_data_table + 8u * user), sizeof(data));
    if (!data) return 0;
    const uint8_t *play = (const uint8_t *)(uintptr_t)data;
    memcpy(low, play + 4, sizeof(low));
    for (int k = 0; k < 2; ++k) eaten[k] = low[k] | (uint64_t)play[0x27 + k] << 32;
    return 1;
}

enum { POINT_TRANSFORM = 0x56f5e0 };

const char *ai_cooking_locate(const uint8_t *image, uint64_t size, const char *game, AiCookSites *out) {
    static char reason[160];
    const KnownBuild *known = find_build(game);
    memset(out, 0, sizeof(*out));
    located_transform = NULL;
    located_play_data = 0;
    if (!known) return "not a supported build";
    if (!image) return "no game image";
    static const uint8_t transform_entry[] = {0x55,0x48,0x89,0xe5,0x41,0x57,0x41,0x56,0x53,0x50,0xc5,0xfa,0x10,0x01};
    if (!strcmp(game, "CUSA10209-1.00") && size >= POINT_TRANSFORM + sizeof(transform_entry) &&
        !memcmp(image + POINT_TRANSFORM, transform_entry, sizeof(transform_entry)))
        located_transform = image + POINT_TRANSFORM;
    for (int i = 0; i < AI_COOK_SITE_COUNT; ++i) {
        uint64_t at = 0;
        const SiteWindow *window = i == AI_COOK_SITE_HELD_DEVICE_MOTION ? &kHeldDeviceSite : &kWindows[i];
        const int matches = count_window(image, size, window->bytes, window->count, &at);
        if (matches != 1) {
            snprintf(reason, sizeof(reason), "the %s site was %s", kNames[i], matches ? "found more than once" : "not found");
            return reason;
        }
        out->sites[i] = (uint32_t)(at + window->anchor);
        if (known->sites[i] && out->sites[i] != known->sites[i]) {
            snprintf(reason, sizeof(reason), "the %s site is not where this build's executable has it", kNames[i]);
            return reason;
        }
    }
    for (int i = 0; i < AI_COOK_SITE_COUNT; ++i)
        for (int j = i + 1; j < AI_COOK_SITE_COUNT; ++j)
            if (out->sites[i] < out->sites[j] + kSiteLengths[j] && out->sites[j] < out->sites[i] + kSiteLengths[i])
                return "two camp sites overlap";
    for (int i = AI_COOK_SITE_HUMAN_TOUCH_A; i <= AI_COOK_SITE_HUMAN_CONFIRM; ++i)
        if (!calls_shape(image, size, out->sites[i], kLocalHuman, sizeof(kLocalHuman) / sizeof(*kLocalHuman)))
            return "a replaced call does not reach the local-human test";
    if (!calls_shape(image, size, out->sites[AI_COOK_SITE_HELD_DEVICE_MOTION], kHeldDeviceEntry,
                     sizeof(kHeldDeviceEntry) / sizeof(*kHeldDeviceEntry)))
        return "the held-device motion call differs";
    if (!calls_shape(image, size, out->sites[AI_COOK_SITE_CONFIRM_PAD], kSeatPad, sizeof(kSeatPad) / sizeof(*kSeatPad)))
        return "the confirm pad call does not reach the seat's pad lookup";
    const uint32_t manager = out->sites[AI_COOK_SITE_MANAGER_FRAME];
    if (manager < TIMER_CALL_BEFORE_MANAGER ||
        !calls_shape(image, size, manager - TIMER_CALL_BEFORE_MANAGER, kTimerGetter, sizeof(kTimerGetter) / sizeof(*kTimerGetter)))
        return "the camp timer getter differs";
    uint64_t at = 0;
    if (count_window(image, size, kPadByIndex, sizeof(kPadByIndex) / sizeof(*kPadByIndex), &at) != 1 ||
        count_window(image, size, kHitX, sizeof(kHitX) / sizeof(*kHitX), &at) != 1 ||
        count_window(image, size, kHitYZ, sizeof(kHitYZ) / sizeof(*kHitYZ), &at) != 1)
        return "the pad or touch point layout differs";
    for (size_t i = 0; i < sizeof(kRegions) / sizeof(kRegions[0]); ++i) {
        const Region *r = &kRegions[i];
        const uint32_t site = out->sites[r->site];
        if (site < r->from_site || site - r->from_site + (uint64_t)r->length > size ||
            region_digest(image + site - r->from_site, r) != r->digest) {
            snprintf(reason, sizeof(reason), "the %s code differs from the verified code", r->name);
            return reason;
        }
    }
    for (int i = 0; i < AI_COOK_SITE_COUNT; ++i) memcpy(out->originals[i], image + out->sites[i], kSiteLengths[i]);
    const uint64_t table = ai_cooking_find_food_table(image, size);
    if (!table || (known->food_table && table != known->food_table)) return "the food table was not found exactly once";
    out->food_table = (uint32_t)table;
    located_play_data = ai_cooking_find_play_data(image, size);
    if (located_play_data) located_play_data += (uint64_t)(uintptr_t)image;
    return NULL;
}

int ai_cooking_build_known(const char *game) {
    const KnownBuild *known = find_build(game);
    return known && known->sites[0] != 0;
}

enum { PAD_BYTES = 0x920, PAD_BUTTONS = 0x18, NO_BUTTON = 0x18, FRESH_MS = 150, STATUS_FRAMES = 300, FRAMES_PER_SECOND = 60 };

typedef struct {
    unsigned pad_lookups, virtual_pads, axis_reads, gate_passes, human_tests, presses;
    unsigned frame_axis_reads, frame_pad_lookups;
    float consumed_x, consumed_y;
    float last_x, last_y;
} SeatCounters;

typedef struct {
    uint64_t cursor, controller, held_iface;
    int held_object;
} SeatNative;

static int selected;
static const char *active_game;
static int installed;
static void (*assist_observer)(void);
static void (*camp_observer)(uint64_t timer, int frames_left, int cooking, int remote);
static int (*time_frozen_query)(uint64_t timer);

/* Game thread only (the camp manager frame and the hooks it reaches). */
static uint64_t camp_manager;
static uint64_t seat_records[AI_COOK_SEATS], controllers[AI_COOK_SEATS];
static unsigned driven;
static _Alignas(16) uint8_t pads[AI_COOK_SEATS][PAD_BYTES];
static int pads_ready, confirm_raw = -1;
static AiCookInput inputs[AI_COOK_SEATS], last_inputs[AI_COOK_SEATS];
static uint64_t last_frame_ms;
static int assist_reported, summary_printed, online_logged;
static unsigned manager_frames, driving_frames, unreadable_frames, session_count;
static const uint8_t *image_base;
static uint64_t image_bytes;
static int last_frames_left;
static SeatCounters counters[AI_COOK_SEATS];
static const uint32_t kZero = 0;
static AiCookWorld camp_world;
static int camp_world_ready;
typedef uint64_t (GUEST_HOOK_ABI *PointTransform)(uint64_t, int32_t, int32_t, uint64_t);
static PointTransform point_transform;
static uint64_t point_game;
static struct { int source, destination; float origin[2], dx[2], dy[2]; } point_maps[16];
static int point_map_count;
static struct { uint64_t cursor; int valid; float x, y; } touch_anchor[AI_COOK_SEATS];

/* The camp as the bottom-screen dashboard reads it: a copy per frame under a sequence lock (odd while writing). */
static AiCookWorld published_world;
static atomic_uint published_seq;
static void publish_world(const AiCookWorld *w) {
    unsigned s = atomic_load_explicit(&published_seq, memory_order_relaxed);
    atomic_store_explicit(&published_seq, s + 1, memory_order_release);
    published_world = *w;
    atomic_store_explicit(&published_seq, s + 2, memory_order_release);
}

/* Copies the latest camp; returns its sequence number (changes every camp frame), or 0 when no camp was ever read. */
unsigned ai_cooking_snapshot(AiCookWorld *out) {
    for (int tries = 0; tries < 8; ++tries) {
        unsigned a = atomic_load_explicit(&published_seq, memory_order_acquire);
        if (a & 1u) continue;
        *out = published_world;
        atomic_thread_fence(memory_order_acquire);
        if (atomic_load_explicit(&published_seq, memory_order_relaxed) == a) return a;
    }
    return 0;
}

int ai_cooking_available(void) {
    return installed;
}

void ai_cooking_set_assist_observer(void (*observer)(void)) {
    assist_observer = observer;
}

void ai_cooking_set_camp_observer(void (*observer)(uint64_t timer, int frames_left, int cooking, int remote)) {
    camp_observer = observer;
}

void ai_cooking_set_time_frozen_query(int (*query)(uint64_t timer)) {
    time_frozen_query = query;
}

static uint64_t u64_at(uint64_t a) {
    uint64_t v;
    memcpy(&v, (const void *)(uintptr_t)a, sizeof(v));
    return v;
}

static int32_t i32_at(uint64_t a) {
    int32_t v;
    memcpy(&v, (const void *)(uintptr_t)a, sizeof(v));
    return v;
}

static uint16_t u16_at(uint64_t a) {
    uint16_t v;
    memcpy(&v, (const void *)(uintptr_t)a, sizeof(v));
    return v;
}

static float f32_at(uint64_t a) {
    float v;
    memcpy(&v, (const void *)(uintptr_t)a, sizeof(v));
    return v;
}

static uint8_t u8_at(uint64_t a) {
    return *(const uint8_t *)(uintptr_t)a;
}

static uint64_t now_ms(void) {
    struct timespec t;
    return timespec_get(&t, TIME_UTC) ? (uint64_t)t.tv_sec * 1000u + (uint64_t)t.tv_nsec / 1000000u : 0;
}

/* The hooks act only for seats the last camp frame drove; a camp that stopped running drives none. */
static int driven_seat(int seat) {
    return seat >= 0 && (driven >> seat & 1u) && now_ms() - last_frame_ms < FRESH_MS;
}

static int seat_of_record(uint64_t record) {
    for (int seat = 0; record && seat < AI_COOK_SEATS; ++seat)
        if (seat_records[seat] == record) return driven_seat(seat) ? seat : -1;
    return -1;
}

static int seat_of_pad(uint64_t pad) {
    for (int seat = 0; pad && seat < AI_COOK_SEATS; ++seat)
        if (pad == (uint64_t)(uintptr_t)pads[seat]) return driven_seat(seat) ? seat : -1;
    return -1;
}

static int any_seat_of_controller(uint64_t controller) {
    for (int seat = 0; controller && seat < AI_COOK_SEATS; ++seat)
        if (controllers[seat] == controller) return seat;
    return -1;
}

static uint8_t *action_entry(uint8_t *pad, int action) {
    const Layout *l = &kLayout;
    return pad + l->pad_actions + (uint32_t)action * l->action_size;
}

static int action_raw(const uint8_t *entry, int r) {
    int32_t raw;
    memcpy(&raw, entry + kLayout.action_raw + 4u * (uint32_t)r, sizeof(raw));
    return raw;
}

/* An AI seat's cursor reads its own pad: a copy of the player's in which no action reads a device (the player's input
 * never reaches it) and the camp confirm (action 0x2a, which the cursor update tests) sits alone on one raw button. */
static int build_pads(uint64_t game, uint64_t player_record) {
    const Layout *l = &kLayout;
    const uint64_t pads_base = u64_at(game + l->game_pads);
    uint32_t pad = u8_at(player_record + l->seat_pad);
    if (!pads_base) return 0;
    if (pad > 3) pad = 0;
    uint8_t template_pad[PAD_BYTES];
    memcpy(template_pad, (const void *)(uintptr_t)(pads_base + pad * l->pad_size), PAD_BYTES);
    uint32_t used_raw = 0;
    for (int action = 0; action < (int)l->action_total; ++action) {
        uint8_t *entry = action_entry(template_pad, action);
        memset(entry + l->action_source, 0, sizeof(uint64_t));
        int count = entry[l->action_count];
        if (count > 4) count = 4;
        for (int r = 0; r < count; ++r) {
            const int raw = action_raw(entry, r);
            if (raw >= 0 && raw < PAD_BUTTONS) used_raw |= 1u << raw;
        }
    }
    confirm_raw = -1;
    for (int raw = PAD_BUTTONS - 1; raw >= 0 && confirm_raw < 0; --raw)
        if (!(used_raw >> raw & 1u)) confirm_raw = raw;
    if (confirm_raw < 0) {
        uint8_t *entry = action_entry(template_pad, l->confirm_action);
        confirm_raw = entry[l->action_count] ? action_raw(entry, 0) : -1;
        if (confirm_raw < 0 || confirm_raw >= PAD_BUTTONS) return 0;
    }
    uint8_t *confirm = action_entry(template_pad, l->confirm_action);
    const int32_t raw = confirm_raw;
    memcpy(confirm + l->action_raw, &raw, sizeof(raw));
    confirm[l->action_flag] = 0;
    confirm[l->action_count] = 1;
    confirm[l->action_disabled] = 0;
    confirm[l->action_blocked] = 0;
    template_pad[l->pad_modal] = 1;
    memset(template_pad + l->pad_buttons, 0, PAD_BUTTONS * l->button_size);
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) memcpy(pads[seat], template_pad, PAD_BYTES);
    printf(LOG "virtual pads built from pad %u: camp confirm (action 0x%x) on raw button %d, device sources cleared\n", pad,
           l->confirm_action, confirm_raw);
    return 1;
}

static void press_confirm(int seat, int press) {
    const Layout *l = &kLayout;
    if (confirm_raw < 0) return;
    const int was = last_inputs[seat].button;
    if (press && !was) ++counters[seat].presses;
    uint8_t *button = pads[seat] + l->pad_buttons + (uint32_t)confirm_raw * l->button_size;
    button[0] = (uint8_t)(press != 0);
    button[1] = (uint8_t)(press && !was);
    /* Native action release (0x445b0 in CUSA10209 1.00) reads pad + raw*5 + 0x2b,
     * i.e. button[3]. Writing [4] made held presses visible but never delivered their release. */
    button[3] = (uint8_t)(!press && was);
    button[4] = 0;
    if (press != was) ai_cooking_record_input(seat, button[0], button[1], button[3]);
}

static AiCookGroup group_of(int subtype, int *index) {
    if (subtype < 4) return *index = subtype, AI_COOK_STATION;
    if (subtype < 8) return *index = subtype - 4, AI_COOK_CARRIER;
    if (subtype < 0xc) return *index = subtype - 8, AI_COOK_COOKWARE;
    if (subtype < 0x10) return *index = subtype - 0xc, AI_COOK_PLATE;
    return *index = subtype - 0x10, AI_COOK_FOOD;
}

/* The unit id getter is a virtual call; only a plain field read (movzx from rdi) is followed, never called. */
static int unit_id_of(uint64_t object) {
    const Layout *l = &kLayout;
    if (!image_base) return -1;
    const uint64_t ai = u64_at(object + l->object_ai), unit = ai ? u64_at(ai + l->ai_unit) : 0;
    const uint64_t vtable = unit ? u64_at(unit) : 0, base = (uint64_t)(uintptr_t)image_base;
    if (!vtable || vtable < base || vtable + l->unit_id_getter + 8 > base + image_bytes) return -1;
    const uint64_t function = u64_at(vtable + l->unit_id_getter);
    if (function < base || function + 9 > base + image_bytes) return -1;
    const uint8_t *code = (const uint8_t *)(uintptr_t)function;
    uint32_t field;
    if (code[0] == 0x0f && code[1] == 0xb7 && code[2] == 0x47 && code[4] == 0xc3) field = code[3];
    else if (code[0] == 0x0f && code[1] == 0xb7 && code[2] == 0x87 && code[7] == 0xc3) memcpy(&field, code + 3, 4);
    else return -1;
    return field < 0x400 ? u16_at(unit + field) : -1;
}

static int linked_word(uint64_t at) {
    const int16_t v = (int16_t)u16_at(at);
    return v < 0 ? -1 : v;
}

static int control_ok(const float r[4]) {
    for (int i = 0; i < 4; ++i)
        if (!(fabsf(r[i]) < 4096.0f)) return 0;
    return r[0] < r[2] && r[1] < r[3];
}

static void read_controls(uint64_t station, AiCookObject *obj) {
    obj->controls_valid = 1;
    for (int c = 0; c < 2; ++c) {
        for (int i = 0; i < 4; ++i) obj->control[c][i] = f32_at(station + kLayout.station_controls[c] + 4u * (uint32_t)i);
        obj->controls_valid &= control_ok(obj->control[c]);
    }
}

static int in_control(const float r[4], float x, float y) {
    return x >= r[0] && x <= r[2] && y >= r[1] && y <= r[3];
}

/* Native cursor update 0x39a3ce maps controller layer 41 to actor layer 40.
 * Cooking objects can be in another layer. Use that same native transform instead
 * of mixing world positions, cursor positions, and an untrained regression fit.
 * Only affine coefficients per layer pair are cached, for this manager frame. */
static int map_point(int destination, int source, float x, float y, float out[2]) {
    if (!point_transform || !point_game) return 0;
    int index = 0;
    while (index < point_map_count && (point_maps[index].source != source || point_maps[index].destination != destination)) ++index;
    if (index == point_map_count) {
        if (index == 16) return 0;
        float a[2], b[2], c[2], in[2] = {0, 0};
        (void)GUEST_CALL(uint64_t, point_transform, (uint64_t)(uintptr_t)a, destination, source, (uint64_t)(uintptr_t)in);
        in[0] = 64;
        (void)GUEST_CALL(uint64_t, point_transform, (uint64_t)(uintptr_t)b, destination, source, (uint64_t)(uintptr_t)in);
        in[0] = 0; in[1] = 64;
        (void)GUEST_CALL(uint64_t, point_transform, (uint64_t)(uintptr_t)c, destination, source, (uint64_t)(uintptr_t)in);
        for (int axis = 0; axis < 2; ++axis) {
            if (!isfinite(a[axis]) || !isfinite(b[axis]) || !isfinite(c[axis])) return 0;
            point_maps[index].origin[axis] = a[axis];
            point_maps[index].dx[axis] = (b[axis] - a[axis]) / 64;
            point_maps[index].dy[axis] = (c[axis] - a[axis]) / 64;
        }
        point_maps[index].source = source; point_maps[index].destination = destination;
        ++point_map_count;
    }
    for (int axis = 0; axis < 2; ++axis)
        out[axis] = point_maps[index].origin[axis] + point_maps[index].dx[axis] * x + point_maps[index].dy[axis] * y;
    return isfinite(out[0]) && isfinite(out[1]);
}

static int native_controller_point(float x, float y, float out[2]) {
    if (!point_game) return 0;
    const int screen = i32_at(point_game + 0x74) * 0x2b;
    float a[2], b[2], c[2];
    if (!map_point(40 + screen, 41 + screen, 0, 0, a) ||
        !map_point(40 + screen, 41 + screen, 1, 0, b) ||
        !map_point(40 + screen, 41 + screen, 0, 1, c)) return 0;
    const float ax = b[0] - a[0], ay = b[1] - a[1], bx = c[0] - a[0], by = c[1] - a[1];
    const float determinant = ax * by - ay * bx;
    if (!isfinite(determinant) || fabsf(determinant) < 1e-6f) return 0;
    out[0] = (by * (x - a[0]) - bx * (y - a[1])) / determinant;
    out[1] = (ax * (y - a[1]) - ay * (x - a[0])) / determinant;
    return isfinite(out[0]) && isfinite(out[1]);
}

/* The camp's hover test for its objects is a rectangle, not the distance test of 0x28b820: the shared +0x8e8 (0x37e310 ->
 * 0x28b510) gets the object's rectangle from +0x8e0, on the point 0x28b790 makes (+0x3f0 plus the +0x2c00 offset, z folded
 * into y), and 0x77a0 maps its two corners from the object's layer (+0x274) to the cursor's (0x56f5e0) and tests the
 * cursor inside. Cookware (0x382f20) and plates (0x388cf0) keep (0, 0) at +0x3f0 and add a rectangle per subtype; a
 * station's rectangle is its cookware's (0x3807d0). The point aimed at is the rectangle's centre, mapped the same way.
 * Plate y: +150..+350, its top lowered by 30 (0x388de7) unless state 0xa4. */
static const float kCookwareRect[4][4] = {{-351, -210, -142, -25}, {-140, -237, 11, 10}, {13, -237, 197, 10}, {198, -182, 388, 2}};
static const float kPlateRectX[4][2] = {{-530, -227}, {-225, 6}, {7, 240}, {242, 519}};

static int rect_of(int subtype, int state, float r[4]) {
    if (subtype >= 8 && subtype < 12) {
        memcpy(r, kCookwareRect[subtype - 8], sizeof(float) * 4);
        return 1;
    }
    if (subtype >= 12 && subtype < 16) {
        r[0] = kPlateRectX[subtype - 12][0], r[2] = kPlateRectX[subtype - 12][1];
        r[1] = state == 0xa4 ? 150.0f : 120.0f, r[3] = 350.0f;
        return 1;
    }
    return 0;
}

/* Food (0x38c850): its point plus an int rectangle from 0x37db40, the record (subtype - 16) * 0x3c of the camp's
 * table (0x46af0: three tables, one per camp, counts from 0x46b10) at +0x28. The camp's index is
 * [[[[food + 0x998] + 0x240] + 0x9b8] + 0x1e0] + 0x4418. */
static const uint32_t kFoodRectTable[3] = {0xc1ef20, 0xc1f2b0, 0xc1f5c0};
static const int kFoodRectCount[3] = {15, 13, 17};

static int food_rect(uint64_t food, int subtype, float r[4]) {
    if (!image_base || subtype < 16) return 0;
    uint64_t p = u64_at(food + 0x998);
    if (p) p = u64_at(p + 0x240);
    if (p) p = u64_at(p + 0x9b8);
    if (p) p = u64_at(p + 0x1e0);
    if (!p) return 0;
    const int camp = i32_at(p + 0x4418);
    if (camp < 0 || camp > 2 || subtype - 16 >= kFoodRectCount[camp]) return 0;
    const uint64_t record = (uint64_t)(uintptr_t)image_base + kFoodRectTable[camp] + (uint64_t)(subtype - 16) * 0x3c;
    const int x1 = i32_at(record + 0x28), y1 = i32_at(record + 0x2c), x2 = i32_at(record + 0x30), y2 = i32_at(record + 0x34);
    if (x2 < x1 || y2 < y1) return 0;
    r[0] = (float)x1, r[1] = (float)y1, r[2] = (float)x2, r[3] = (float)y2;
    return 1;
}

static void read_objects(uint64_t units, AiCookWorld *w) {
    const Layout *l = &kLayout;
    const uint64_t begin = u64_at(units + l->units_begin), end = u64_at(units + l->units_end);
    if (!begin || end < begin || (end - begin) % l->unit_entry || (end - begin) / l->unit_entry > 4096) return;
    for (uint64_t e = begin; e < end && w->object_count < AI_COOK_MAX_OBJECTS; e += l->unit_entry) {
        const uint64_t o = u64_at(e + l->unit_object);
        if (!o || i32_at(o + l->object_category) != l->camp_category) continue;
        const int subtype = i32_at(o + l->object_subtype);
        if (subtype < 0 || subtype >= 0x10 + 64) continue;
        AiCookObject *obj = &w->objects[w->object_count++];
        memset(obj, 0, sizeof(*obj));
        obj->address = o;
        obj->subtype = subtype;
        obj->group = group_of(subtype, &obj->index);
        obj->unit = unit_id_of(o);
        obj->state = u8_at(o + l->object_state);
        obj->step = u8_at(o + l->object_step);
        obj->x = f32_at(o + l->object_x);
        obj->y = f32_at(o + l->object_y);
        obj->z = f32_at(o + l->object_z);
        obj->hit_x = f32_at(o + l->hit_x);
        obj->hit_y = f32_at(o + l->hit_y);
        obj->hit_z = f32_at(o + l->hit_z);
        /* 0x28c120 adds the hit offset to the position, 0x4a480 folds z into y, 0x7990 measures the cursor against it. */
        obj->touch_x = obj->x + obj->hit_x;
        obj->touch_y = obj->y + obj->hit_y + obj->z + obj->hit_z;
        /* 0x77a0 maps the rectangle's two corners into the cursor's layer and takes their min/max. */
        float r[4];
        const int has_rect = rect_of(subtype, obj->state, r) || food_rect(o, subtype, r);
        if (has_rect) {
            r[0] += obj->touch_x, r[2] += obj->touch_x, r[1] += obj->touch_y, r[3] += obj->touch_y;
            obj->touch_x = (r[0] + r[2]) * 0.5f, obj->touch_y = (r[1] + r[3]) * 0.5f;
        }
        float projected[2], a[2], b[2];
        const int destination = point_game ? 40 + i32_at(point_game + 0x74) * 0x2b : 0;
        const int layer = (int16_t)u16_at(o + 0x274);
        if (point_game && map_point(destination, layer, obj->touch_x, obj->touch_y, projected)) {
            obj->touch_x = projected[0]; obj->touch_y = projected[1];
        }
        if (has_rect && point_game && map_point(destination, layer, r[0], r[1], a) && map_point(destination, layer, r[2], r[3], b)) {
            obj->rect[0] = fminf(a[0], b[0]), obj->rect[2] = fmaxf(a[0], b[0]);
            obj->rect[1] = fminf(a[1], b[1]), obj->rect[3] = fmaxf(a[1], b[1]);
            obj->has_rect = 1;
        } else if (has_rect && !point_game) {
            memcpy(obj->rect, r, sizeof(r));
            obj->has_rect = 1;
        }
        obj->positioned = obj->touch_x != 0.0f || obj->touch_y != 0.0f;
        obj->linked = obj->target = obj->level = obj->placer = obj->bites = -1;
        obj->item = -1;
        switch (obj->group) {
        case AI_COOK_FOOD:
            obj->item = (int)(u64_at(o + l->object_item) & 0x1ffffff);
            obj->target = linked_word(o + l->food_target);
            obj->quality = f32_at(o + l->food_quality);
            break;
        case AI_COOK_COOKWARE:
            obj->linked = linked_word(o + l->vessel_food);
            obj->level = (int8_t)u8_at(o + l->utensil_level);
            obj->placer = i32_at(o + l->utensil_placer);
            break;
        case AI_COOK_PLATE:
            obj->linked = linked_word(o + l->vessel_food);
            obj->bites = i32_at(o + l->plate_bites);
            break;
        case AI_COOK_STATION:
            obj->linked = linked_word(o + l->vessel_food);
            read_controls(o, obj);
            break;
        default: obj->linked = linked_word(o + l->vessel_food); break;
        }
    }
}

static AiCookSeatKind seat_kind(uint64_t record) {
    const Layout *l = &kLayout;
    const int32_t kind = i32_at(record + l->seat_kind);
    if (kind == -1) return AI_COOK_SEAT_EMPTY;
    if (kind != 0) return AI_COOK_SEAT_REMOTE;
    return (uint32_t)i32_at(record + l->seat_flags) & 1u ? AI_COOK_SEAT_AI : AI_COOK_SEAT_HUMAN;
}

/* The manager frame runs its cooking branch only in phase 0 with frames left on the timer; the game's own
 * "camp is interactive" test also wants no camp window (tutorial or message) open. */
static const char *camp_gate(uint64_t manager, uint64_t ui, uint64_t timer, int frames_left) {
    const Layout *l = &kLayout;
    if (!timer) return "no camp timer";
    if (u8_at(manager + l->manager_phase) != l->cooking_phase) return "camp phase is not cooking";
    if (frames_left <= 0) return "timer at zero";
    if (u8_at(timer + l->timer_paused)) return "timer paused";
    if (u64_at(ui + l->ui_window)) return "camp window open";
    return NULL;
}

/* The cursor's +0x3910 keeps the interface (object +0x3e8) of the last object it held; it counts as carried only while
 * that object is in its carried state. */
static int held_object(const AiCookWorld *w, uint64_t iface) {
    for (int i = 0; iface && i < w->object_count; ++i)
        if (iface == w->objects[i].address + kLayout.held_offset) return i;
    return -1;
}

static int carried_state(const AiCookObject *o) {
    return (o->group == AI_COOK_FOOD && o->state == AI_COOK_FOOD_HELD) ||
           (o->group == AI_COOK_CARRIER && o->state == AI_COOK_CARRIER_CARRIED);
}

static int read_world(uint64_t manager, AiCookWorld *w, uint64_t *game_out, uint64_t records[AI_COOK_SEATS],
                      SeatNative native[AI_COOK_SEATS]) {
    const Layout *l = &kLayout;
    memset(w, 0, sizeof(*w));
    w->camp = -1;
    memset(native, 0, sizeof(SeatNative) * AI_COOK_SEATS);
    w->gate = "camp not readable";
    const uint64_t owner = u64_at(manager + l->manager_owner);
    const uint64_t units = owner ? u64_at(owner + l->owner_units) : 0;
    const uint64_t game = units ? u64_at(units + l->units_game) : 0;
    const uint64_t party = game ? u64_at(game + l->game_party) : 0;
    const uint64_t ui = game ? u64_at(game + l->game_ui) : 0;
    if (!party || !ui) return 0;
    point_game = game;
    point_map_count = 0;
    read_objects(units, w);
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) {
        const uint64_t record = party + l->seat_base + (uint64_t)seat * l->seat_size;
        AiCookSeat *s = &w->seats[seat];
        SeatNative *n = &native[seat];
        records[seat] = record;
        s->kind = seat_kind(record);
        s->klass = (int8_t)u8_at(record + l->record_class);
        s->participant = record;
        const int16_t unit = (int16_t)u16_at(manager + l->manager_hover_units + 2u * (unsigned)seat);
        s->hover_unit = unit < 0 ? -1 : unit;
        n->held_object = -1;
        n->cursor = u64_at(units + l->units_cursors + (uint64_t)seat * l->cursor_stride);
        n->controller = n->cursor ? u64_at(n->cursor + l->cursor_controller) : 0;
        s->has_cursor = n->cursor && n->controller;
        if (!s->has_cursor) continue;
        s->active = u8_at(n->cursor + l->cursor_active);
        s->x = f32_at(n->cursor + l->cursor_x);
        s->y = f32_at(n->cursor + l->cursor_y);
        s->press_latch = u8_at(n->controller + l->controller_press_latch);
        n->held_iface = u64_at(n->cursor + l->cursor_held);
        n->held_object = held_object(w, n->held_iface);
        if (n->held_object >= 0 && carried_state(&w->objects[n->held_object])) s->held = w->objects[n->held_object].address;
    }
    const uint64_t timer = u64_at(ui + l->ui_timer);
    w->frames_left = timer ? i32_at(timer + l->timer_frames) : 0;
    w->timer = timer;
    w->tutorial_step = u8_at(manager + l->manager_tutorial);
    w->tutorial_active = w->tutorial_step != 0 && w->tutorial_step != l->tutorial_done;
    w->score_total = i32_at(manager + l->manager_score);
    const int camp = owner ? i32_at(owner + l->owner_camp) : -1;
    w->camp = camp >= 0 && camp < 3 ? camp : -1;
    w->gate = camp_gate(manager, ui, timer, w->frames_left);
    w->playing = w->gate == NULL;
    w->eaten_known = ai_cooking_read_eaten(located_play_data, game, w->eaten);
    *game_out = game;
    return 1;
}

#ifndef __ANDROID__
static void print_layout(const AiCookWorld *w) {
    for (int i = 0; i < w->object_count; ++i) {
        const AiCookObject *o = &w->objects[i];
        if (o->group == AI_COOK_FOOD) continue;
        printf(LOG "layout unit %d group %d index %d subtype %d: position (%.0f, %.0f, %.0f) + hit (%.0f, %.0f, %.0f) -> touch "
                   "(%.0f, %.0f)%s, state 0x%02x, linked %d\n",
               o->unit, (int)o->group, o->index, o->subtype, o->x, o->y, o->z, o->hit_x, o->hit_y, o->hit_z, o->touch_x,
               o->touch_y, o->positioned ? "" : " (origin: aimed through verified hover points)", (unsigned)o->state, o->linked);
    }
}

#endif

static void print_status(uint64_t manager, const AiCookWorld *w, int enabled, const char *gate) {
    const Layout *l = &kLayout;
    int ai_seats = 0, ingredients = 0, pots_free = 0;
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) ai_seats += w->seats[seat].kind == AI_COOK_SEAT_AI;
    for (int i = 0; i < w->object_count; ++i)
        ingredients += w->objects[i].group == AI_COOK_FOOD && w->objects[i].state == AI_COOK_IDLE;
    for (int pot = 0; pot < AI_COOK_POTS; ++pot) pots_free += ai_cooking_pot_state(w, pot) == AI_COOK_POT_AVAILABLE;
    printf(LOG "camp status: frames %u, AI driving frames %u, setting %s, state 0x%02x phase %d, timer %d frames (%.1f s), "
               "tutorial step %d%s, objects %d (idle food %d, free cookware %d), AI seats %d, gate %s%s\n",
           manager_frames, driving_frames, enabled ? "on" : "off", u8_at(manager + l->manager_state),
           u8_at(manager + l->manager_phase), w->frames_left, w->frames_left / (double)FRAMES_PER_SECOND, w->tutorial_step,
           w->tutorial_active ? " (tutorial running)" : "", w->object_count, ingredients, pots_free, ai_seats, gate ? gate : "open", w->time_frozen ? ", countdown held (time limits off)" : "");
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) {
        if (w->seats[seat].kind != AI_COOK_SEAT_AI) continue;
        SeatCounters *c = &counters[seat];
        const float moved = hypotf(w->seats[seat].x - c->last_x, w->seats[seat].y - c->last_y);
        char agent[256];
        ai_cooking_describe(w, seat, agent, sizeof(agent));
        printf(LOG "seat %d: %s, active %d, cursor (%.0f, %.0f) moved %.0f, hover %d, latch %d, stick (%.2f, %.2f) button %d, pad "
                   "lookups %u, virtual pads %u, axis reads %u, gate passes %u, human tests %u, presses %u | %s\n",
               seat, !w->seats[seat].has_cursor ? "no cursor" : driven_seat(seat) ? "driven" : gate ? gate : "waiting",
               w->seats[seat].active, w->seats[seat].x, w->seats[seat].y, moved, w->seats[seat].hover_unit, w->seats[seat].press_latch,
               inputs[seat].stick_x, inputs[seat].stick_y, inputs[seat].button, c->pad_lookups, c->virtual_pads, c->axis_reads,
               c->gate_passes, c->human_tests, c->presses, agent);
        c->last_x = w->seats[seat].x;
        c->last_y = w->seats[seat].y;
    }
}

static void begin_camp(uint64_t manager, const AiCookWorld *w) {
    static const char *const kinds[] = {"empty", "human", "CPU", "remote"};
    camp_manager = manager;
    pads_ready = 0;
    confirm_raw = -1;
    driven = 0;
    memset(touch_anchor, 0, sizeof(touch_anchor));
    assist_reported = summary_printed = online_logged = 0;
    manager_frames = driving_frames = unreadable_frames = 0;
    memset(counters, 0, sizeof(counters));
    memset(last_inputs, 0, sizeof(last_inputs));
    memset(inputs, 0, sizeof(inputs));
    AiCookCamp camp = {0};
    camp.seed = (uint32_t)now_ms() * 2654435761u ^ (uint32_t)manager ^ session_count * 0x9e3779b9u;
    camp.session = ++session_count;
    camp.build = active_game;
    const char *stick = getenv("DCP_AI_COOK_STICK"); /* 1: steer the cursors as the first version did */
    ai_cooking_set_touch(!(stick && *stick == '1'));
    ai_cooking_begin(&camp, w);
    printf(LOG "camp initialization, setting %s; seats:", ai_cooking_enabled() ? "on" : "off");
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat)
        printf(" [%d %s %s cursor=%s record=0x%llx]", seat, kinds[w->seats[seat].kind], w->seats[seat].klass >= 0 ? "" : "?",
               w->seats[seat].has_cursor ? "yes" : "no", (unsigned long long)w->seats[seat].participant);
    putchar('\n');
#ifndef __ANDROID__
    print_layout(w);
#endif
}

/* The controller's point maps to the cursor's point per axis (camp = scale * controller + offset). Learned from the
 * frames on which the game itself moved a cursor, so a placed cursor can leave its controller where the next stick push
 * continues from it instead of jumping back. */
static struct {
    double n[2], sx[2], sxx[2], sy[2], sxy[2];
    float last_cx[AI_COOK_SEATS], last_cy[AI_COOK_SEATS];
    int placed[AI_COOK_SEATS];
} mapping;

static void learn_mapping(int seat, const SeatNative *n) {
    if (!n->cursor || !n->controller) return;
    const float cx = f32_at(n->controller + kLayout.controller_point), cy = f32_at(n->controller + kLayout.controller_point + 4);
    const float px = f32_at(n->cursor + kLayout.cursor_x), py = f32_at(n->cursor + kLayout.cursor_y);
    const int moved = cx != mapping.last_cx[seat] || cy != mapping.last_cy[seat];
    mapping.last_cx[seat] = cx, mapping.last_cy[seat] = cy;
    if (!moved || mapping.placed[seat] || !isfinite(cx) || !isfinite(cy) || fabsf(cx) > 1e5f || fabsf(cy) > 1e5f) return;
    const double c[2] = {cx, cy}, p[2] = {px, py};
    for (int axis = 0; axis < 2; ++axis) {
        mapping.n[axis] += 1, mapping.sx[axis] += c[axis], mapping.sxx[axis] += c[axis] * c[axis];
        mapping.sy[axis] += p[axis], mapping.sxy[axis] += c[axis] * p[axis];
    }
}

/* The controller point that maps to `p` on `axis`, or 0 when the mapping is not known well enough yet. */
static int mapped_controller(int axis, float p, float *out) {
    const double n = mapping.n[axis], var = mapping.sxx[axis] * n - mapping.sx[axis] * mapping.sx[axis];
    if (n < 8 || var <= 1e-6 * n * n) return 0;
    const double scale = (mapping.sxy[axis] * n - mapping.sx[axis] * mapping.sy[axis]) / var;
    const double offset = (mapping.sy[axis] - scale * mapping.sx[axis]) / n;
    if (fabs(scale) < 1e-4) return 0;
    *out = (float)((p - offset) / scale);
    return 1;
}

/* Hover rejects a cursor before looking at its point unless +0x1bb is active (0x39a450,
 * called at 0x2b8274). A placed, stationary cursor does not get the native movement message that
 * normally activates it. Keep that flag only while we own this cursor, and restore it on release. */
static struct { uint64_t cursor; uint8_t previous; } touch_active[AI_COOK_SEATS];

static void release_cursor(int seat, uint64_t cursor) {
    if (touch_active[seat].cursor == cursor && cursor)
        *(uint8_t *)(uintptr_t)(cursor + kLayout.cursor_active) = touch_active[seat].previous;
    touch_active[seat].cursor = 0;
    touch_anchor[seat].valid = 0;
}

/* Touch placement: the cursor's point and its copy take the target; the controller stops and, with a known mapping,
 * moves to the matching point. */
static void activate_cursor(int seat, uint64_t cursor) {
    uint8_t *active = (uint8_t *)(uintptr_t)(cursor + kLayout.cursor_active);
    if (touch_active[seat].cursor != cursor) {
        touch_active[seat].cursor = cursor;
        touch_active[seat].previous = *active;
    }
    *active = 1;
}

static void place_cursor(int seat, const SeatNative *n, float x, float y) {
    activate_cursor(seat, n->cursor);
    touch_anchor[seat].cursor = n->cursor;
    touch_anchor[seat].valid = 1;
    touch_anchor[seat].x = x; touch_anchor[seat].y = y;
    float *point = (float *)(uintptr_t)(n->cursor + kLayout.cursor_x);
    float *copy = (float *)(uintptr_t)(n->cursor + kLayout.cursor_point_copy);
    point[0] = copy[0] = x;
    point[(kLayout.cursor_y - kLayout.cursor_x) / 4] = copy[1] = y;
    float *velocity = (float *)(uintptr_t)(n->controller + kLayout.controller_velocity);
    velocity[0] = velocity[1] = 0.0f;
    float native_point[2], cx, cy;
    const int native = native_controller_point(x, y, native_point);
    if (native) { cx = native_point[0]; cy = native_point[1]; }
    if (native || (mapped_controller(0, x, &cx) && mapped_controller(1, y, &cy))) {
        float *controller = (float *)(uintptr_t)(n->controller + kLayout.controller_point);
        controller[0] = cx, controller[1] = cy;
        mapping.last_cx[seat] = cx, mapping.last_cy[seat] = cy;
    }
    mapping.placed[seat] = 1;
}

static void hold_cursor(int seat, const SeatNative *native) {
    if (native->cursor && native->controller && touch_anchor[seat].valid &&
        touch_anchor[seat].cursor == native->cursor)
        place_cursor(seat, native, touch_anchor[seat].x, touch_anchor[seat].y);
}



static void manager_frame_body(GuestRegs *regs);
static _Atomic uint64_t frame_ns, frame_calls;

static uint64_t hook_now_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
}

/* Time spent in the camp manager hook since the last call (for the Perf line), and the number of calls. */
uint64_t ai_cooking_hook_ns_take(uint64_t *calls) {
    if (calls) *calls = atomic_exchange(&frame_calls, 0);
    return atomic_exchange(&frame_ns, 0);
}

static void GUEST_HOOK_ABI manager_frame_hook(GuestRegs *regs) {
    const uint64_t start = hook_now_ns();
    manager_frame_body(regs);
    atomic_fetch_add(&frame_ns, hook_now_ns() - start);
    atomic_fetch_add(&frame_calls, 1);
}

static void manager_frame_body(GuestRegs *regs) {
    const uint64_t manager = regs->rdi;
    SeatNative native[AI_COOK_SEATS];
    uint64_t game = 0, records[AI_COOK_SEATS];
    if (!manager) return;
    camp_world_ready = 0;
    if (!read_world(manager, &camp_world, &game, records, native)) {
        if (unreadable_frames++ % STATUS_FRAMES == 0)
            printf(LOG "camp manager 0x%llx: party or camp window not readable, AI waits\n", (unsigned long long)manager);
        driven = 0;
        return;
    }
    camp_world_ready = 1;
    if (manager != camp_manager || camp_world.frames_left > last_frames_left + 120) begin_camp(manager, &camp_world);
    last_frames_left = camp_world.frames_left;
    camp_world.frame = ++manager_frames;
    publish_world(&camp_world);
    int remote = 0;
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) remote |= camp_world.seats[seat].kind == AI_COOK_SEAT_REMOTE;
    if (remote && !online_logged++) puts(LOG "a remote player is seated; AI Cooking stays off in online camps");
    if (remote && ai_cooking_order_count() > 0) ai_cooking_order(-1, 0); /* a player joined during an order */
    if (camp_observer)
        camp_observer(camp_world.timer, camp_world.frames_left,
                      u8_at(manager + kLayout.manager_phase) == kLayout.cooking_phase, remote);
    camp_world.time_frozen = time_frozen_query && camp_world.timer && time_frozen_query(camp_world.timer);
    const int enabled = ai_cooking_enabled() && !remote;
    AiCookInput out[AI_COOK_SEATS];
    ai_cooking_frame(&camp_world, enabled, out);
    unsigned mask = ai_cooking_driven_mask();
    if (mask && !pads_ready) {
        pads_ready = build_pads(game, records[0]);
        if (!pads_ready) puts(LOG "the player's pad was not found; AI cursors stay native");
    }
    if (!pads_ready) mask = 0;
    memcpy(seat_records, records, sizeof(seat_records));
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) controllers[seat] = native[seat].controller;
    for (int seat = 0; seat < AI_COOK_SEATS; ++seat) {
        inputs[seat] = (mask >> seat & 1u) ? out[seat] : (AiCookInput){0};
        learn_mapping(seat, &native[seat]);
        mapping.placed[seat] = 0;
        if (inputs[seat].touch && native[seat].cursor && native[seat].controller) {
            /* Touch placement: the cursor's point is what the camp's hover test reads (+0x3f0, +0x3f4). */
            place_cursor(seat, &native[seat], inputs[seat].touch_x, inputs[seat].touch_y);
            inputs[seat].stick_x = inputs[seat].stick_y = 0.0f;
        }
        else if (mask >> seat & 1u) hold_cursor(seat, &native[seat]);
        /* Keep hover active while settling/pressing too: steer() emits no touch after arrival. */
        if ((mask >> seat & 1u) && native[seat].cursor) activate_cursor(seat, native[seat].cursor);
        else release_cursor(seat, native[seat].cursor);
        if (pads_ready) press_confirm(seat, inputs[seat].button);
        last_inputs[seat] = inputs[seat];
        counters[seat].frame_axis_reads = counters[seat].frame_pad_lookups = 0;
    }
    driven = mask;
    driving_frames += mask != 0;
    last_frame_ms = now_ms();
    const char *gate = remote ? "remote player seated" : camp_world.gate ? camp_world.gate : !enabled ? "setting off" : NULL;
#ifndef __ANDROID__
    if (manager_frames % STATUS_FRAMES == 1) print_status(manager, &camp_world, enabled, gate);
#else
    static int was_recording;
    const int recording = ai_cooking_recording();
    if (recording && (!was_recording || manager_frames % STATUS_FRAMES == 1))
        print_status(manager, &camp_world, enabled, gate);
    was_recording = recording;
#endif
    if (ai_cooking_served_any() && !assist_reported) {
        assist_reported = 1;
        if (assist_observer) assist_observer();
    }
    if (u8_at(manager + kLayout.manager_phase) != kLayout.cooking_phase && camp_world.frames_left <= 0 &&
        !summary_printed) {
        summary_printed = 1;
        puts(LOG "camp completion");
        print_status(manager, &camp_world, enabled, gate);
        ai_cooking_print_summary(&camp_world);
    }
}

static const AiCookObject *camp_object_at(uint64_t address) {
    if (!camp_world_ready || now_ms() - last_frame_ms >= FRESH_MS) return NULL;
    for (int i = 0; i < camp_world.object_count; ++i)
        if (camp_world.objects[i].address == address) return &camp_world.objects[i];
    return NULL;
}

/* Observes the station click handler (0x3815a0: rdi station, esi seat, rdx click point) and names the branch it takes:
 * cookware level > 0, a cursor carrying nothing, then the stir control while the level is below 3, else the remove
 * control; any other point returns without a command. */
static void GUEST_HOOK_ABI station_click_hook(GuestRegs *regs) {
    const AiCookObject *station = camp_object_at(regs->rdi);
    const int seat = (int)(int32_t)regs->rsi;
    if (!station || station->group != AI_COOK_STATION || seat < 0 || seat >= AI_COOK_SEATS || !regs->rdx) return;
    const float x = f32_at(regs->rdx), y = f32_at(regs->rdx + 4);
    const float *stir = station->control[AI_COOK_CONTROL_STIR], *remove = station->control[AI_COOK_CONTROL_REMOVE];
    const AiCookObject *pot = ai_cooking_object_of(&camp_world, AI_COOK_COOKWARE, station->index);
    const int level = pot ? (int8_t)u8_at(pot->address + kLayout.utensil_level) : -1;
    const char *branch;
    int accepted = 0;
    if (level <= 0) branch = "cookware level is 0 or empty";
    else if (camp_world.seats[seat].held) branch = "the cursor carries an object";
    else if (level < kLayout.stir_level_limit && in_control(stir, x, y)) branch = "STIR", accepted = 1;
    else if (in_control(remove, x, y)) branch = "REMOVE", accepted = 1;
    else if (in_control(stir, x, y)) branch = "point on the stir control at level 3 or more";
    else branch = "point outside the stir and remove controls";
    ai_cooking_native_click(seat, AI_COOK_STATION, station->index, branch, accepted, x, y);
}

/* Observes the plate click handler (0x389a50: rdi plate, esi seat): a carried dish goes onto an empty plate; with an
 * empty cursor only the plate's owner eats from it. */
static void GUEST_HOOK_ABI plate_click_hook(GuestRegs *regs) {
    const AiCookObject *plate = camp_object_at(regs->rdi);
    const int seat = (int)(int32_t)regs->rsi;
    if (!plate || plate->group != AI_COOK_PLATE || seat < 0 || seat >= AI_COOK_SEATS) return;
    const AiCookObject *held = camp_object_at(camp_world.seats[seat].held);
    const int food = linked_word(regs->rdi + kLayout.vessel_food);
    const char *branch;
    int accepted = 0;
    if (held && held->group == AI_COOK_CARRIER) branch = food < 0 ? (accepted = 1, "SERVE") : "plate already holds food";
    else if (held) branch = "carrying food that is not a dish";
    else if (food < 0) branch = "plate is empty";
    else if (plate->index != seat) branch = "not the plate's owner";
    else branch = "EAT", accepted = 1;
    ai_cooking_native_click(seat, AI_COOK_PLATE, plate->index, branch, accepted, camp_world.seats[seat].x, camp_world.seats[seat].y);
}

/* Every cursor's update asks for its pad first, so the lookups per seat count the native cursor updates. */
static void GUEST_HOOK_ABI get_pad_hook(GuestRegs *regs) {
    const int seat = any_seat_of_controller(regs->rdi);
    if (seat < 0) return;
    ++counters[seat].pad_lookups;
    ++counters[seat].frame_pad_lookups;
    if (!driven_seat(seat)) return;
    ++counters[seat].virtual_pads;
    regs->rax = (uint64_t)(uintptr_t)pads[seat];
    regs->skip = 1;
}

/* The axis reader takes the stick from the device the pad is bound to, not from the pad object. */
static void GUEST_HOOK_ABI pad_axis_hook(GuestRegs *regs) {
    const int seat = seat_of_pad(regs->rdi);
    if (seat < 0) return;
    ++counters[seat].axis_reads;
    ++counters[seat].frame_axis_reads;
    const int axis = (int)(int32_t)regs->rsi;
    const float value = axis == 2 || axis == 4 ? inputs[seat].stick_x : axis == 3 || axis == 5 ? inputs[seat].stick_y : 0.0f;
    if (axis == 2 || axis == 4) counters[seat].consumed_x = value;
    if (axis == 3 || axis == 5) counters[seat].consumed_y = value;
    memset(regs->xmm[0], 0, sizeof(regs->xmm[0]));
    memcpy(regs->xmm[0], &value, sizeof(value));
    regs->skip = 1;
}

/* `mov ecx,[rcx]; test [rax+0x21e4],ecx`: a zero mask lets a driven AI seat's cursor run. */
static void GUEST_HOOK_ABI cursor_gate_hook(GuestRegs *regs) {
    const int seat = seat_of_record(regs->rax);
    if (seat < 0) return;
    ++counters[seat].gate_passes;
    regs->rcx = (uint64_t)(uintptr_t)&kZero;
}

/* `mov eax,[rax]; test [rcx+0x21e4],eax`. */
static void GUEST_HOOK_ABI touch_gate_hook(GuestRegs *regs) {
    if (seat_of_record(regs->rcx) >= 0) regs->rax = (uint64_t)(uintptr_t)&kZero;
}

/* A replaced call of the local-human test (rdi the seat): true for a driven AI seat. */
static void GUEST_HOOK_ABI human_touch_hook(GuestRegs *regs) {
    const int seat = seat_of_record(regs->rdi);
    if (seat < 0) return;
    ++counters[seat].human_tests;
    regs->rax = 1;
    regs->skip = 1;
}

/* A replaced call of the seat's pad lookup. */
static void GUEST_HOOK_ABI confirm_pad_hook(GuestRegs *regs) {
    const int seat = seat_of_record(regs->rdi);
    if (seat < 0) return;
    regs->rax = (uint64_t)(uintptr_t)pads[seat];
    regs->skip = 1;
}

/* Keep the native press/release dispatch, but prevent physical touch-device
 * navigation from replacing an automated target during a held button. Manual
 * cursors, non-camp frames and stick-steering have no owned anchor and run normally. */
static void GUEST_HOOK_ABI held_device_motion_hook(GuestRegs *regs) {
    const int seat = any_seat_of_controller(regs->rdi);
    if (seat < 0 || !driven_seat(seat)) return;
    const uint64_t cursor = u64_at(regs->rdi + kLayout.manager_owner);
    if (!touch_anchor[seat].valid || touch_anchor[seat].cursor != cursor) return;
    const SeatNative native = {.cursor = cursor, .controller = regs->rdi};
    hold_cursor(seat, &native);
    regs->skip = 1;
}

static const GuestHookHandler kHandlers[AI_COOK_SITE_COUNT] = {
    manager_frame_hook, get_pad_hook,     pad_axis_hook,    cursor_gate_hook,  touch_gate_hook,
    human_touch_hook,   human_touch_hook, human_touch_hook, human_touch_hook, confirm_pad_hook,
    station_click_hook, plate_click_hook, held_device_motion_hook};
size_t ai_cooking_stub_bytes(const char *game) {
    return find_build(game) ? AI_COOK_SITE_COUNT * guest_hook_stub_size() : 0;
}

int ai_cooking_install(uint8_t *image, uint64_t size, uint64_t entry, const char *game, int online, const AiCookSites *sites,
                       const char *failure, uint8_t *stubs, size_t stubs_size) {
    installed = 0;
    if (!find_build(game)) {
        printf("AI Cooking: unavailable for %s: not a supported build\n", game ? game : "an unknown game build");
        return 0;
    }
    if (online) {
        puts("AI Cooking: unavailable while Online Play is on (offline camps only)");
        return 0;
    }
    if (!sites) {
        printf("AI Cooking: unavailable for %s: %s\n", game, failure && *failure ? failure : "the camp sites were not located");
        return 0;
    }
    GuestHook hooks[AI_COOK_SITE_COUNT];
    for (int i = 0; i < AI_COOK_SITE_COUNT; ++i) {
        hooks[i] = (GuestHook){kNames[i], sites->sites[i], kSiteLengths[i], {0}, kHandlers[i]};
        memcpy(hooks[i].original, sites->originals[i], kSiteLengths[i]);
    }
    size_t bad = 0;
    const GuestHookStatus status = guest_hooks_install(image, size, entry, NULL, hooks, AI_COOK_SITE_COUNT, stubs, stubs_size, &bad);
    if (status != GUEST_HOOK_OK) {
        printf("AI Cooking: unavailable for %s: %s (%s)\n", game, guest_hook_status_text(status), hooks[bad].name);
        return 0;
    }
    selected = 1;
    active_game = game;
    installed = 1;
    image_base = image;
    image_bytes = size;
    point_transform = located_transform && located_transform == image + POINT_TRANSFORM
                          ? (PointTransform)(uintptr_t)located_transform : NULL;
    if (!point_transform) puts("AI Cooking: the camp's point transform was not verified; aiming uses unmapped points");
    AiCookFood table[64];
    int first = 0;
    const int items = ai_cooking_read_food_table(image, size, sites->food_table, table, 64, &first);
    ai_cooking_set_food_table(table, first, items);
    if (!items) puts("AI Cooking: the game's food table was not found; ingredient choices ignore cooking times");
    printf("AI Cooking: available (%s, %s), setting %s\n", game,
           ai_cooking_build_known(game) ? "sites as in this build's executable" : "sites located and verified at startup",
           ai_cooking_enabled() ? "on" : "off");
    return 1;
}

int ai_cooking_read_food_table(const uint8_t *image, uint64_t size, uint64_t table, AiCookFood *out, int capacity, int *first_item) {
    const Layout *l = &kLayout;
    if (!image || !out || !first_item || !table) return 0;
    if ((int)l->food_count > capacity || table + (uint64_t)l->food_count * l->params_stride > size) return 0;
    for (uint32_t i = 0; i < l->food_count; ++i) {
        const uint8_t *record = image + table + (uint64_t)i * l->params_stride;
        int32_t index, value, special, total = 0;
        memcpy(&index, record, sizeof(index));
        if (index != (int32_t)i) return 0;
        memcpy(&value, record + l->params_value, sizeof(value));
        memcpy(&special, record + l->params_special, sizeof(special));
        for (int level = 0; level < 3; ++level) {
            int32_t frames;
            memcpy(&frames, record + l->params_duration + level * 4, sizeof(frames));
            out[i].level_frames[level] = frames;
            total += frames;
        }
        out[i].total_frames = total;
        out[i].value = value;
        out[i].special = special == 1;
        for (int block = 0; block < 2; ++block)
            for (int kind = 0; kind < 4; ++kind) {
                int32_t bonus;
                memcpy(&bonus, record + l->params_bonus[block] + 4 * kind, sizeof(bonus));
                out[i].bonus[block][kind] = bonus;
            }
        for (int type = 0; type < 5; ++type) memcpy(&out[i].seasoning[type], record + l->params_seasoning + 4 * type, sizeof(float));
    }
    *first_item = (int)l->food_first;
    return (int)l->food_count;
}

int ai_cooking_select_build_for_tests(const char *game) {
    point_transform = NULL;
    point_game = 0;
    point_map_count = 0;
    memset(touch_anchor, 0, sizeof(touch_anchor));
    selected = find_build(game) != NULL;
    active_game = selected ? game : NULL;
    camp_manager = 0;
    driven = 0;
    pads_ready = 0;
    confirm_raw = -1;
    return selected;
}

void ai_cooking_run_handler_for_tests(int site, GuestRegs *regs) {
    if (selected && site >= 0 && site < AI_COOK_SITE_COUNT) kHandlers[site](regs);
}

int ai_cooking_read_camp_for_tests(uint64_t manager, AiCookWorld *world) {
    SeatNative native[AI_COOK_SEATS];
    uint64_t game = 0, records[AI_COOK_SEATS];
    return selected && read_world(manager, world, &game, records, native);
}

void ai_cooking_observe_cursor_for_tests(int seat, uint64_t cursor, uint64_t controller, int place, float x, float y) {
    const SeatNative n = {.cursor = cursor, .controller = controller};
    learn_mapping(seat, &n);
    mapping.placed[seat] = 0;
    if (place == 2) hold_cursor(seat, &n);
    else if (place) place_cursor(seat, &n, x, y);
    else release_cursor(seat, cursor);
}

int ai_cooking_camp_time_frozen_for_tests(void) {
    return camp_world.time_frozen;
}

int ai_cooking_confirm_button_for_tests(void) {
    return pads_ready ? confirm_raw : -1;
}

void ai_cooking_confirm_input_for_tests(int seat, int press) {
    if (!selected || !pads_ready || seat < 0 || seat >= AI_COOK_SEATS) return;
    press_confirm(seat, press != 0);
    last_inputs[seat].button = press != 0;
}

void ai_cooking_transform_for_tests(uint64_t function, uint64_t game) {
    point_transform = (PointTransform)(uintptr_t)function;
    point_game = game;
    point_map_count = 0;
}
