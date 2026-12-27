// SPDX-License-Identifier: GPL-2.0-or-later
// The Android bottom-screen dashboard (Retroid Pocket Duo's second display): its own Dear ImGui context on the
// dashboard's OpenGL ES context. android/dash_gles.c owns the surface and the render thread and calls in here once per
// frame. Game state arrives only as snapshots (ai_cooking_snapshot); the dashboard never reads game memory itself.
#ifdef __ANDROID__

#include <cmath>
#include <chrono>
#include <mutex>
#include "dcp_settings.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <imgui.h>
#include <imgui_freetype.h>

#include "dcp_overlay.h"
#include "dcp_dash_viewport.h"
#include "../../src/dungeon_objects.h"
#include "../../src/dungeon_assist.h"
#include "../../src/dcp_touchscreen.h"
#include "ai_cooking.h"
#include "runtime_cheats.h"
#include "runtime_online_overlay.h"
#include "ai_cooking_recipes.h"

extern "C" unsigned dcp_dash_texture(int slot, int* w, int* h);
bool DcpDashGlInit();
void DcpDashGlNewFrame();
void DcpDashGlRender(ImDrawData* data);

namespace {

// files/dash_cache of whichever package runs this (the Box64 app or the FEX one), from the process name.
std::string DashDirPath() {
    std::string name;
    if (FILE* f = std::fopen("/proc/self/cmdline", "rb")) {
        char buf[256] = {};
        const size_t n = std::fread(buf, 1, sizeof(buf) - 1, f);
        std::fclose(f);
        name.assign(buf, strnlen(buf, n));
    }
    if (const size_t colon = name.find(':'); colon != std::string::npos) name.resize(colon);
    if (name.empty()) name = "dev.dcpsrc.android";
    return "/sdcard/Android/data/" + name + "/files/dash_cache/";
}
const std::string kDashDir = DashDirPath();

ImGuiContext* context = nullptr;
struct RuneRecord { std::string name, effect; };
std::vector<RuneRecord> rune_records;
std::vector<std::string> item_names; // ItemList_KR, one record per line; the record number is the item id
int tab = 0;
unsigned last_seq = 0;
bool stale_world = true;
AiCookWorld world;
bool have_world = false;
// Picture pager of the info tab: Java loads the files; a click leaves a request it polls (dcp_dash_poll_request).
std::atomic<int> pending_request{0};
DcpDashViewport manual_view;
struct { bool active; float scale, x, y, dx, dy; } pinch;

void LoadItemNames() {
    const std::string path = kDashDir + "text/ItemList_KR.txt";
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) {
        std::printf("Dash: %s missing\n", path.c_str());
        return;
    }
    std::string line;
    for (int c; (c = std::fgetc(f)) != EOF;) {
        if (c == '\n') {
            item_names.push_back(line);
            line.clear();
        } else {
            line.push_back(static_cast<char>(c));
        }
    }
    std::fclose(f);
}

void LoadRuneRecords() {
    const std::string path = kDashDir + "text/RuneWords.tsv";
    FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return;
    char line[1024];
    while (std::fgets(line, sizeof(line), file)) {
        std::string row(line);
        while (!row.empty() && (row.back() == '\n' || row.back() == '\r')) row.pop_back();
        const size_t split = row.find('\t');
        if (split != std::string::npos) rune_records.push_back({row.substr(0, split), row.substr(split + 1)});
    }
    std::fclose(file);
    if (rune_records.size() != RUNE_WORD_COUNT) rune_records.clear();
}

const char* Name(int id) {
    return id >= 0 && id < static_cast<int>(item_names.size()) ? item_names[id].c_str() : "?";
}

// Item ids: ingredient i -> frying-pan dish i + 547, cooking-pot dish i + 587 (ItemList order); seasonings 113..117.
constexpr int kPanDishOffset = 547;
constexpr int kPotDishOffset = 587;


// The game's own look: ink-brown ground, gold ornaments (grayscale sprites of its interface atlas, tinted), parchment text.
constexpr ImU32 kGold = IM_COL32(214, 174, 92, 255);
constexpr ImU32 kGoldDim = IM_COL32(120, 98, 56, 255);
constexpr ImU32 kParchment = IM_COL32(236, 222, 186, 255);
constexpr ImU32 kInkTop = IM_COL32(34, 24, 17, 255);
constexpr ImU32 kInkBottom = IM_COL32(12, 8, 6, 255);
enum Sprite { kImage = 0, kCorner = 1, kDivider = 2, kRibbon = 3, kFleur = 4, kDishes = 5, kMenuSkin = 6, kRunes = 7 };

void Sprite_(ImDrawList* dl, int slot, ImVec2 a, ImVec2 b, ImU32 tint, bool flip_x = false, bool flip_y = false) {
    int w = 0, h = 0;
    const unsigned tex = dcp_dash_texture(slot, &w, &h);
    if (!tex) {
        return;
    }
    dl->AddImage(static_cast<ImTextureID>(tex), a, b, ImVec2(flip_x ? 1 : 0, flip_y ? 1 : 0),
                 ImVec2(flip_x ? 0 : 1, flip_y ? 0 : 1), tint);
}

float SpriteAspect(int slot) {
    int w = 0, h = 0;
    return dcp_dash_texture(slot, &w, &h) && h ? static_cast<float>(w) / h : 1.0f;
}

// One set of bounds for the frame, title, navigation and content; window padding is applied explicitly.
struct DashLayout {
    static constexpr float margin = 24, inset = 24;
    ImVec2 panel_pos, panel_size, content_pos, content_size, rail_pos, rail_size;
    explicit DashLayout(ImVec2 size) {
        panel_pos = ImVec2(margin, 128);
        panel_size = ImVec2(size.x - panel_pos.x - margin, size.y - panel_pos.y - margin);
        content_pos = ImVec2(panel_pos.x + inset, panel_pos.y + inset);
        content_size = ImVec2(panel_size.x - 2 * inset, panel_size.y - 2 * inset);
        rail_pos = ImVec2(424, 20);
        rail_size = ImVec2(size.x - rail_pos.x - margin, 84);
    }
};

// Original Menu bank packed by tools/dashboard_skin.py. Coordinates are kept in atlas pixels.
void Skin(ImDrawList* dl, ImVec2 pos, ImVec2 size, float x, float y, float w, float h,
          ImU32 tint = IM_COL32_WHITE) {
    int tw = 0, th = 0;
    const unsigned tex = dcp_dash_texture(kMenuSkin, &tw, &th);
    if (!tex || tw <= 0 || th <= 0) return;
    dl->AddImage(static_cast<ImTextureID>(tex), pos, ImVec2(pos.x + size.x, pos.y + size.y),
                 ImVec2(x / tw, y / th), ImVec2((x + w) / tw, (y + h) / th), tint);
}

void MenuPanel(ImDrawList* dl, ImVec2 pos, ImVec2 size, int opacity = 230, ImU32 edge_color = IM_COL32(180, 156, 116, 230)) {
    dl->AddRectFilled(ImVec2(pos.x + 10, pos.y + 10), ImVec2(pos.x + size.x - 10, pos.y + size.y - 10),
                      IM_COL32(16, 12, 10, opacity));
    // Preserve the original tower-menu's charred parchment edges; stretch only their straight sections.
    const float edge = std::fmin(24.0f, std::fmin(size.x, size.y) / 3);
    const float dst_x[] = {0, edge, size.x - edge, size.x};
    const float dst_y[] = {0, edge, size.y - edge, size.y};
    const float src_x[] = {1280, 1304, 1512, 1536};
    const float src_y[] = {0, 24, 88, 112};
    for (int y = 0; y < 3; ++y) for (int x = 0; x < 3; ++x) {
        if (x == 1 && y == 1) continue;
        Skin(dl, ImVec2(pos.x + dst_x[x], pos.y + dst_y[y]),
             ImVec2(dst_x[x + 1] - dst_x[x], dst_y[y + 1] - dst_y[y]),
             src_x[x], src_y[y], src_x[x + 1] - src_x[x], src_y[y + 1] - src_y[y],
             edge_color);
    }
}

void DrawBackdrop(ImVec2 size) {
    const DashLayout layout(size);
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    dl->AddRectFilled(ImVec2(0, 0), size, kInkBottom);
    Skin(dl, ImVec2(0, 0), size, 0, 0, 1280, 960);
    dl->AddRectFilledMultiColor(ImVec2(0, 0), size, IM_COL32(20, 13, 8, 80), IM_COL32(8, 6, 5, 150),
                                IM_COL32(8, 6, 5, 180), IM_COL32(20, 13, 8, 110));
    MenuPanel(dl, layout.panel_pos, layout.panel_size);
    // Keep the original nameplate close to its native proportions.
    const ImVec2 sign_pos(24, 28), sign_size(368, 64);
    Skin(dl, sign_pos, sign_size, 1280, 224, 442, 64);
    const ImVec2 text = ImGui::CalcTextSize("게임 메뉴");
    const ImVec2 pos(sign_pos.x + (sign_size.x - text.x) / 2, sign_pos.y + (sign_size.y - text.y) / 2);
    dl->AddText(ImVec2(pos.x + 2, pos.y + 2), IM_COL32(0, 0, 0, 255), "게임 메뉴");
    dl->AddText(pos, kParchment, "게임 메뉴");
}

bool TabButton(const char* label, ImVec2 size, bool selected) {
    ImGui::PushID(label);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const bool pressed = ImGui::InvisibleButton("tab", size);
    const bool held = ImGui::IsItemActive();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const int index = !std::strcmp(label, "던전") ? 0 : !std::strcmp(label, "요리") ? 1 : !std::strcmp(label, "설명서") ? 2 : !std::strcmp(label, "온라인") ? 3 : -1;
    const ImVec2 text = ImGui::CalcTextSize(label);
    const float art_w = index < 0 ? 0.0f : std::fmax(0.0f, std::fmin(88.0f, size.x - text.x - 40)), art_h = art_w * 180 / 280;
    const float group_width = art_w + (art_w > 0 ? 16 : 0) + text.x;
    const float left = pos.x + (size.x - group_width) / 2;
    const ImVec2 text_pos(left + art_w + (art_w > 0 ? 16 : 0), pos.y + (size.y - text.y) / 2);
    if (selected || held) {
        Skin(dl, ImVec2(text_pos.x - 16, pos.y + (size.y - 48) / 2), ImVec2(128, 48),
             1280, 352, 512, 64, IM_COL32(224, 186, 112, 230));
    }
    if (art_w > 0)
        Skin(dl, ImVec2(left, pos.y + (size.y - art_h) / 2), ImVec2(art_w, art_h),
             index * 320.0f, 1024, 280, 180, selected || held ? IM_COL32_WHITE : IM_COL32(176, 160, 133, 255));
    dl->AddText(ImVec2(text_pos.x + 1, text_pos.y + 2), IM_COL32(0, 0, 0, 180), label);
    dl->AddText(text_pos, selected || held ? IM_COL32(37, 24, 13, 255) : kParchment, label);
    ImGui::PopID();
    return pressed;
}

void SectionTitle(const char* title, const char* detail) {
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "%s", title);
    if (detail && detail[0]) {
        ImGui::PushFont(nullptr, 24);
        ImGui::TextDisabled("%s", detail);
        ImGui::PopFont();
    }
    ImGui::Dummy(ImVec2(0, 10));
}

bool GameButton(const char* label, ImVec2 size) {
    if (size.x <= 0) size.x = ImGui::CalcTextSize(label).x + 56;
    if (size.y <= 0) size.y = ImGui::GetTextLineHeight() + 28;
    ImGui::PushID(label);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const bool pressed = ImGui::InvisibleButton("action", size);
    const bool held = ImGui::IsItemActive();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    int tw = 0, th = 0;
    if (dcp_dash_texture(kMenuSkin, &tw, &th)) {
        // Horizontal three-slice: the inn nameplate's carved ends retain their size on small actions.
        const float cap = std::fmin(26.0f, size.x / 3);
        Skin(dl, pos, ImVec2(cap, size.y), 1280, 224, 36, 64);
        Skin(dl, ImVec2(pos.x + cap, pos.y), ImVec2(size.x - 2 * cap, size.y), 1316, 224, 370, 64);
        Skin(dl, ImVec2(pos.x + size.x - cap, pos.y), ImVec2(cap, size.y), 1686, 224, 36, 64);
        if (held) Skin(dl, pos, size, 1280, 352, 512, 64, IM_COL32(214, 174, 92, 80));
    } else {
        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(55, 36, 20, 255));
        Sprite_(dl, kRibbon, pos, ImVec2(pos.x + size.x, pos.y + size.y), kGold);
    }
    const ImVec2 text = ImGui::CalcTextSize(label);
    const ImVec2 text_pos(pos.x + (size.x - text.x) / 2, pos.y + (size.y - text.y) / 2);
    dl->AddText(ImVec2(text_pos.x + 1, text_pos.y + 2), IM_COL32(0, 0, 0, 255), label);
    dl->AddText(text_pos, held ? IM_COL32_WHITE : kParchment, label);
    ImGui::PopID();
    const ImVec2 drag = ImGui::GetMouseDragDelta(0, 0);
    return pressed && std::fabs(drag.x) + std::fabs(drag.y) < 12;
}

void Divider() {
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    const float line_y = pos.y + 8;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddLine(ImVec2(pos.x, line_y), ImVec2(pos.x + width, line_y), kGoldDim);
    // Keep the source ornament's proportions instead of flattening it across the entire screen.
    const float ornament_w = std::fmin(200.0f, width * 0.3f);
    const float ornament_h = ornament_w / SpriteAspect(kDivider);
    Sprite_(dl, kDivider, ImVec2(pos.x + (width - ornament_w) / 2, line_y - ornament_h / 2),
            ImVec2(pos.x + (width + ornament_w) / 2, line_y + ornament_h / 2), kGold);
    ImGui::Dummy(ImVec2(0, 22));
}

void ManualTab() {
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    if (avail.x <= 0 || avail.y <= 120) return;
    const ImVec2 start = ImGui::GetCursorPos();
    const float footer_height = 104;
    ImGui::BeginChild("manual_page", ImVec2(avail.x, avail.y - footer_height), false, ImGuiWindowFlags_NoScrollbar |
                      ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground);
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 area = ImGui::GetContentRegionAvail();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(origin, ImVec2(origin.x + area.x, origin.y + area.y), IM_COL32(7, 5, 4, 210), 4);
    int image_w = 0, image_h = 0;
    const unsigned tex = dcp_dash_texture(kImage, &image_w, &image_h);
    if (tex && image_w > 0 && image_h > 0 && area.x > 0 && area.y > 0) {
        const float fit = std::fmin(area.x / image_w, area.y / image_h);
        const float base_w = image_w * fit, base_h = image_h * fit;
        manual_view.Clamp(area.x, area.y, base_w, base_h);
        ImGui::InvisibleButton("page_gesture", area);
        if (pinch.active && pinch.x >= origin.x && pinch.x <= origin.x + area.x &&
            pinch.y >= origin.y && pinch.y <= origin.y + area.y) {
            manual_view.Transform(pinch.scale, pinch.x - origin.x, pinch.y - origin.y, pinch.dx, pinch.dy);
        } else if (!pinch.active && ImGui::IsItemActive() && ImGui::IsMouseDragging(0, 4.0f)) {
            manual_view.x += ImGui::GetIO().MouseDelta.x;
            manual_view.y += ImGui::GetIO().MouseDelta.y;
        }
        manual_view.Clamp(area.x, area.y, base_w, base_h);
        const ImVec2 pos(origin.x + manual_view.x, origin.y + manual_view.y);
        dl->PushClipRect(origin, ImVec2(origin.x + area.x, origin.y + area.y), true);
        dl->AddImage(static_cast<ImTextureID>(tex), pos,
                     ImVec2(pos.x + base_w * manual_view.zoom, pos.y + base_h * manual_view.zoom));
        dl->PopClipRect();
    } else {
        ImGui::TextWrapped("설명서 그림이 없습니다. 게임 리소스를 확인해 주세요.");
    }
    ImGui::EndChild();
    const char* hint = "두 손가락으로 확대 · 한 손가락으로 이동";
    ImGui::PushFont(nullptr, 24);
    ImGui::SetCursorPos(ImVec2(start.x + (avail.x - ImGui::CalcTextSize(hint).x) / 2,
                              start.y + avail.y - footer_height + 8));
    ImGui::TextDisabled("%s", hint);
    ImGui::PopFont();
    const float button_width = 200, button_gap = 16, button_height = 64;
    ImGui::SetCursorPos(ImVec2(start.x + (avail.x - 3 * button_width - 2 * button_gap) / 2,
                              start.y + avail.y - button_height));
    if (GameButton("< 이전", ImVec2(button_width, button_height))) {
        pending_request = (3 << 8) | 127;
        manual_view = {};
    }
    ImGui::SameLine(0, button_gap);
    if (GameButton("화면 맞춤", ImVec2(button_width, button_height))) manual_view = {};
    ImGui::SameLine(0, button_gap);
    if (GameButton("다음 >", ImVec2(button_width, button_height))) {
        pending_request = (3 << 8) | 129;
        manual_view = {};
    }
}

// Atlas cell of a dish in 5_dishes.png; false when the picture is missing.
bool DishCell(int item, int variant, unsigned* tex, ImVec2* uv0, ImVec2* uv1) {
    int w = 0, h = 0;
    *tex = dcp_dash_texture(kDishes, &w, &h);
    const int cell = (item - AI_COOK_FIRST_INGREDIENT) * 2 + variant;
    if (!*tex || w <= 0 || h <= 0 || cell < 0 || cell >= 70) return false;
    *uv0 = ImVec2((cell % 10) * 192.0f / w, (cell / 10) * 160.0f / h);
    *uv1 = ImVec2(uv0->x + 192.0f / w, uv0->y + 160.0f / h);
    return true;
}

// Whether the save has this dish as eaten (the record the game's own trophy reads).
bool DishEaten(int item, int variant) {
    return world.eaten[variant] >> (item - AI_COOK_FIRST_SEASONING) & 1;
}

// The plated dish as the camp scene draws it (dash_cache/ui/5_dishes.png: 10 x 7 cells of 192 x 160, ingredient
// order, frying pan then cooking pot; cut from the camp sprite banks on the Mac, never shipped in the repository).
// Returns true when the picture was tapped (a tap, not the end of a scrolling drag).
bool DishPicture(int item, int variant, bool selected, bool dim) {
    unsigned tex = 0;
    ImVec2 uv0, uv1;
    if (!DishCell(item, variant, &tex, &uv0, &uv1)) return false;
    const float height = 128.0f;
    const ImVec2 size(height * 192.0f / 160.0f, height);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::PushID(item * 2 + variant);
    const bool pressed = ImGui::InvisibleButton("dish", size);
    ImGui::PopID();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 end(pos.x + size.x, pos.y + size.y);
    if (selected) {
        dl->AddRectFilled(pos, end, IM_COL32(96, 70, 30, 255), 8.0f);
    }
    dl->AddImage(static_cast<ImTextureID>(tex), pos, end, uv0, uv1, dim ? IM_COL32(255, 255, 255, 130) : IM_COL32_WHITE);
    if (selected) {
        dl->AddRect(pos, end, kGold, 8.0f, 0, 3.0f);
    }
    if (world.eaten_known && !DishEaten(item, variant)) {
        ImGui::PushFont(nullptr, 24);
        const ImVec2 text = ImGui::CalcTextSize("안 먹어 봄");
        const ImVec2 tag(end.x + 8, pos.y + 4);
        dl->AddRectFilled(tag, ImVec2(tag.x + text.x + 16, tag.y + text.y + 8), IM_COL32(150, 44, 30, 255), 6.0f);
        dl->AddText(ImVec2(tag.x + 8, tag.y + 4), kParchment, "안 먹어 봄");
        ImGui::PopFont();
    }
    const ImVec2 drag = ImGui::GetMouseDragDelta(0, 0.0f);
    return pressed && std::fabs(drag.x) + std::fabs(drag.y) < 12.0f;
}

// The queue: four places filled from the left in the order asked, each with its picture and what is happening to it. A
// served dish leaves and the others move up.
void OrderQueue(const AiCookOrderEntry* queue, int count) {
    constexpr int places = AI_COOK_ORDER_MAX;
    constexpr float gap = 10, height = 92, picture_w = 84, picture_h = 70;
    const float width = (ImGui::GetContentRegionAvail().x - (places - 1) * gap) / places;
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImGui::PushFont(nullptr, 24);
    const float line = ImGui::GetTextLineHeight();
    for (int i = 0; i < AI_COOK_ORDER_MAX; ++i) {
        const ImVec2 pos(origin.x + i * (width + gap), origin.y), end(pos.x + width, pos.y + height);
        if (i >= count) {
            dl->AddRect(pos, end, kGoldDim, 8.0f);
            const ImVec2 text = ImGui::CalcTextSize("빈 자리");
            dl->AddText(ImVec2(pos.x + (width - text.x) / 2, pos.y + (height - text.y) / 2), kGoldDim, "빈 자리");
            continue;
        }
        const AiCookOrderEntry& e = queue[i];
        const bool active = e.stage != AI_COOK_STAGE_WAITING && e.stage != AI_COOK_STAGE_RETURNING;
        dl->AddRectFilled(pos, end, active ? IM_COL32(96, 70, 30, 255) : IM_COL32(40, 30, 20, 255), 8.0f);
        dl->AddRect(pos, end, active ? kGold : kGoldDim, 8.0f, 0, active ? 3.0f : 1.0f);
        unsigned tex = 0;
        ImVec2 uv0, uv1;
        const float top = pos.y + (height - picture_h) / 2;
        if (DishCell(e.item, e.variant, &tex, &uv0, &uv1))
            dl->AddImage(static_cast<ImTextureID>(tex), ImVec2(pos.x + 6, top), ImVec2(pos.x + 6 + picture_w, top + picture_h),
                         uv0, uv1, active ? IM_COL32_WHITE : IM_COL32(255, 255, 255, 150));
        const char* state = e.stage == AI_COOK_STAGE_COOKING      ? "익히는 중"
                            : e.stage == AI_COOK_STAGE_INGREDIENT ? "재료 넣는 중"
                            : e.stage == AI_COOK_STAGE_SERVING    ? "접시로"
                            : e.stage == AI_COOK_STAGE_RETURNING  ? "재료 기다림"
                                                                  : "대기";
        const float x = pos.x + 6 + picture_w + 8, wrap = end.x - 6 - x;
        const char* name = Name(e.item + (e.variant ? kPotDishOffset : kPanDishOffset));
        dl->PushClipRect(pos, end, true);
        const float name_h = std::fmin(ImGui::CalcTextSize(name, nullptr, false, wrap).y, 2 * line);
        dl->AddText(nullptr, 0, ImVec2(x, pos.y + 2 + (2 * line - name_h) / 2), kParchment, name, nullptr, wrap);
        dl->AddText(ImVec2(x, pos.y + 3 + 2 * line), active ? kGold : kGoldDim, state);
        // Three marks for the cooking levels: the dish is lifted at the third.
        if (e.stage == AI_COOK_STAGE_COOKING || e.stage == AI_COOK_STAGE_SERVING) {
            const int level = e.stage == AI_COOK_STAGE_SERVING ? 3 : e.level;
            for (int k = 0; k < 3; ++k) {
                const ImVec2 a(x + k * (wrap / 3), end.y - 8), b(a.x + wrap / 3 - 4, end.y - 4);
                dl->AddRectFilled(a, b, k < level ? kGold : IM_COL32(30, 22, 14, 255), 2.0f);
            }
        }
        dl->PopClipRect();
    }
    ImGui::PopFont();
    ImGui::Dummy(ImVec2(0, height));
}

// The rest of the line over the queue: how to use it, the cancel button while it runs, or how the last order ended.
void OrderStatus(int queued) {
    int item = -1, variant = 0;
    const char* reason = nullptr;
    const int state = ai_cooking_order_status(&item, &variant, &reason);
    if (state == AI_COOK_ORDER_NONE) {
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGoldDim), "요리를 누르면 차례로 조리합니다");
        return;
    }
    if (state == AI_COOK_ORDER_RUNNING) {
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "%s",
                           queued < AI_COOK_ORDER_MAX ? "더 넣을 수 있습니다" : "칸이 찼습니다");
        ImGui::SameLine(ImGui::GetContentRegionMax().x - 190);
        if (GameButton("전체 취소", ImVec2(190, ImGui::GetFrameHeight()))) ai_cooking_order(-1, 0);
        return;
    }
    const std::string dish = Name(item + (variant ? kPotDishOffset : kPanDishOffset));
    const char* why = "";
    if (reason) {
        static const char* const kReasons[][2] = {
            {"delivery unconfirmed", "1P 접시에 놓였는지 확인하지 못했습니다"},
            {"served", "1P 접시에 놓았습니다"},        {"cancelled", "취소했습니다"},
            {"replaced", "다른 요리로 바꿨습니다"}, {"no player cursor", "1P 커서가 없습니다"},
            {"not cooking now", "지금은 요리 시간이 아닙니다"}, {"online camp", "온라인 캠프에서는 쓸 수 없습니다"},
            {"camp ended", "캠프가 끝났습니다"},     {"no ingredient or cookware", "재료나 조리기구가 비지 않았습니다"},
            {"not enough time", "남은 시간이 부족합니다"},
            {"stuck", "진행이 막혀 멈췄습니다"},     {"timeout", "시간이 너무 걸려 멈췄습니다"}};
        why = reason;
        for (const auto& r : kReasons) {
            if (!std::strcmp(r[0], reason)) why = r[1];
        }
    }
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(state == AI_COOK_ORDER_DONE ? kGold : kGoldDim), "%s: %s",
                       dish.c_str(), why);
}

// The test capture toggle: a small button at the end of the current line, so the recipe list keeps the screen.
void RecordingToggle() {
    const bool recording = ai_cooking_recording() != 0;
    const char* label = recording ? "기록 중 (끄기)" : "기록";
    ImGui::SameLine(0, 24);
    ImGui::PushFont(nullptr, 24);
    if (GameButton(label, ImVec2(0, ImGui::GetTextLineHeight() + 6))) ai_cooking_set_recording(!recording);
    ImGui::PopFont();
}

void CookingTab() {
    const bool live = have_world && !stale_world;
    int items[64]; // AI_COOK_MAX_OBJECTS (64) >= AI_COOK_INGREDIENT_COUNT (35)
    static_assert(int(AI_COOK_MAX_OBJECTS) <= 64 && int(AI_COOK_INGREDIENT_COUNT) <= 64, "items");
    unsigned char returning[64] = {};
    int count = 0;
    AiCookOrderEntry queue[AI_COOK_ORDER_MAX];
    const int queued = ai_cooking_order_queue(queue);
    if (!live) {
        SectionTitle("야영 요리", "요리를 고르면 조리한 뒤 1P 접시에 담습니다");
        ImGui::TextWrapped("캠프 요리 시간을 기다리는 중입니다. 현재 재료를 확인하면 만들 수 있는 요리만 표시합니다.");
        ImGui::Dummy(ImVec2(0, 0)); // the toggle goes on its own line, not past the wrapped text
        RecordingToggle();
        return;
    } else {
    // One line and the queue stay; everything below belongs to the recipe list, which is what gets dragged.
    ImGui::AlignTextToFramePadding();
    ImGui::Text("남은 시간 %d초", world.frames_left / 60);
    RecordingToggle();
    ImGui::SameLine(0, 24);
    OrderStatus(queued);
    OrderQueue(queue, queued);
    ImGui::Separator();

    count = ai_cooking_table_ingredients(&world, items, returning, 64);
    if (count == 0) {
        ImGui::TextWrapped("지금 캠프에 놓인 재료가 없습니다.");
        return;
    }
    }
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(12, 4));
    ImGui::BeginChild("recipes");
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) &&
        ImGui::IsMouseDragging(0, 4)) {
        ImGui::SetScrollY(ImGui::GetScrollY() - ImGui::GetIO().MouseDelta.y);
    }
    ImGui::PushFont(nullptr, 24);
    ImGui::TextDisabled("요리 효과: 체력 / 공격 / 방어 / 점수");
    if (world.eaten_known) {
        int eaten = 0;
        for (int k = 0; k < AI_COOK_INGREDIENT_COUNT * 2; ++k) eaten += DishEaten(AI_COOK_FIRST_INGREDIENT + k / 2, k % 2);
        ImGui::SameLine(0, 40);
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "먹어 본 요리 %d / %d", eaten, AI_COOK_INGREDIENT_COUNT * 2);
    }
    ImGui::PopFont();
    if (ImGui::BeginTable("recipe_book", 2)) {
        for (int k = 0; k < count; ++k) {
            ImGui::TableNextColumn();
            const int item = items[k];
            const AiCookFood* food = ai_cooking_food(item);
            ImGui::PushID(item);
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "%s", Name(item));
            if (food) {
                ImGui::SameLine(0, 20);
                ImGui::PushFont(nullptr, 24);
                ImGui::TextDisabled(returning[k] ? "%d초 · 다시 나오는 중" : "%d초", food->total_frames / 60);
                ImGui::PopFont();
            }
            ImGui::Separator();
            if (ImGui::BeginTable("preparations", 2)) {
                for (int variant = 0; variant < 2; ++variant) {
                    ImGui::TableNextColumn();
                    ImGui::PushFont(nullptr, 24);
                    ImGui::TextDisabled("%s", variant ? "냄비" : "프라이팬");
                    ImGui::PopFont();
                    bool ordered = false;
                    for (int q = 0; q < queued; ++q) ordered |= queue[q].item == item && queue[q].variant == variant;
                    if (DishPicture(item, variant, ordered, returning[k] != 0) && live && queued < AI_COOK_ORDER_MAX) {
                        ai_cooking_order(item, variant);
                    }
                    ImGui::PushFont(nullptr, 24);
                    ImGui::TextWrapped("%s", Name(item + (variant ? kPotDishOffset : kPanDishOffset)));
                    if (food) {
                        int bonuses[AI_COOK_BONUS_KINDS];
                        ai_cook_dish_bonuses(food, variant, ai_cook_quality(food, AI_COOK_BEST_LEVEL, 0), bonuses);
                        ImGui::TextDisabled("%d%% / %d%% / %d%% / %d%%", bonuses[0], bonuses[1], bonuses[2], bonuses[3]);
                    }
                    ImGui::PopFont();
                }
                ImGui::EndTable();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
}

// Original rune glyphs (Interface/RUNE_ALPHABET), plus names/effects from the town research record.
std::string RuneLetters(const int* runes, int count) {
    std::string text;
    for (int k = 0; k < count; ++k) {
        if (k) text += " · ";
        text += runes[k] >= 0 && runes[k] < RUNE_COUNT ? static_cast<char>('A' + runes[k]) : '?';
    }
    return text;
}

void RuneGlyph(ImDrawList* dl, ImVec2 pos, float size, int rune, bool stone = false) {
    if (rune < 0 || rune >= RUNE_COUNT) return;
    constexpr ImU32 tint = IM_COL32_WHITE;
    constexpr const char* stones = "DESTRM";
    const char* gem = stone ? std::strchr(stones, 'A' + rune) : nullptr;
    const int cell = gem ? 26 + int(gem - stones) : rune;
    int width = 0, height = 0;
    const unsigned texture = dcp_dash_texture(kRunes, &width, &height);
    if (texture && width == 1024 && height == 512) {
        const float x = (cell % 8) * 128.0f, y = (cell / 8) * 128.0f;
        dl->AddImage(static_cast<ImTextureID>(texture), pos, ImVec2(pos.x + size, pos.y + size),
                     ImVec2(x / width, y / height), ImVec2((x + 128) / width, (y + 128) / height), tint);
    } else {
        const char letter[] = {static_cast<char>('A' + rune), 0};
        dl->AddText(ImGui::GetFont(), size * 0.7f, ImVec2(pos.x + size * 0.22f, pos.y), tint, letter);
    }
}

bool RuneCard(int word, const RuneSnapshot& snapshot, float width) {
    const int* runes = snapshot.words[word];
    const bool record = word < static_cast<int>(rune_records.size());
    const std::string label = record ? rune_records[word].effect : RuneLetters(runes, 3);
    const float glyph = std::fmin(96.0f, (width - 28) / 3.0f);
    const float h = glyph + 18;
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const ImVec2 size(width, h);
    ImGui::PushFont(nullptr, 22);
    const float caption = ImGui::CalcTextSize(label.c_str(), nullptr, false, width - 12).y;
    const bool pressed = ImGui::InvisibleButton("rune_word", ImVec2(width, h + caption + 8));
    const bool held = ImGui::IsItemActive();
    auto* dl = ImGui::GetWindowDrawList();
    const ImVec2 end(pos.x + width, pos.y + h);
    dl->AddRectFilled(ImVec2(pos.x + 5, pos.y + 5), ImVec2(end.x - 5, end.y - 5), IM_COL32(0, 0, 0, 225), 6);
    int tw = 0, th = 0;
    const ImU32 border = held ? kGold : IM_COL32(249, 244, 222, 255);
    if (dcp_dash_texture(kMenuSkin, &tw, &th)) MenuPanel(dl, pos, size, 50, border);
    else dl->AddRect(pos, end, border, 6.0f, 2.0f);
    const float start = pos.x + (width - glyph * 3) / 2;
    for (int i = 0; i < 3; ++i)
        RuneGlyph(dl, ImVec2(start + i * glyph, pos.y + 9), glyph, runes[i], snapshot.stone_mask[word] & (1 << i));
    const float label_x = std::fmax(6.0f, (width - ImGui::CalcTextSize(label.c_str()).x) / 2);
    dl->AddText(ImGui::GetFont(), 22, ImVec2(pos.x + label_x, end.y + 5), held ? kGold : kParchment,
                label.c_str(), nullptr, width - 12);
    ImGui::PopFont();
    const ImVec2 drag = ImGui::GetMouseDragDelta(0, 0);
    return pressed && std::fabs(drag.x) + std::fabs(drag.y) < 12;
}

void RuneSection() {
    RuneSnapshot r;
    const bool have = dungeon_assist_rune_snapshot(&r) != 0;
    SectionTitle("룬 마법", "원하는 효과를 터치하면 룬 3개를 자동 입력합니다");
    if (!have || !r.open) {
        ImGui::TextWrapped("던전에서 비석과 소지 룬으로 쓸 수 있는 마법을 표시합니다.");
        return;
    }
    if (r.state != 0 && r.state != 2) {
        ImGui::TextWrapped(r.state == 3 ? "룬 마법 발동 중..." : "룬 창을 여는 중...");
        return;
    }

    if (r.count) {
        ImGui::TextDisabled("고른 룬");
        ImGui::SameLine();
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        for (int i = 0; i < r.count && i < 3; ++i)
            RuneGlyph(ImGui::GetWindowDrawList(), ImVec2(pos.x + i * 44, pos.y), 40, r.selected[i]);
        ImGui::Dummy(ImVec2(132, 40));
    }
    ImGui::Dummy(ImVec2(0, 12));
    int shown = 0;
    const float available = ImGui::GetContentRegionAvail().x;
    const int columns = available >= 570 ? 3 : available >= 380 ? 2 : 1;
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(6, 5));
    if (ImGui::BeginTable("rune_research", columns, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_PadOuterX)) {
        for (int w = 0; w < RUNE_WORD_COUNT; ++w) {
            if (!r.castable[w]) continue;
            ImGui::TableNextColumn();
            ImGui::PushID(w);
            if (RuneCard(w, r, ImGui::GetContentRegionAvail().x)) dungeon_assist_cast(w);
            ImGui::Dummy(ImVec2(0, 8));
            ImGui::PopID();
            ++shown;
        }
        ImGui::EndTable();
    }
    ImGui::PopStyleVar();
    if (!shown) ImGui::TextWrapped("현재 룬으로 완성할 수 있는 룬 마법이 없습니다.");
}

// Where the touchpad panel is on the bottom screen; not shown on the other tabs.
struct PadPanel {
    bool shown = false;
    float x = 0, y = 0, w = 1, h = 1;
};
std::mutex pad_mutex;
PadPanel pad_panel;                // guarded by pad_mutex
int pad_finger = -1;               // the finger that owns the pointer, guarded by pad_mutex

// The bottom screen as the top picture, PS Vita style: the same touch path as touching the game itself, so the hand
// cursor lands where the finger is on this 16:9 panel and a quick tap clicks.
void TouchpadTab() {
    SectionTitle("터치패드", "위 화면과 같은 자리를 누르는 것처럼 씁니다. 톡 치면 클릭합니다.");
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    float w = avail.x, h = w * 9.0f / 16.0f;
    if (h > avail.y - 8) { h = avail.y - 8; w = h * 16.0f / 9.0f; }
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail.x - w) / 2);
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("touchpad", ImVec2(w, h));
    const bool active = ImGui::IsItemActive();
    const ImVec2 m = ImGui::GetIO().MousePos;
    {
        // The fingers go to the game straight from the window's touch events (dcp_dash_pad_touch).
        std::scoped_lock lock{pad_mutex};
        pad_panel = {true, pos.x, pos.y, w, h};
    }
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 end(pos.x + w, pos.y + h);
    dl->AddRectFilled(pos, end, IM_COL32(18, 12, 8, active ? 235 : 200), 24.0f);
    dl->AddRect(pos, end, kGold, 24.0f, ImDrawFlags_None, 3.0f);
    if (active) {
        dl->AddCircleFilled(m, 30, IM_COL32(224, 186, 112, 110));
    } else {
        const char* hint = "위 화면의 같은 자리를 누르는 것처럼";
        const ImVec2 t = ImGui::CalcTextSize(hint);
        dl->AddText(ImVec2(pos.x + (w - t.x) / 2, pos.y + (h - t.y) / 2), IM_COL32(176, 160, 133, 200), hint);
    }
}

void MenuTab() {
    using DcpOverlay::DashMenu;
    const auto current = DcpOverlay::CurrentDashMenu();
    const bool options = current == DashMenu::Options;
    SectionTitle("게임 메뉴", "위 화면의 메뉴를 여기서 조작할 수 있습니다.");
    const float w = std::fmin(340.0f, (ImGui::GetContentRegionAvail().x - 36) / 3);
    const auto key = [w](const char* label, DashMenu action) {
        if (GameButton(label, ImVec2(w, 76))) DcpOverlay::RequestDashMenu(action);
    };
    if (current == DashMenu::None) {
        key("환경 설정", DashMenu::Options);
        ImGui::SameLine();
        const bool locked = runtime_cheats_online_locked() != 0;
        ImGui::BeginDisabled(locked);
        key(locked ? "치트 잠김" : "치트 메뉴", DashMenu::Cheats);
        ImGui::EndDisabled();
        ImGui::TextDisabled("온라인 방에서는 치트를 사용할 수 없습니다.");
        ImGui::Spacing();
#ifdef DCP_DUO
        auto& graphics = DcpSettings::Get();
        const bool adaptive = graphics.adaptive_smaa.load();
        if (GameButton(adaptive ? "SMAA 자동 조절 켜짐" : "SMAA 자동 조절 꺼짐", ImVec2(410, 68)))
            graphics.adaptive_smaa = !adaptive;
        ImGui::PushFont(nullptr, 24);
        ImGui::TextWrapped("%s", !graphics.smaa ? "환경 설정에서 SMAA가 꺼져 있습니다." :
            graphics.frame_rate != 60 ? "60 FPS 설정에서만 작동합니다." :
            graphics.smaa_suspended ? "프레임 저하로 윤곽선 보정을 잠시 쉬고 있습니다." :
            "자동 조절을 켜면 프레임이 떨어질 때만 윤곽선 보정을 잠시 끕니다.");
        ImGui::PopFont();
#endif
        return;
    }
    if (options) {
        key("이전 탭", DashMenu::Previous);
        ImGui::SameLine();
        key("다음 탭", DashMenu::Next);
        ImGui::SameLine();
    }
    key("닫기", DashMenu::Close);
    key("위로", DashMenu::Up);
    ImGui::SameLine();
    key("아래로", DashMenu::Down);
    ImGui::SameLine();
    key("결정", DashMenu::Confirm);
    if (options) {
        key("값 감소", DashMenu::Left);
        ImGui::SameLine();
        key("값 증가", DashMenu::Right);
    }
}

void DungeonTab() {
    static const char* kNames[DUNGEON_KIND_COUNT] = {"보물상자", "철문", "가고일 문", "열쇠구멍", "관", "플라스크", "나무상자", "철문 손잡이", "도둑 작업 대상"};
    const float height = ImGui::GetContentRegionAvail().y;
    if (!ImGui::BeginTable("dungeon_layout", 2, ImGuiTableFlags_SizingStretchProp)) return;
    ImGui::TableSetupColumn("runes", ImGuiTableColumnFlags_WidthStretch, 2.25f);
    ImGui::TableSetupColumn("nearby", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    ImGui::BeginChild("rune_choices", ImVec2(0, height - 32), false,
                      ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    RuneSection();
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) && ImGui::IsMouseDragging(0, 4)) {
        ImGui::SetScrollY(ImGui::GetScrollY() - ImGui::GetIO().MouseDelta.y);
    }
    ImGui::EndChild();
    ImGui::TableNextColumn();
    SectionTitle("도둑 오토", "상자·문을 자동 터치해 도둑에게 맡깁니다");
    bool on = dungeon_assist_auto_open() != 0;
    if (GameButton(on ? "도둑 오토: 켜짐" : "도둑 오토: 꺼짐", ImVec2(300, 64))) dungeon_assist_set_auto_open(!on);
    char status[160];
    dungeon_assist_status(status, sizeof(status));
    ImGui::PushFont(nullptr, 24);
    ImGui::TextWrapped("%s", status);
    ImGui::PopFont();
    ImGui::Dummy(ImVec2(0, 12));
    DungeonWorld w;
    const unsigned seq = dungeon_objects_snapshot(&w);
    if (!seq || !w.count) {
        ImGui::TextWrapped(!seq ? "던전에 들어가면 주변 문과 상자가 표시됩니다." : "주변에 문이나 상자가 없습니다.");
    } else {
        ImGui::BeginChild("nearby_objects", ImVec2(0, 0), false,
                          ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        if (ImGui::IsWindowHovered() && ImGui::IsMouseDragging(0, 4)) {
            ImGui::SetScrollY(ImGui::GetScrollY() - ImGui::GetIO().MouseDelta.y);
        }
        for (int i = 0; i < w.count; ++i) {
            const DungeonObject& o = w.objects[i];
            ImGui::TextUnformatted(kNames[o.kind]);
            ImGui::PushFont(nullptr, 24);
            const float dx = o.x - w.player_x;
            if (std::fabs(dx) < 60) ImGui::TextDisabled("바로 앞");
            else ImGui::TextDisabled("%s %.0f", dx > 0 ? "오른쪽 →" : "← 왼쪽", std::fabs(dx) / 10);
            ImGui::SameLine(0, 24);
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(o.opened == 0 ? kGold : kGoldDim), "%s",
                               o.opened == 0 ? "닫힘" : o.opened == 1 ? "열림" : "상태 확인 중");
            ImGui::PopFont();
            ImGui::Dummy(ImVec2(0, 8));
            ImGui::Separator();
            ImGui::Dummy(ImVec2(0, 8));
        }
        ImGui::EndChild();
    }
    ImGui::EndTable();
}

// ---- Online tab: what the launcher's Online page does on a PC (friend requests, room codes) ----
constexpr const char kCodeLetters[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"; // the lobby's code alphabet
RuntimeOnlineDash online_dash;
int online_input = 0; // 0 none, 1 a friend code (8), 2 a room code (6)
std::string online_typed;
std::string online_hint;
double online_refresh_at = 0;

const char* LinkText(int link) {
    switch (link) {
    case RUNTIME_ONLINE_LINK_UP: return "접속됨";
    case RUNTIME_ONLINE_LINK_CONNECTING: return "접속 중";
    case RUNTIME_ONLINE_LINK_UNREACHABLE: return "서버에 닿지 않음";
    default: return "대기 (게임이 아직 접속하지 않음)";
    }
}

std::string NoticeText(const RuntimeOnlineDash& d) {
    const std::string name = d.notice_name;
    const std::string code = d.notice_code;
    switch (d.notice) {
    case 1: return name + "님에게 친구 요청을 보냈습니다.";
    case 2: return name + "님과 친구가 되었습니다.";
    case 3: return "친구 요청에 답했습니다.";
    case 4:
        if (code == "not_found") return "그 코드를 가진 플레이어나 요청이 없습니다.";
        if (code == "bad_request") return "코드가 올바르지 않습니다. 내 코드는 넣을 수 없습니다.";
        if (code == "limit") return "친구나 대기 중인 요청이 너무 많거나, 너무 자주 보냈습니다.";
        if (code == "not_signed_in") return "아직 온라인 서버에 접속하지 않았습니다. 잠시 뒤 다시 해 주세요.";
        return "서버가 요청을 거절했습니다 (" + code + ").";
    default: return std::string();
    }
}

void SmallText(const char* text, bool dim = true) {
    ImGui::PushFont(nullptr, 24);
    if (dim) ImGui::TextDisabled("%s", text);
    else ImGui::TextWrapped("%s", text);
    ImGui::PopFont();
}

void BigCode(const char* code) {
    ImGui::PushFont(nullptr, 52);
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "%s", code);
    ImGui::PopFont();
}

void OnlineKeypad() {
    const bool friend_code = online_input == 1;
    const size_t want = friend_code ? 8 : 6;
    SectionTitle(friend_code ? "친구 코드 입력" : "방 코드 입력",
                 friend_code ? "친구의 코드 8자 (예: ABCD-EFGH)" : "친구가 알려 준 방 코드 6자");
    std::string shown;
    for (size_t i = 0; i < want; ++i) {
        if (friend_code && i == 4) shown += '-';
        shown += i < online_typed.size() ? online_typed[i] : '_';
        shown += ' ';
    }
    BigCode(shown.c_str());
    ImGui::Dummy(ImVec2(0, 8));
    const float gap = 10;
    const float key_w = (ImGui::GetContentRegionAvail().x - 7 * gap) / 8;
    for (int k = 0; k < 32; ++k) {
        if (k % 8) ImGui::SameLine(0, gap);
        const char label[2] = {kCodeLetters[k], 0};
        if (GameButton(label, ImVec2(key_w, 72)) && online_typed.size() < want) online_typed += kCodeLetters[k];
    }
    ImGui::Dummy(ImVec2(0, 8));
    const float wide = (ImGui::GetContentRegionAvail().x - 2 * gap) / 3;
    if (GameButton("한 글자 지우기", ImVec2(wide, 76)) && !online_typed.empty()) online_typed.pop_back();
    ImGui::SameLine(0, gap);
    if (GameButton("취소", ImVec2(wide, 76))) online_input = 0;
    ImGui::SameLine(0, gap);
    if (GameButton("확인", ImVec2(wide, 76))) {
        if (online_typed.size() != want) {
            online_hint = std::string(friend_code ? "친구 코드는 " : "방 코드는 ") + (friend_code ? "8" : "6") + "자입니다.";
        } else if (friend_code) {
            runtime_online_dash_add_friend(online_typed.c_str());
            online_hint.clear();
            online_input = 0;
        } else {
            runtime_online_dash_set_join_code(online_typed.c_str());
            online_hint.clear();
            online_input = 0;
        }
    }
    if (!online_hint.empty()) SmallText(online_hint.c_str(), false);
}

void PlayerLine(const RuntimeOnlineDashPlayer& p) {
    ImGui::TextUnformatted(p.name[0] ? p.name : "(이름 없음)");
    ImGui::SameLine(0, 16);
    ImGui::PushFont(nullptr, 24);
    if (!p.online) ImGui::TextDisabled("오프라인");
    else if (p.incompatible) ImGui::TextDisabled("버전이 달라 같이 못 함");
    else ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "%s", p.in_room ? "접속 중 · 방에 있음" : "접속 중");
    ImGui::PopFont();
}

void OnlineTab() {
    const double now = ImGui::GetTime();
    static int frames = 0;
    if (frames++ % 10 == 0) runtime_online_dash_update(&online_dash);
    const RuntimeOnlineDash& d = online_dash;
    if (!d.active) {
        SectionTitle("온라인", "온라인 플레이가 꺼져 있습니다.");
        ImGui::TextUnformatted("켜는 곳: 런처 > 온라인 > 온라인 플레이");
        return;
    }
    if (now >= online_refresh_at) {
        runtime_online_dash_refresh();
        online_refresh_at = now + 30;
    }
    if (online_input) {
        OnlineKeypad();
        return;
    }
    const float height = ImGui::GetContentRegionAvail().y;
    if (!ImGui::BeginTable("online_layout", 2, ImGuiTableFlags_SizingStretchProp)) return;
    ImGui::TableSetupColumn("me", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableSetupColumn("friends", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableNextRow();
    ImGui::TableNextColumn();
    SectionTitle("온라인", "친구 추가와 방 코드 참가를 여기서 합니다");
    ImGui::Text("%s · %s", d.name, LinkText(d.link));
    ImGui::Dummy(ImVec2(0, 8));
    SmallText("내 친구 코드");
    BigCode(d.friend_code[0] ? d.friend_code : "----");
    ImGui::Dummy(ImVec2(0, 8));
    SmallText("내 방 코드");
    if (d.room_code[0]) {
        BigCode(d.room_code);
        SmallText("친구가 이 코드로 바로 들어올 수 있습니다.");
    } else {
        SmallText("게임에서 방을 만들거나 들어가면 생깁니다.", false);
    }
    ImGui::Dummy(ImVec2(0, 12));
    const float w = (ImGui::GetContentRegionAvail().x - 12) / 2;
    if (GameButton("친구 추가", ImVec2(w, 76))) {
        online_input = 1;
        online_typed.clear();
        online_hint.clear();
    }
    ImGui::SameLine(0, 12);
    if (GameButton("방 코드로 참가", ImVec2(w, 76))) {
        online_input = 2;
        online_typed.clear();
        online_hint.clear();
    }
    if (d.join_code[0]) {
        ImGui::Dummy(ImVec2(0, 8));
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "찾을 방 코드: %s", d.join_code);
        SmallText("게임 네트워크 메뉴에서 무작위 방 참가를 고르면 이 방으로 들어갑니다.", false);
        if (GameButton("코드 지우기", ImVec2(0, 64))) runtime_online_dash_set_join_code("");
    }
    const std::string notice = NoticeText(d);
    if (!notice.empty()) {
        ImGui::Dummy(ImVec2(0, 8));
        SmallText(notice.c_str(), false);
    }

    ImGui::TableNextColumn();
    ImGui::BeginChild("online_lists", ImVec2(0, height - 32), false,
                      ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    if (d.incoming_count) {
        ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "받은 친구 요청 %d", d.incoming_count);
        for (int i = 0; i < d.incoming_count; ++i) {
            const RuntimeOnlineDashPlayer& p = d.incoming[i];
            ImGui::PushID(i);
            ImGui::TextUnformatted(p.name);
            if (GameButton("수락", ImVec2(150, 64))) runtime_online_dash_answer(p.account, 1);
            ImGui::SameLine(0, 12);
            if (GameButton("거절", ImVec2(150, 64))) runtime_online_dash_answer(p.account, 0);
            ImGui::PopID();
            ImGui::Dummy(ImVec2(0, 6));
        }
        Divider();
    }
    ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(kGold), "친구 %d", d.friend_count);
    if (!d.friends_known) SmallText("친구 목록을 받는 중입니다.", false);
    else if (!d.friend_count) SmallText("아직 친구가 없습니다. 친구 코드를 서로 알려 주세요.", false);
    for (int i = 0; i < d.friend_count; ++i) {
        PlayerLine(d.friends[i]);
        ImGui::Dummy(ImVec2(0, 4));
    }
    if (d.outgoing_count) {
        Divider();
        SmallText("보낸 요청 (상대가 수락하면 친구가 됩니다)");
        for (int i = 0; i < d.outgoing_count; ++i) {
            ImGui::PushID(100 + i);
            ImGui::TextUnformatted(d.outgoing[i].name);
            ImGui::SameLine(0, 16);
            if (GameButton("취소", ImVec2(110, 52))) runtime_online_dash_answer(d.outgoing[i].account, 0);
            ImGui::PopID();
        }
    }
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) && ImGui::IsMouseDragging(0, 4)) {
        ImGui::SetScrollY(ImGui::GetScrollY() - ImGui::GetIO().MouseDelta.y);
    }
    ImGui::EndChild();
    ImGui::EndTable();
}

} // namespace

extern "C" int dcp_dash_init() {
    std::scoped_lock lock{DcpOverlay::ImGuiMutex()};
    ImGuiContext* previous = ImGui::GetCurrentContext();
    context = ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.Fonts->SetFontLoader(ImGuiFreeType::GetFontLoader());
    // The game's own Korean face first, Noto Sans CJK KR behind it for the glyphs it lacks.
    const std::string game_font = kDashDir + "fonts/game_kr.otf";
    ImFontConfig config;
    bool font = io.Fonts->AddFontFromFileTTF(game_font.c_str(), 32.0f, &config) != nullptr;
    ImFontConfig fallback;
    fallback.FontNo = 1; // Noto Sans CJK KR
    fallback.MergeMode = font;
    font |= io.Fonts->AddFontFromFileTTF("/system/fonts/NotoSansCJK-Regular.ttc", 32.0f, &fallback) != nullptr;
    std::printf("Dash: Korean font %s (game face %s)\n", font ? "ok" : "missing", std::fopen(game_font.c_str(), "rb") ? "found" : "missing");
    ImGui::StyleColorsDark();
    ImVec4* colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_Text] = ImGui::ColorConvertU32ToFloat4(kParchment);
    colors[ImGuiCol_TextDisabled] = ImGui::ColorConvertU32ToFloat4(IM_COL32(176, 156, 112, 255));
    colors[ImGuiCol_WindowBg] = ImVec4(0, 0, 0, 0);
    colors[ImGuiCol_TableHeaderBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(70, 52, 30, 255));
    colors[ImGuiCol_TableRowBg] = ImVec4(0, 0, 0, 0);
    colors[ImGuiCol_TableRowBgAlt] = ImGui::ColorConvertU32ToFloat4(IM_COL32(255, 235, 190, 14));
    colors[ImGuiCol_TableBorderLight] = ImGui::ColorConvertU32ToFloat4(kGoldDim);
    colors[ImGuiCol_TableBorderStrong] = ImGui::ColorConvertU32ToFloat4(kGold);
    colors[ImGuiCol_Separator] = ImGui::ColorConvertU32ToFloat4(kGoldDim);
    ImGui::GetStyle().ItemSpacing = ImVec2(12, 10);
    ImGui::GetStyle().FramePadding = ImVec2(14, 10);
    ImGui::GetStyle().CellPadding = ImVec2(12, 16);
    ImGui::GetStyle().ScrollbarSize = 8;
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0.12f);
    colors[ImGuiCol_ScrollbarGrab] = ImGui::ColorConvertU32ToFloat4(kGoldDim);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImGui::ColorConvertU32ToFloat4(kGold);
    colors[ImGuiCol_ScrollbarGrabActive] = ImGui::ColorConvertU32ToFloat4(kGold);
    const bool ok = DcpDashGlInit();
    ImGui::SetCurrentContext(previous);
    LoadItemNames();
    LoadRuneRecords();
    std::printf("Dash: ImGui GLES %s, %zu item names\n", ok ? "ok" : "FAILED", item_names.size());
    return ok ? 1 : 0;
}

/// Every finger of the bottom screen as Android reports it (0 down, 1 up, 2 move, 3 cancel all), before the pinch filter
/// and the 30 Hz redraw. The newest finger on the panel owns the pointer, so a resting palm does not block it, and a
/// finger that went down on the panel is always released, whatever tab is shown by then.
extern "C" void dcp_dash_pad_touch(int action, int finger, float x, float y, uint64_t time_ns) {
    constexpr uint64_t kFinger = 0xD0A500;
    const DcpTouchArea area{0, 0, 1, 1};
    DcpTouchscreen* screen = dcp_touchscreen_global();
    std::scoped_lock lock{pad_mutex};
    const PadPanel& p = pad_panel;
    const float fx = (x - p.x) / p.w, fy = (y - p.y) / p.h;
    const float cx = std::fmin(1.0f, std::fmax(0.0f, fx)), cy = std::fmin(1.0f, std::fmax(0.0f, fy));
    if (action == 0) {
        if (!p.shown || fx < 0 || fx > 1 || fy < 0 || fy > 1) return;
        if (pad_finger >= 0) dcp_touchscreen_cancel(screen, kFinger + pad_finger);
        pad_finger = finger;
        dcp_touchscreen_down(screen, kFinger + finger, area, cx, cy, time_ns);
    } else if (action == 3) {
        if (pad_finger >= 0) dcp_touchscreen_cancel(screen, kFinger + pad_finger);
        pad_finger = -1;
    } else if (finger == pad_finger) {
        if (action == 2) {
            dcp_touchscreen_motion(screen, kFinger + finger, area, cx, cy);
        } else {
            dcp_touchscreen_up(screen, kFinger + finger, area, cx, cy, time_ns);
            pad_finger = -1;
        }
    }
}

/// One frame: size of the surface, the primary pointer, and the Java-loaded picture (GL texture, size; 0 when none).
extern "C" void dcp_dash_frame(int width, int height, int down, float x, float y,
                               int pinching, float scale, float focus_x, float focus_y, float pan_x, float pan_y) {
    if (!context) {
        return;
    }
    const unsigned seq = ai_cooking_snapshot(&world);
    have_world = seq != 0;
    using Clock = std::chrono::steady_clock;
    const auto now = Clock::now();
    static auto last_update = now, previous_draw = now;
    if (seq != last_seq) last_update = now;
    stale_world = now - last_update >= std::chrono::seconds(2);
    last_seq = seq;

    std::scoped_lock lock{DcpOverlay::ImGuiMutex()};
    ImGuiContext* previous = ImGui::GetCurrentContext();
    ImGui::SetCurrentContext(context);
    ImGuiIO& io = ImGui::GetIO();
    pinch = {pinching != 0, scale, focus_x, focus_y, pan_x, pan_y};
    io.DisplaySize = ImVec2(static_cast<float>(width), static_cast<float>(height));
    io.DeltaTime = std::fmax(0.001f, std::fmin(0.25f, std::chrono::duration<float>(now - previous_draw).count()));
    previous_draw = now;
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, down != 0);
    DcpDashGlNewFrame();
    ImGui::NewFrame();

    {
        // The rune window wants an answer now: show the dungeon tab while it is open. Not over the touchpad: the player is
        // pointing with it (at the runes too), and the panel must not vanish under the finger.
        static bool was_open = false;
        RuneSnapshot r;
        const bool open = dungeon_assist_rune_snapshot(&r) != 0 && r.open;
        if (open && !was_open && tab != 5 && DcpOverlay::CurrentDashMenu() == DcpOverlay::DashMenu::None) tab = 0;
        was_open = open;
    }
    DrawBackdrop(io.DisplaySize);
    const DashLayout layout(io.DisplaySize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::SetNextWindowPos(layout.rail_pos);
    ImGui::SetNextWindowSize(layout.rail_size);
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoScrollWithMouse;
    ImGui::Begin("navigation", nullptr, flags);
    static const char* labels[] = {"던전", "요리", "온라인", "설명서", "터치패드"};
    static const int tabs[] = {0, 1, 4, 2, 5};
    constexpr int count = 5;
    const float item_gap = 12;
    const float item_width = (layout.rail_size.x - (count - 1) * item_gap) / count;
    for (int i = 0; i < count; ++i) {
        ImGui::SetCursorPos(ImVec2(i * (item_width + item_gap), 0));
        if (TabButton(labels[i], ImVec2(item_width, layout.rail_size.y), tabs[i] == tab)) {
            if (tabs[i] == 4 && tab != 4) online_refresh_at = 0;
            tab = tabs[i];
            if (tab == 2) pending_request = (3 << 8) | 128;
        }
    }
    ImGui::End();
    ImGui::SetNextWindowPos(ImVec2(24, 20));
    ImGui::SetNextWindowSize(ImVec2(368, 84));
    ImGui::Begin("menu_button", nullptr, flags);
    if (ImGui::InvisibleButton("open_menu", ImVec2(368, 84))) tab = 3;
    ImGui::End();
    ImGui::SetNextWindowPos(layout.content_pos);
    ImGui::SetNextWindowSize(layout.content_size);
    ImGui::Begin("dash", nullptr, flags);
    if (tab != 5) {
        std::scoped_lock pad_lock{pad_mutex};
        pad_panel.shown = false;
    }
    switch (tab) {
    case 0:
        DungeonTab();
        break;
    case 1:
        CookingTab();
        break;
    case 3:
        MenuTab();
        break;
    case 4:
        OnlineTab();
        break;
    case 5:
        TouchpadTab();
        break;
    default:
        ManualTab();
        break;
    }
    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::Render();
    DcpDashGlRender(ImGui::GetDrawData());
    ImGui::SetCurrentContext(previous);
}

extern "C" int dcp_dash_poll_request() {
    return pending_request.exchange(0);
}

#endif
