// fable_2 - ReXGlue Recompiled Project
//
// Fit the game to the window, part 2: the HUD on a wide window.
//
// The HUD, the title screen and the menus are Anark Gameface presentations
// (Art\GUI\Gameface\*.bgf, Lua in guiscripts.bnk). They are laid out on a
// 1280x720 canvas, and the GUI camera follows the same aspect as the 3D view,
// so on a window of aspect A the visible canvas runs from 640 - 360*A to
// 640 + 360*A. Nothing moves the HUD out of the centre 0..1280 part, so it
// sits in a 16:9 box in the middle of a wide window.
//
// The HUD already has a widescreen layout. Each edge element carries a
// WidescreenAdapter behaviour (Scripts\Gameface\HUD\WidescreenAdapter.lua):
// on the "setWidescreenMode" event it moves its parent from the 4:3 position
// to the authored 16:9 position in widescreenXPos/widescreenYPos (and sets
// scale.x from WidescreenXWidth). This pushes each of those elements a
// further dx = 360*A - 640 canvas units the same way, so the HUD sits at the
// real screen edges.
//
// How the Lua gets in: every presentation goes through
// ProcessAndProcessAndProcess21_823FE988 when it loads, which runs short Lua
// strings in it ("GUI:StoreScriptsDirectoryAndLoadAppropriateScripts()") with
// ConstructRefCounted_8222CF18 + ProcessAndVcallAndProcess16_823F8908. The
// hook below runs one more string the same way, after the game's own.
//
// Layout log (fit_window_ui_log = true): writes [ui-layout] lines to the main
// game log with each presentation's element tree (names, positions, scales)
// and every message Gameface reports (its Lua "output" function and its
// script errors). Gameface sends those to a callback pointer that the game
// leaves at NoOp_Stub_829CE870, so the stub is hooked and only messages from
// Gameface code (0x82BA0000-0x82BE0000) are kept.

#pragma once

#include "fable2_graphics_options.h"
#include "fable2_graphics_settings.h"
#include "fable2_ui_events.h"
#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/xmemory.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <charconv>
#include <string_view>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <mutex>
#include <string>
#include <vector>

REXCVAR_DEFINE_BOOL(fit_window_hud_to_edges, true, "Display",
                    "With fit_game_to_window: move the HUD's edge elements to "
                    "the edges of a wide window");
REXCVAR_DEFINE_BOOL(fit_window_native_16x9, true, "Display",
                    "With fit_game_to_window: keep the game's own 2D screens "
                    "(loading screens, the saving banner) at 16:9 in the "
                    "middle of the window. Keep the original book canvas on narrow displays");
REXCVAR_DEFINE_DOUBLE(fit_window_quad_power, 1.0, "Display",
                      "With fit_window_native_16x9: the game's own 2D quads are "
                      "squeezed by ((16/9)/aspect)^this (clip space)");
REXCVAR_DEFINE_DOUBLE(fit_window_text_power, 1.0, "Display",
                      "With fit_window_native_16x9: the game's own 2D text x "
                      "moves toward the centre by ((16/9)/aspect)^this");
REXCVAR_DEFINE_BOOL(fit_window_ui_log, true, "Display",
                    "Log [ui-layout] lines: the element tree of each menu "
                    "and HUD screen as it loads, plus Gameface script messages");
#ifdef FABLE2_RUST_HOST
REXCVAR_DEFINE_BOOL(rust_menu_navigation, true, "Input",
                    "Use native Rust timing and animation updates in expandable menus.");
REXCVAR_DEFINE_BOOL(menu_animations_per_frame, true, "Display",
                    "Sample menu list animations on every rendered frame.");
REXCVAR_DEFINE_BOOL(fast_menu_navigation, true, "Input",
                    "Start list motion on selection and shorten scroll and held-repeat timing.");
#endif

namespace fable2::fitwindow {
inline float CurrentAspect();
inline bool TrackBookPresentation();
inline void SetBookCanvas(bool active);
inline void SetVideoCanvas(bool active);
inline bool WriteGuestAspect(float aspect);
}

namespace fable2::fitwindow::ui {

namespace detail {

// Test builds log the layout whatever fit_window_ui_log says, because L's
// config file does not reach this cvar. Bump kBuild with each test zip.
inline constexpr bool kAlwaysLogLayout = true;
inline constexpr int kBuild = 57;
inline bool LogLayout() {
  return kAlwaysLogLayout || REXCVAR_GET(fit_window_ui_log);
}

inline std::atomic<rex::memory::Memory*> g_memory{nullptr};
inline uint32_t g_script_buffer = 0;  // guest address, kScriptBufferSize bytes
inline constexpr uint32_t kScriptBufferSize = 48 * 1024;
inline std::atomic<uint32_t> g_presentations{0};
inline std::atomic<bool> g_opening_title{true};

inline constexpr uint32_t kGamefaceCodeBegin = 0x82BA0000;
inline constexpr uint32_t kGamefaceCodeEnd = 0x82BE0000;
inline constexpr uint32_t kMaxLogLines = 50000;

// Layout lines go to the main game log with a [ui-layout] prefix.
inline void Log(const char* format, ...) {
  static std::atomic<uint32_t> lines{0};
  char buffer[1024];
  va_list args;
  va_start(args, format);
  std::vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);
  const uint32_t n = lines.fetch_add(1) + 1;
  if (n < kMaxLogLines) {
    REXSYS_INFO("[ui-layout] {}", buffer);
  } else if (n == kMaxLogLines) {
    REXSYS_INFO("[ui-layout] (line limit reached, no more layout lines)");
  }
}

// Copies a NUL-terminated guest string, or returns false if it is not in
// readable guest memory.
inline bool ReadGuestString(uint32_t address, std::string& out) {
  rex::memory::Memory* memory = g_memory.load();
  if (!memory || address < 0x10000) return false;
  auto* heap = memory->LookupHeap(address);
  if (!heap) return false;
  constexpr uint32_t kMax = 1000;
  // Stay inside the page the string starts on plus the next one.
  const uint32_t page = heap->page_size();
  const uint32_t limit = (address & ~(page - 1)) + 2 * page - address;
  const uint32_t length = std::min(kMax, limit);
  if (heap->QueryRangeAccess(address, address + length - 1) ==
      rex::memory::PageAccess::kNoAccess) {
    return false;
  }
  const char* text = memory->TranslateVirtual<const char*>(address);
  out.assign(text, strnlen(text, length));
  return true;
}

// The Lua run in each presentation, after a first line that sets A (window
// aspect), dx (extra canvas units per side), moveHud and logTree. Lua 5.1; every Gameface call is wrapped in pcall so a missing element or
// attribute cannot stop the rest of the presentation's scripts.
inline constexpr const char kScript[] = R"lua(
local function out(s) if logTree then pcall(output, "[fitwin] " .. s) end end
local ok, scene = pcall(getElement, "Scene")
if not ok or not scene then scene = SCENE end
if not scene then out("no Scene element") return end
local function attr(e, n)
  local okh, has = pcall(hasAttribute, e, n)
  if not okh or not has then return nil end
  local okg, v = pcall(getAttribute, e, n)
  if okg then return v end
  return nil
end
local shown = { "position.x", "position.y", "position.z", "scale.x",
  "scale.y", "pivot.x", "active", "opacity", "widescreenXPos",
  "widescreenYPos", "WidescreenXWidth", "fov", "aspect", "orthographic",
  "width", "height" }
-- Live aspect: the host sets __fitwin_A in every GUI state when the window
-- or `f2 ws` changes the aspect, and each per-frame update re-reads it, so
-- every offset below follows it without reloading the screen (16:9 gives
-- dx 0 and r 1: the authored layout). This screen's load value goes in
-- first so a state never keeps an older one.
rawset(_G, "__fitwin_A", A)
local r = 360 * A / 640
local function live()
  local g = rawget(_G, "__fitwin_A")
  if type(g) == "number" and g > 0 and g ~= A then
    A = g
    dx = 360 * A - 640
    r = 360 * A / 640
  end
end
-- Tuning factors, also read every frame, so `f2 gui __fitwin_tune.x = v`
-- can adjust them live. Each is a multiple of dx, so 16:9 stays authored.
local tune = rawget(_G, "__fitwin_tune")
if type(tune) ~= "table" then
  tune = {}
  rawset(_G, "__fitwin_tune", tune)
end
local function tk(name, default)
  local v = tune[name]
  if type(v) == "number" then return v end
  tune[name] = default
  return default
end
local moved, lines = 0, 0
-- HUD edge elements: recorded once, then re-applied with the current dx/r.
local hudItems = {}
local function applyHud(it)
  if it.side ~= 0 then
    local nx = it.wx + it.side * dx
    if it.nx ~= nx then
      pcall(setAttribute, it.b, "widescreenXPos", nx)
      if it.moveParent then pcall(setAttribute, it.p, "position.x", nx) end
      it.nx = nx
    end
  end
  if it.ww then
    local w = it.ww * r
    if it.w ~= w then
      pcall(setAttribute, it.b, "WidescreenXWidth", w)
      if it.scaleParent then pcall(setAttribute, it.p, "scale.x", w) end
      it.w = w
    end
  end
end
local function adapt(b, depth)
  local wx = attr(b, "widescreenXPos")
  if not wx then return end
  local okp, p = pcall(getElement, "parent", b)
  if not okp or not p then return end
  local pname = tostring(attr(p, "name"))
  local it = { b = b, p = p, wx = wx, side = 0 }
  if wx ~= 0 then
    local cx = attr(p, "position.x") or wx
    if math.abs(wx - cx) > 1 then
      if wx > cx then it.side = 1 else it.side = -1 end
    elseif wx < 440 then it.side = -1
    elseif wx > 840 then it.side = 1 end
    it.moveParent = math.abs(cx - wx) <= 1
    if it.side ~= 0 then
      moved = moved + 1
      out(string.format("move %s: x now %.1f, 16:9 %.1f -> %.1f",
        pname, cx, wx, wx + it.side * dx))
    else
      out(string.format("keep %s: 16:9 x %.1f is near the centre", pname, wx))
    end
  end
  local ww = attr(b, "WidescreenXWidth")
  if ww and ww ~= 0 then
    local cs = attr(p, "scale.x") or ww
    it.ww = ww
    it.scaleParent = math.abs(cs - ww) < 0.001
    out(string.format("widen %s: scale.x %.3f -> %.3f", pname, ww, ww * r))
  end
  hudItems[#hudItems + 1] = it
  applyHud(it)
end
local function walk(e, depth)
  local okc, kids = pcall(getChildren, e)
  if not okc or type(kids) ~= "table" then return end
  for i = 1, #kids do
    local c = kids[i]
    local okt, t = pcall(getElementType, c)
    t = okt and t or "?"
    if logTree and lines < 3000 then
      lines = lines + 1
      local line = string.rep("  ", depth) .. tostring(attr(c, "name")) .. " <" .. tostring(t) .. ">"
      for j = 1, #shown do
        local v = attr(c, shown[j])
        if v ~= nil then line = line .. " " .. shown[j] .. "=" .. tostring(v) end
      end
      out(line)
    end
    if t == "behavior" then
      if moveHud then adapt(c, depth) end
    elseif t ~= "material" and t ~= "texture" then
      walk(c, depth + 1)
    end
  end
end
if logTree then
  local oks, w, h, m = pcall(getScreenInfo)
  out("screen info " .. tostring(w) .. " " .. tostring(h) .. " " .. tostring(m))
  out(string.format("aspect %.4f, extra width per side %.1f", A, dx))
end
walk(scene, 0)
out("moved " .. moved .. " widescreen elements")

-- Menus. They have no widescreen layout, so each known screen gets its own
-- fix, found by element names from the layout log.
if not moveHud and not fitBook and not fastMenus and not rustMenus then return end
local function kids(e)
  local okc, k = pcall(getChildren, e)
  if okc and type(k) == "table" then return k end
  return {}
end
local function child(e, name)
  if not e then return nil end
  local k = kids(e)
  for i = 1, #k do
    if attr(k[i], "name") == name then return k[i] end
  end
  return nil
end
local function find(e, name, depth)
  if depth > 12 then return nil end
  local k = kids(e)
  for i = 1, #k do
    if attr(k[i], "name") == name then return k[i] end
  end
  for i = 1, #k do
    local okt, t = pcall(getElementType, k[i])
    if okt and t ~= "material" and t ~= "texture" and t ~= "behavior" then
      local f = find(k[i], name, depth + 1)
      if f then return f end
    end
  end
  return nil
end
-- Logs at most 40 lines from the per-frame re-apply, so a flapping value
-- cannot flood the log.
local fixLines = 0
local function fout(s)
  if fixLines < 40 then fixLines = fixLines + 1 out(s) end
end
-- Sets attribute `name` of an element to a value derived from its authored
-- one (the first value seen, at load): first + p (nudge) or first * p
-- (scaleBy). This runs every frame and only touches the value while it sits
-- at the authored one or at the last value set here, so a slide change gets
-- re-applied, a new aspect retargets it, and a running animation is left
-- alone. At 16:9 the target is the authored value.
local first, applied, last, settle, settleN, resent = {}, {}, {}, {}, {}, {}
local fixTick = 0  -- per-frame counter (the onUpdate hook below)
local function track(e, key, name, mul, p)
  if not e then return end
  local v = attr(e, name)
  if v == nil then return end
  local k = key .. "." .. name
  if first[k] == nil then first[k] = v applied[k] = 0 end
  -- A value the game puts back every frame (build 8: the Boy and Girl
  -- cards) is one it animates; fighting it only flickers, so give up.
  if applied[k] > 10 then return end
  local want = mul and first[k] * p or first[k] + p
  if math.abs(v - want) < 0.0005 or (math.abs(v - want) < 0.01 and not (last[k] and math.abs(want + 0.002 - v) < 0.0005)) then
    -- Already reads as wanted, but a value set while the element's own
    -- animation runs is overridden when it draws, and once that animation
    -- ends its last frame stays (console test: the main menu covers read
    -- -466 but drew at -236). Setting the same value again does nothing, and
    -- so does a hair off and back within one frame (build 31: the cards), so
    -- every 15 frames it goes a hair off on one frame and back on the next.
    -- Only for the first 6 re-sends (about 1.5 s) after the value was set,
    -- with a 0.002 offset: forever made menu text shake (build 50), and a
    -- 0.05 offset for 3 s still made it shake briefly (build 55).
    if want ~= first[k] and fixTick % 15 == 0 and (resent[k] or 0) < 6 then
      resent[k] = (resent[k] or 0) + 1
      pcall(setAttribute, e, name, want + 0.002)
      last[k] = want + 0.002
    end
    return
  elseif last[k] and math.abs(want + 0.002 - v) < 0.0005 then
    pcall(setAttribute, e, name, want)  -- the frame after the hair-off write
    last[k] = want
    return
  end
  local atFirst = math.abs(v - first[k]) < 0.01
  if not atFirst and not (last[k] and math.abs(v - last[k]) < 0.01) then
    -- Somewhere else: an animation is running, or the element has settled
    -- at its real place. The first value seen can be mid-animation (book
    -- screen Title: seen at 181 while sliding in, rests at -39, so first +
    -- delta landed on the rest spot and it never moved). A value that holds
    -- for 10 frames becomes the base.
    if settle[k] and math.abs(v - settle[k]) < 0.01 then
      settleN[k] = settleN[k] + 1
      if settleN[k] >= 10 then
        first[k], applied[k], settle[k] = v, 0, nil
        fout(string.format("%s %s settled at %.2f, now the base", key, name, v))
      end
    else
      settle[k], settleN[k] = v, 0
    end
    return
  end
  settle[k] = nil
  if atFirst then applied[k] = applied[k] + 1 end
  resent[k] = 0
  pcall(setAttribute, e, name, want)
  last[k] = want
  if applied[k] > 10 then
    out(key .. " " .. name .. " is driven by the game every frame, left alone")
  else
    fout(string.format("%s %s %.2f -> %.2f", key, name, v, want))
  end
end
local function nudge(e, key, name, delta) track(e, key, name, false, delta) end
local function scaleBy(e, key, name, f) track(e, key, name, true, f) end
-- A full-screen plane authored at 1280 wide: widen it to the window.
local function widen(layer, name)
  local e = child(layer, name)
  local k = name .. ".scale.x"
  local sx = first[k] or (e and attr(e, "scale.x"))
  if not sx or math.abs(sx - 12.8) > 0.01 then return false end
  scaleBy(e, name, "scale.x", r)
  return true
end
-- Book screens spread to the window: the left cover and the menu column
-- (everything in the ExpandableMenu component) move left by dx, the right
-- cover and the paper pages move right by dx. Every move is re-applied each
-- frame with the current dx. cover/page/card are dx times a tuning factor
-- (fixMenus sets them each frame; __fitwin_tune.cover/page/card).
local cover, page, card, bookCover, paper = 0, 0, 0, 0, 0
local menuDx, coverExtra = 0, 0
local staticParts = { Buttons = true, KeyLight = true, MenuHighlight = true,
  Money = true }
-- The covers and the character cards are keyframe-animated on their own
-- node, which the engine rewrites after the scripts run (build 12: the
-- cards were reset every frame, the right cover never moved). Their child
-- nodes are not animated, so the move goes on a child.
local function childMove(parent, key, wantName, delta, deeper)
  if not parent then return end
  local k = kids(parent)
  for i = 1, #k do
    local n = tostring(attr(k[i], "name"))
    if n:find(wantName) then
      local path = key .. "/" .. n
      nudge(k[i], path, "position.x", delta)
      if deeper and (applied[path .. ".position.x"] or 0) > 10 then
        childMove(k[i], path, ".", delta, false)
      end
    end
  end
end
-- The sides of the book are separate planes. Extend each toward the edge
-- of a wider window while keeping its inner edge against the page.
local function fitCover(parent, key, shift, side, overlap)
  if not parent then return end
  for _, e in ipairs(kids(parent)) do
    local name = tostring(attr(e, "name"))
    if name:find("^frame_new") then
      local path = key .. "/" .. name
      local sxKey = path .. ".scale.x"
      local sx = first[sxKey] or attr(e, "scale.x")
      local pivot = attr(e, "pivot.x") or 0
      local extra = (coverExtra + (overlap or 0)) / 100
      local inner = -side * 50
      nudge(e, path, "position.x", shift - (inner - pivot) * extra)
      if sx and sx > 0 then nudge(e, path, "scale.x", extra) end
    end
  end
end
local screen = "other"
local function spreadMenu(menu)
  if not menu then return end
  local k = kids(menu)
  for i = 1, #k do
    local okt, t = pcall(getElementType, k[i])
    -- Any drawn child: the book screens' Title (Weapons, Items, ...) is not
    -- a node or component and stayed put while the menu column moved.
    if okt and t ~= "behavior" and t ~= "material" and t ~= "texture" then
      local n = tostring(attr(k[i], "name"))
      if n == "LeftFrame" and screen == "mainmenu" then
        -- Build 20: on the main menu the frame pieces are animated and the
        -- moves on them never showed, so the frame node moves instead.
        nudge(k[i], "LeftFrame", "position.x", -cover)
        fitCover(k[i], "LeftFrame", 0, -1)
      elseif n == "LeftFrame" then
        local overlap = math.min(math.max(0, menuDx) * 0.07, 16)
        fitCover(k[i], "LeftFrame", -cover + overlap, -1, overlap)
      elseif n == "Title" and child(k[i], "Group") then
        childMove(k[i], "ExpandableMenu/Title", "^Group$", -menuDx)
      else
        -- Build 13 also shifted g_MenuPositionSlots, but those slots are
        -- relative to Buttons, so items moved twice and their labels slid
        -- under the cover.
        nudge(k[i], "ExpandableMenu/" .. n, "position.x", -menuDx)
      end
    end
  end
end
local dumped = false
local function dumpMenu(root, label)
  if dumped or not logTree or not root then return end
  dumped = true
  local count = 0
  local function walk2(e, depth)
    local k = kids(e)
    for i = 1, #k do
      local okt, t = pcall(getElementType, k[i])
      if okt and t ~= "material" and t ~= "texture" and count < 400 then
        count = count + 1
        local line = string.rep("  ", depth) .. tostring(attr(k[i], "name")) .. " <" .. tostring(t) .. ">"
        for _, a in ipairs({ "position.x", "position.y", "position.z", "scale.x",
          "opacity", "active", "textstring" }) do
          local v = attr(k[i], a)
          if v ~= nil then line = line .. " " .. a .. "=" .. tostring(v) end
        end
        out("dump " .. label .. ": " .. line)
        if depth < 5 then walk2(k[i], depth + 1) end
      end
    end
  end
  walk2(root, 0)
end
local layer = child(scene, "Layer")
if not layer then return end
screen = "other"
if child(layer, "PressStart") then screen = "title"
elseif child(layer, "choosecard") and child(layer, "Foreground") then screen = "mainmenu"
end
out("screen kind: " .. screen)
if logTree then
  local names = { "background", "backgroundcolor", "backgroundcolour",
    "backgroundcolor.r", "bgcolor", "left", "top", "right", "bottom",
    "width", "height", "leftunits", "topunits", "rightunits", "bottomunits",
    "widthunits", "heightunits", "horzfields", "vertfields",
    "horizontalfields", "verticalfields", "size", "layerwidth",
    "layerheight", "clearcolor", "color", "colour", "disabledepthtest",
    "progressiveaa", "multisampleaa", "aamode", "temporalaa",
    "fullscreen", "anchor", "scalemode", "stretch" }
  local found = ""
  for i = 1, #names do
    local v = attr(layer, names[i])
    if v ~= nil then found = found .. " " .. names[i] .. "=" .. tostring(v) end
  end
  out("layer attributes:" .. (found == "" and " none of the probed names" or found))
  local okc, cam = pcall(getElement, "Camera", layer)
  if okc and cam then
    local cn = { "aspect", "aspectratio", "scalemode", "scaleanchor", "clipnear", "clipfar", "fov", "orthographic", "width", "height" }
    found = ""
    for i = 1, #cn do
      local v = attr(cam, cn[i])
      if v ~= nil then found = found .. " " .. cn[i] .. "=" .. tostring(v) end
    end
    out("camera attributes:" .. found)
  end
end
-- Every book screen (main menu, pause, shop, ...) has a LeftFrame and a
-- RightFrame somewhere under Layer.
local leftFrame = find(layer, "LeftFrame", 0)
local rightFrame = find(layer, "RightFrame", 0)
local menu = find(layer, "ExpandableMenu", 0)
local highlight = menu and child(menu, "MenuHighlight")
local promptGroup = highlight and child(highlight, "Group")
local confirmPrompt = promptGroup and child(promptGroup, "green_top")
local translucentPrompt = promptGroup and child(promptGroup, "green_top_translucent")
local pages = find(layer, "Pages", 0)
local cards = child(layer, "choosecard")
local boy = cards and child(cards, "Boy")
local girl = cards and child(cards, "Girl")
if screen == "other" and (leftFrame or rightFrame) then screen = "book" end
out("screen kind now: " .. screen)
-- The game preloads presentations. Enter and exit events identify the
-- screen actually displayed, including when a cached parent reopens.
local authoredMenu = screen == "book" or screen == "mainmenu" or screen == "title"
local contract = child(scene, "UIContract")
local updateGraphicsOptions
if installGraphicsOptions and contract and
    child(child(child(child(pages, "Page1"), "Contents"), "Options"), "Subtitles_pickbox") then
  updateGraphicsOptions = installGraphicsOptions(contract, g_Menu, g_MenuFormatter)
end
local function alignConfirmPrompt()
  if confirmPrompt and translucentPrompt then
    -- Both versions of the A face share the same rim. Align their centers
    -- so changes in opacity do not move the face relative to that rim.
    local y = attr(confirmPrompt, "position.y")
    if y and attr(translucentPrompt, "position.y") ~= y then
      pcall(setAttribute, translucentPrompt, "position.y", y)
    end
  end
end
if (fastMenus or rustMenus) and contract and (screen == "book" or screen == "mainmenu")
    and type(g_Menu) == "table" and type(g_MenuFormatter) == "table" then
  installMenuNavigation(contract, fastMenus, rustMenus, frameMenus, alignConfirmPrompt)
end
if fitBook and contract then
  local enter = authoredMenu and ("[book-enter]" .. screenID) or "[overlay-enter]"
  pcall(registerForEvent, "OnEnter", contract, function() output(enter) end)
  if authoredMenu then
    pcall(registerForEvent, "OnExit", contract, function() output("[book-exit]" .. screenID) end)
  end
  if screen == "title" then output(enter) end
end
-- Message dialogs use a translucent plane behind the paper. Its authored
-- width leaves a hard vertical edge on super-ultrawide displays.
local dialogPaper = child(layer, "paper")
local dialogTint = dialogPaper and child(dialogPaper, "MessageBox") and child(layer, "Background")
local dialogWidth = dialogTint and attr(dialogTint, "scale.x")
if not moveHud and not dialogWidth then return end
local masks, reusableTokens = nil, nil
-- Pressing Start shows a 16:9 black box before the book: BackgroundTint
-- fading in from black. The game draws it at its animated scale while that
-- runs, so the camera zooms in by the window's extra width while the tint is
-- dark and goes back once it lights up. Logs the first frames to tune it.
local fadeCam, fadeZ, fadeLogs, fadeSet = nil, nil, 0, nil
local function pauseFade()
  local tint = child(layer, "BackgroundTint")
  if not tint then return end
  if not fadeCam then
    fadeCam = child(layer, "Camera")
    fadeZ = fadeCam and attr(fadeCam, "position.z")
    if not fadeZ or fadeZ >= 0 then fadeCam = nil return end
  end
  local m = kids(tint)[1]
  local d = m and attr(m, "diffuse.r")
  local o = attr(tint, "opacity")
  local dark = d ~= nil and d < 200
  if fadeLogs < 60 then
    fadeLogs = fadeLogs + 1
    out(string.format("pause fade: tint diffuse.r %s opacity %s -> %s",
      tostring(d), tostring(o), dark and "zoomed" or "normal"))
  end
  -- Zoom only for a window wider than 16:9 (r > 1); the z follows r live.
  local want = (dark and r > 1) and fadeZ / r or fadeZ
  if want ~= fadeSet then
    fadeSet = want
    pcall(setAttribute, fadeCam, "position.z", want)
  end
end
local function fixMenus()
  alignConfirmPrompt()
  if dialogWidth then
    local width = dialogWidth * math.max(1, r)
    if attr(dialogTint, "scale.x") ~= width then
      pcall(setAttribute, dialogTint, "scale.x", width)
    end
  end
  if not moveHud then return end
  -- Keep the page, labels and menus within the width of the book backing.
  -- At wider aspects only the decorative cover planes grow further.
  local extra = math.max(dx - 220, 0)
  menuDx = math.min(dx, 220) - math.min(extra * 0.47, 220)
  coverExtra = math.max(dx - menuDx, 0)
  cover = menuDx * tk("cover", 1)
  page = menuDx * tk("page", 0.95)
  card = dx * tk("card", 1.8)
  bookCover = menuDx * tk("bookcover", 0.95)
  paper = menuDx * tk("paper", 1.25)
  if screen == "title" then
    -- The animated fade is widened when its vertices are uploaded.
  elseif screen ~= "other" then
    -- Tell the host a menu is open: menus play small Bink previews (the
    -- Abilities pages), which must not letterbox the whole screen.
    if fixTick % 10 == 0 then pcall(output, "[fitwin-menu]") end
    spreadMenu(menu)
    if not menu and leftFrame then fitCover(leftFrame, "LeftFrame", -cover, -1) end
    -- Build 42-43 (shop, 2.39:1): the game positions each page's Contents
    -- itself when it flips pages, so moving Contents left the next page at
    -- its vanilla x, beside the current one; moving the Book or a page
    -- component reads back but does not draw. So a component page moves its
    -- grandchildren (the nodes inside Contents and the page's Group), which
    -- the game leaves alone.
    -- Overlap the page edge to cover the inactive page behind it on
    -- wider displays. Keep the controls and their clip masks together.
    local rightOverlap = math.min(extra * 0.38, 170)
    local pageInset = rightOverlap * 0.72
    page, paper = page - pageInset, paper - pageInset
    if screen == "mainmenu" then
      nudge(rightFrame, "RightFrame", "position.x", cover - rightOverlap)
    else
      -- Book screens: the right cover moves with the paper (page), so the
      -- page keeps its vanilla gap to it (build 44: at cover = dx, "Select
      -- A" slid under it; build 45: moving the text by dx instead put it
      -- out of step with the page's clip mask).
      childMove(rightFrame, "RightFrame", "^Group$", bookCover - rightOverlap)
    end
    fitCover(child(rightFrame, "Group"), "RightFrame/Group", 0, 1, rightOverlap)
    for _, pg in ipairs(kids(pages or {})) do
      local okt, t = pcall(getElementType, pg)
      local n = tostring(attr(pg, "name"))
      if okt and t == "component" then
        for _, c in ipairs(kids(pg)) do
          local okc, ct = pcall(getElementType, c)
          if okc and ct ~= "behavior" and ct ~= "material" and ct ~= "texture" then
            local name = tostring(attr(c, "name"))
            local path = "Pages/" .. n .. "/" .. name
            childMove(c, path, ".", page, false)
            if name == "Contents" then
              -- A turned page normally disappears behind the right cover.
              -- Fade the parked contents where the wider opening exposes it.
              local slot = attr(c, "position.x") or 0
              local offstage = math.min(1, math.max(0, (slot - 160) / 160))
              local fade = math.min(1, extra / 160) * offstage
              scaleBy(c, path, "opacity", 1 - fade)
            end
          end
        end
      elseif okt and t ~= "behavior" and t ~= "material" and t ~= "texture" then
        -- The paper backing (Page1_Background) moves a little further than
        -- the page (paper, 1.5 dx; tuned live at 2.22:1 on Items and the
        -- shop): below it a thin line showed left of the page's curved
        -- frame, from 1.6 dx a seam showed inside the page.
        -- Only the backing uses `paper`; a page node (the pause menu's
        -- Pages.Contents: map, renown, R icons) moves with the pages, or it
        -- ran 0.2 dx ahead of the cover (build 52).
        local d = n:find("Background") and paper or page
        local path = "Pages/" .. n
        nudge(pg, path, "position.x", d)
        if (applied[path .. ".position.x"] or 0) > 10 then childMove(pg, path, ".", d, false) end
      end
    end
    -- Shops: the shop's front page (FrontPage) and its paper
    -- (PageTextureFar/Near) sit beside the Book under Foreground. The front
    -- page moves with the Book pages, its paper with the paper backing (left
    -- unmoved, a strip of it showed on its own on Buy Items). The drop shadow
    -- (FrontPage.Blade.shadow) showed as a grey strip left of the frame on a
    -- wide window, so it is hidden there.
    local fg = child(layer, "Foreground")
    local fp = fg and child(fg, "FrontPage")
    if fp then
      childMove(fp, "FrontPage", ".", page, false)
      childMove(child(fg, "PageTextureFar"), "PageTextureFar", ".", paper, false)
      childMove(child(fg, "PageTextureNear"), "PageTextureNear", ".", paper, false)
      local sh = child(child(fp, "Blade"), "shadow")
      if sh then
        if first["FrontPage/shadow.opacity"] == nil then
          first["FrontPage/shadow.opacity"] = attr(sh, "opacity") or 75
        end
        local want = dx > 0.5 and 0 or first["FrontPage/shadow.opacity"]
        if attr(sh, "opacity") ~= want then pcall(setAttribute, sh, "opacity", want) end
      end
    end
    -- On the main menu the character cards wait just off a 16:9 screen, so
    -- they move out too (Boy left, Girl right), but only while they wait
    -- there: on New Game the game slides Boy and Girl in to the middle, and
    -- there the offset goes back to 0 so they land where vanilla puts them
    -- at any aspect (no overlap at 4:3). Waiting = Boy far out to the side
    -- (it rests at -831 after loading and -880 after New Game is backed out
    -- of; the slide-in spots are near +-150). Their parents' scale is
    -- animated, so stretching them distorts the cards (build 31), and the
    -- Group x did not draw right after loading, so the card's two faces
    -- (front, back) are moved.
    if boy and girl then
      local bx = attr(boy, "position.x")
      local waiting = bx and math.abs(bx) > 500
      local bg, gg = child(boy, "Group"), child(girl, "Group")
      -- The back face is turned, so its x runs the other way: Boy's back
      -- moves +card, its front -card (console tests: the back shows after
      -- loading, the front after backing out of New Game).
      childMove(bg, "Boy/Group", "^front$", waiting and -card or 0)
      childMove(bg, "Boy/Group", "^back$", waiting and card or 0)
      childMove(gg, "Girl/Group", "^front$", waiting and card or 0)
      childMove(gg, "Girl/Group", "^back$", waiting and -card or 0)
    end
    -- Build 19: widening BackgroundTint stretched the pause emblem (Options,
    -- which leaves it alone, looked right), so it is not touched any more.
    -- The minimap's quest markers are clones of ReusableTokens, which sits
    -- outside Pages, so it moves with the paper.
    -- Page text is clipped by Mask planes that sit outside Pages (Options:
    -- the settings were cut off), so every Mask outside Pages moves too.
    if not masks then
      masks = {}
      local function walkMasks(e, inPages)
        local k = kids(e)
        for i = 1, #k do
          local n = tostring(attr(k[i], "name"))
          local ip = inPages or n == "Pages" or n == "ExpandableMenu"
          if n:find("Mask") and not ip then masks[#masks + 1] = { k[i], n } end
          walkMasks(k[i], ip)
        end
      end
      walkMasks(layer, false)
      reusableTokens = find(layer, "ReusableTokens", 0)
    end
    for i = 1, #masks do
      nudge(masks[i][1], "Mask" .. i .. "/" .. masks[i][2], "position.x", page)
    end
    if reusableTokens then nudge(reusableTokens, "ReusableTokens", "position.x", page) end
    pauseFade()
  end
end
fixMenus()
-- Re-apply every frame from the UIContract behaviour's update, since a slide
-- change restores the authored values. GUI is that behaviour's self table.
if type(GUI) == "table" and not GUI.fitwinHooked then
  GUI.fitwinHooked = true
  local prev = GUI.onUpdate
  local frames = 0
  GUI.onUpdate = function(...)
    if prev then pcall(prev, ...) end
    if updateGraphicsOptions then updateGraphicsOptions() end
    frames = frames + 1
    fixTick = frames
    if frames == 1 then out("per-frame re-apply running (" .. screen .. ")") end
    if frames == 90 then dumpMenu(menu or find(layer, "Foreground", 0), screen) end
    live()
    for i = 1, #hudItems do pcall(applyHud, hudItems[i]) end
    pcall(fixMenus)
  end
  out("hooked GUI.onUpdate (" .. screen .. ")")
else
  out("no GUI table to hook: " .. tostring(GUI))
end
)lua";

inline constexpr char kMenuNavigationScript[] =
#include "fable2_menu_navigation.inc"
    ;

inline constexpr char kGraphicsOptionsScript[] =
#ifdef FABLE2_RUST_HOST
#include "fable2_graphics_options.inc"
#else
    ""
#endif
    ;

inline std::string BuildScript(float aspect, bool move_hud, bool log_tree, uint32_t screen_id) {
  char header[270];
  bool fast_menus = false;
  bool rust_menus = false;
  bool frame_menus = false;
#ifdef FABLE2_RUST_HOST
  fast_menus = REXCVAR_GET(fast_menu_navigation);
  rust_menus = REXCVAR_GET(rust_menu_navigation);
  frame_menus = REXCVAR_GET(menu_animations_per_frame);
#endif
  std::snprintf(header, sizeof(header),
                "local A, dx, moveHud, logTree, fitBook, screenID, fastMenus, rustMenus, frameMenus = %.4f, %.4f, %s, %s, %s, '%u', %s, %s, %s\n",
                aspect, 360.0 * aspect - 640.0, move_hud ? "true" : "false",
                log_tree ? "true" : "false", fable2::fitwindow::TrackBookPresentation() ? "true" : "false", screen_id,
                fast_menus ? "true" : "false", rust_menus ? "true" : "false",
                frame_menus ? "true" : "false");
  std::string script = header;
#ifdef FABLE2_RUST_HOST
  script += graphics_settings::DisplayNamesLua();
#endif
  return script + ((fast_menus || rust_menus) ? kMenuNavigationScript : "") +
      kGraphicsOptionsScript + kScript;
}

}  // namespace detail

// Called from fitwindow::Install once the aspect hook is live.
inline void Install(rex::memory::Memory* memory) {
  if (!memory) return;
  detail::g_memory.store(memory);
  REXSYS_INFO("[fit-window] HUD edge script ready, test build {} "
              "(fit_window_hud_to_edges = {}, layout log = {})",
              detail::kBuild, REXCVAR_GET(fit_window_hud_to_edges),
              detail::LogLayout());
}

// Runs the layout script in a presentation that just loaded. ctx is the
// state right after the game's own ProcessAndProcessAndProcess21_823FE988.
inline void OnPresentationLoaded(PPCContext& ctx, uint8_t* base,
                                 uint32_t presentation) {
  rex::memory::Memory* memory = detail::g_memory.load();
  if (!memory || !presentation) return;
  const bool move_hud = REXCVAR_GET(fit_window_hud_to_edges);
  const bool log_tree = detail::LogLayout();
  // 0 = the fit is off right now (`f2 ws off`): load the script at 16:9 so
  // the screen still follows a later `ws on` or `ws aspect`.
  float aspect = fable2::fitwindow::CurrentAspect();
  if (aspect <= 0.0f) aspect = 16.0f / 9.0f;
  if (!move_hud && !log_tree && !fable2::fitwindow::TrackBookPresentation()
#ifdef FABLE2_RUST_HOST
      && !REXCVAR_GET(fast_menu_navigation) && !REXCVAR_GET(rust_menu_navigation)
#endif
  ) return;

  const uint32_t index = detail::g_presentations.fetch_add(1) + 1;
  REXSYS_INFO("[fit-window] UI screen #{} loaded (0x{:08X}): running the HUD "
              "edge script, aspect {:.4f}",
              index, presentation, aspect);
  const std::string script = detail::BuildScript(aspect, move_hud, log_tree, presentation);
  if (script.empty() || script.size() >= detail::kScriptBufferSize) {
    REXSYS_WARN("[fit-window] HUD script is {} bytes, buffer is {}: not run",
                script.size(), detail::kScriptBufferSize);
    return;
  }

  // Same calls the game makes for its own strings, on a scratch frame below
  // the current stack pointer. Registers are restored afterwards.
  const PPCContext saved = ctx;
  if (!detail::g_script_buffer) {
    // One buffer for the script text, from the game's own allocator
    // (Allocate_SizeBucketed_Thunk_8221F3F0), kept for the whole run.
    ctx.r3.u64 = detail::kScriptBufferSize;
    REX_CALL_INDIRECT_FUNC(0x8221F3F0);
    detail::g_script_buffer = ctx.r3.u32;
    ctx = saved;
    if (!detail::g_script_buffer) {
      REXSYS_WARN("[fit-window] no guest memory for the HUD script; the HUD "
                  "stays in the middle");
      return;
    }
  }
  std::memcpy(memory->TranslateVirtual<char*>(detail::g_script_buffer),
              script.c_str(), script.size() + 1);
  const uint32_t frame = uint32_t(saved.r1.u64) - 256;
  const uint32_t string_object = frame + 96;
  *memory->TranslateVirtual<uint32_t*>(frame) =
      __builtin_bswap32(uint32_t(saved.r1.u64));  // back chain
  *memory->TranslateVirtual<uint32_t*>(string_object) = 0;
  ctx.r1.u64 = frame;

  ctx.r3.u64 = string_object;
  ctx.r4.u64 = detail::g_script_buffer;
  ctx.r5.s64 = -1;
  REX_CALL_INDIRECT_FUNC(0x8222CF18);  // ConstructRefCounted_8222CF18

  ctx.r3.u64 = string_object;
  ctx.r4.u64 = presentation;
  REX_CALL_INDIRECT_FUNC(0x823F8908);  // ProcessAndVcallAndProcess16_823F8908

  ctx.r3.u64 = string_object;
  REX_CALL_INDIRECT_FUNC(0x82214F08);  // DestructRefCounted_82214F08

  ctx = saved;
}

// A message from Gameface's report callback (r3 = level, r4 = text).
inline std::atomic<int64_t> g_menu_ms{0};  // last "[fitwin-menu]" report

inline void OnGamefaceMessage(uint32_t level, uint32_t text) {
  std::string message;
  if (!detail::ReadGuestString(text, message) || message.empty()) return;
  fable2::uievents::OnMessage(message);  // for the console's waitui / boot
#ifdef FABLE2_RUST_HOST
  if (message.starts_with("fireEvent: OnEnter") ||
      message.starts_with("fireEvent: FINISHED_TRANSITIONING_TO_GAME")) {
    fable2::graphics_options::ClearCapture();
  }
#endif
  if (message.starts_with("fireEvent: END_STARTED"))
    detail::g_opening_title.store(false, std::memory_order_relaxed);
#ifdef FABLE2_RUST_HOST
  using fable2::uievents::BookEvent;
  switch (fable2::uievents::fable2_ui_book_event(message.data(), message.size())) {
    case BookEvent::Open:
      fable2::fitwindow::SetBookCanvas(true);
      return;
    case BookEvent::Close:
      fable2::fitwindow::SetBookCanvas(false);
      return;
    case BookEvent::Handled:
      return;
    case BookEvent::Reset:
      fable2::fitwindow::SetBookCanvas(false);
      break;
    case BookEvent::Unhandled:
      break;
  }
#else
  // Ignore an old screen's exit if its child has already entered.
  static std::atomic<uint32_t> book_owner{0};
  constexpr std::string_view enter = "[book-enter]", exit = "[book-exit]";
  const std::string_view event(message);
  const bool entering = event.starts_with(enter);
  if (entering || event.starts_with(exit)) {
    const auto id = event.substr(entering ? enter.size() : exit.size());
    uint32_t owner = 0;
    if (std::from_chars(id.data(), id.data() + id.size(), owner).ec == std::errc{} && owner) {
      if (entering) {
        book_owner.store(owner);
        fable2::fitwindow::SetBookCanvas(true);
      } else if (book_owner.compare_exchange_strong(owner, 0)) {
        fable2::fitwindow::SetBookCanvas(false);
      }
    }
    return;
  }
  if (event.starts_with("[overlay-enter]") ||
      event.starts_with("fireEvent: FINISHED_TRANSITIONING_TO_GAME")) {
    book_owner.store(0);
    fable2::fitwindow::SetBookCanvas(false);
  }
#endif
  if (message.rfind("[fitwin-menu]", 0) == 0) {
    g_menu_ms.store(std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now().time_since_epoch())
                        .count());
    return;
  }
  if (!detail::LogLayout()) return;
  while (!message.empty() &&
         (message.back() == '\n' || message.back() == '\r')) {
    message.pop_back();
  }
  detail::Log("%s%s", level ? "[gameface] " : "", message.c_str());
}

}  // namespace fable2::fitwindow::ui

extern "C" void ProcessAndProcessAndProcess21_823FE988(PPCContext& ctx,
                                                       uint8_t* base) {
  const uint32_t presentation = ctx.r4.u32;
  __imp__ProcessAndProcessAndProcess21_823FE988(ctx, base);
  fable2::fitwindow::ui::OnPresentationLoaded(ctx, base, presentation);
}

extern "C" void NoOp_Stub_829CE870(PPCContext& ctx, uint8_t* base) {
  const uint32_t caller = uint32_t(ctx.lr);
  if (caller - fable2::fitwindow::ui::detail::kGamefaceCodeBegin <
      fable2::fitwindow::ui::detail::kGamefaceCodeEnd -
          fable2::fitwindow::ui::detail::kGamefaceCodeBegin) {
    fable2::fitwindow::ui::OnGamefaceMessage(ctx.r3.u32, ctx.r4.u32);
  }
  __imp__NoOp_Stub_829CE870(ctx, base);
}

// The game's own 2D screens (loading screens, the "Saving content" banner)
// are not Gameface. sub_8235B570 queues one textured quad for them and
// sub_8235B110 (its only caller's helper) writes the quad's 4 vertices: 64
// bytes each, position first, laid out on the 1280x720 render target. That
// target is stretched to the window, so these screens come out stretched,
// while the game's 2D text already corrects for the aspect (sub_8235CF68
// scales x by (1280/720)/A around the centre). Squeezing the quads the same
// way keeps them 16:9 in the middle, with the rest of the window black.
namespace fable2::fitwindow::ui::detail {
#ifdef FABLE2_RUST_HOST
extern "C" void fable2_ui_project_loading_widget(uint8_t*, float, float, float, float, float);
extern "C" bool fable2_ui_fit_quad(uint8_t*, float, bool, double);
extern "C" double fable2_ui_fit_text(double, float, bool, double);
extern "C" bool fable2_ui_panel_matches(const uint8_t*, uint32_t);
extern "C" void fable2_ui_correct_modal(uint8_t*, float, float, bool);
extern "C" void fable2_ui_clip_glyph_gutters(uint8_t*, uint32_t);
#endif
inline std::atomic<uint32_t> g_quad_logs{0};
inline thread_local uint32_t g_quad_caller = 0;  // caller of the quad submission
inline thread_local bool g_loading_transition_widget = false;
inline float LoadBEFloat(const uint8_t* p) {
  uint32_t v;
  std::memcpy(&v, p, 4);
  v = __builtin_bswap32(v);
  float f;
  std::memcpy(&f, &v, 4);
  return f;
}
#ifndef FABLE2_RUST_HOST
inline void StoreBEFloat(uint8_t* p, float f) {
  uint32_t v;
  std::memcpy(&v, &f, 4);
  v = __builtin_bswap32(v);
  std::memcpy(p, &v, 4);
}
#endif
inline void SqueezeQuad(uint8_t* base, uint32_t rect, uint32_t verts,
                        uint32_t caller) {
  if (!verts) return;
  const float aspect = fable2::fitwindow::CurrentAspect();
  uint8_t* v = base + verts;
  float r[4] = {0, 0, 0, 0};
  if (rect) for (int i = 0; i < 4; ++i) r[i] = LoadBEFloat(base + rect + i * 4);
  // In the front menu the widget is still on the panorama's camera plane.
  // The loading screen's own copy already uses its dedicated camera.
  const bool transition = g_loading_transition_widget && rect && LoadBEFloat(v + 4) < 0.0f &&
      (caller == 0x8235AEC1 || caller == 0x8235AEE9 ||
       caller == 0x8235AF11 || caller == 0x8235C981);
  if (transition) {
    // Project the authored rectangles in the active menu camera's field of
    // view. The full-screen loader uses a different camera and draw pass.
#ifdef FABLE2_RUST_HOST
    fable2_ui_project_loading_widget(v, r[0], r[1], r[2], r[3], aspect);
#else
    constexpr float vertical = 0.08924762f;
    const float horizontal = vertical * (aspect > 0.0f ? aspect : 16.0f / 9.0f);
    for (int i = 0; i < 4; ++i) {
      uint8_t* vertex = v + i * 64;
      const float w = LoadBEFloat(vertex + 12);
      StoreBEFloat(vertex, (r[i & 1 ? 2 : 0] / 640.0f - 1.0f) * horizontal * w);
      StoreBEFloat(vertex + 8, (1.0f - r[i < 2 ? 3 : 1] / 360.0f) * vertical * w);
    }
#endif
  }
  float x[4];
  for (int i = 0; i < 4; ++i) x[i] = LoadBEFloat(v + i * 64);
  const float lo = std::min(std::min(x[0], x[1]), std::min(x[2], x[3]));
  const float hi = std::max(std::max(x[0], x[1]), std::max(x[2], x[3]));
  // The quads come out in clip space; ((16/9)/A)^1 keeps the loading
  // screens and the saving/verifying banner at their 16:9 size with their
  // text inside (build 36, 32:9 screenshots). Build 15's square made the
  // banners too small and the text spilled out. fit_window_quad_power
  // changes the exponent live.
#ifdef FABLE2_RUST_HOST
  const bool squeeze = fable2_ui_fit_quad(v, aspect, REXCVAR_GET(fit_window_native_16x9),
                                         REXCVAR_GET(fit_window_quad_power));
#else
  const float kWide = 16.0f / 9.0f;
  const bool squeeze = REXCVAR_GET(fit_window_native_16x9) && aspect > kWide + 0.01f;
  if (squeeze) {
    const float s = float(std::pow(double(kWide / aspect), REXCVAR_GET(fit_window_quad_power)));
    for (int i = 0; i < 4; ++i) StoreBEFloat(v + i * 64, x[i] * s);
  }
  if (REXCVAR_GET(fit_window_native_16x9) && aspect > 0 && aspect < kWide) {
    const float scale = aspect / kWide;
    for (int i = 0; i < 4; ++i) {
      uint8_t* y = v + i * 64 + 8;
      StoreBEFloat(y, LoadBEFloat(y) * scale);
    }
  }
#endif
  // Each new caller + rect once (a count limit only ever showed the first
  // loading screen): tells which builder draws a screen's pieces.
  bool fresh = false;
  if (LogLayout()) {
    static std::mutex mu;
    static std::vector<uint64_t> seen;
    const uint64_t key = (uint64_t(caller) << 32) ^ (uint64_t(uint32_t(r[0])) << 20) ^
                         (uint64_t(uint32_t(r[1])) << 10) ^ uint64_t(uint32_t(r[2]) + uint32_t(r[3]) * 7);
    std::lock_guard<std::mutex> lock(mu);
    if (seen.size() < 4096 && std::find(seen.begin(), seen.end(), key) == seen.end()) {
      seen.push_back(key);
      fresh = true;
    }
  }
  if (fresh) {
    Log("[native-2d] quad from 0x%08X rect {%.0f, %.0f, %.0f, %.0f}: x %.2f..%.2f%s",
        caller, r[0], r[1], r[2], r[3], lo, hi,
        transition ? " (loading transition)" : squeeze ? " (squeezed)" : "");
  }
}
}  // namespace fable2::fitwindow::ui::detail

DECLARE_REX_FUNC(sub_8235ABA0);
extern "C" void sub_8235ABA0(PPCContext& ctx, uint8_t* base) {
  auto& active = fable2::fitwindow::ui::detail::g_loading_transition_widget;
  const bool previous = active;
  active = true;
  __imp__sub_8235ABA0(ctx, base);
  active = previous;
}

DECLARE_REX_FUNC(sub_8235B110);
DECLARE_REX_FUNC(sub_8235B570);
DECLARE_REX_FUNC(sub_8235B708);
DECLARE_REX_FUNC(sub_8235B350);
DECLARE_REX_FUNC(sub_8235CF68);
// The original guest framebuffer still needs the fitted text canvas when a
// narrow display puts bars above and below the native loading artwork.
bool fable2_fit_stock_loading_canvas() {
  const float aspect = fable2::fitwindow::CurrentAspect();
  return REXCVAR_GET(fit_window_native_16x9) && aspect > 0.f && aspect < 16.f / 9.f;
}
extern bool fable2_fixed_loading_canvas();
extern void fable2_loading_text_pixels(uint8_t* base, uint32_t descriptor, float aspect, bool fit);
DECLARE_REX_FUNC(sub_82358F70);
extern "C" void sub_82358F70(PPCContext& ctx, uint8_t* base) {
  const auto caller = ctx.lr;
  const uint32_t descriptor = ctx.r3.u32;
  __imp__sub_82358F70(ctx, base);
  if (caller == 0x8235D3F4) {
    fable2_loading_text_pixels(base, descriptor, fable2::fitwindow::CurrentAspect(),
                              REXCVAR_GET(fit_window_native_16x9));
  }
}

// The game's 2D text (sub_8235CF68, x in f1 on the 1280 canvas) already
// draws its letters at the right shape, but build 19-20 showed the text
// staying where it was while the banner behind it shrank to 16:9. So the x
// it is given moves toward the centre by (16/9)/A, matching the banner.
extern "C" void sub_8235CF68(PPCContext& ctx, uint8_t* base) {
  const float a = fable2::fitwindow::CurrentAspect();
#ifdef FABLE2_RUST_HOST
  ctx.f1.f64 = fable2::fitwindow::ui::detail::fable2_ui_fit_text(
      ctx.f1.f64, a, !fable2_fixed_loading_canvas() && REXCVAR_GET(fit_window_native_16x9),
      REXCVAR_GET(fit_window_text_power));
#else
  const float wide = 16.0f / 9.0f;
  if (!fable2_fixed_loading_canvas() && REXCVAR_GET(fit_window_native_16x9) && a > wide + 0.01f) {
    ctx.f1.f64 = 640.0 + (ctx.f1.f64 - 640.0) *
                             std::pow(double(wide / a), REXCVAR_GET(fit_window_text_power));
  }
#endif
  __imp__sub_8235CF68(ctx, base);
}

// Build 16 log: sub_8235B570 only drew four corner pieces on a loading
// screen. Its sibling sub_8235B708 (two rects) builds its quad with
// sub_8235B350, vertices in r6, the same layout.
extern "C" void sub_8235B708(PPCContext& ctx, uint8_t* base) {
  if (ctx.lr == 0x8235C51C) fable2::fitwindow::SetBookCanvas(false);
  fable2::fitwindow::ui::detail::g_quad_caller = uint32_t(ctx.lr) | 1;
  __imp__sub_8235B708(ctx, base);
}

extern "C" void sub_8235B350(PPCContext& ctx, uint8_t* base) {
  const uint32_t rect = ctx.r4.u32;
  const uint32_t verts = ctx.r6.u32;
  const uint32_t caller = fable2::fitwindow::ui::detail::g_quad_caller;
  __imp__sub_8235B350(ctx, base);
  fable2::fitwindow::ui::detail::SqueezeQuad(base, rect, verts, caller);
}

extern "C" void sub_8235B570(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::g_quad_caller = uint32_t(ctx.lr);
  __imp__sub_8235B570(ctx, base);
}

extern "C" void sub_8235B110(PPCContext& ctx, uint8_t* base) {
  const uint32_t rect = ctx.r4.u32;
  const uint32_t verts = ctx.r5.u32;
  const uint32_t caller = fable2::fitwindow::ui::detail::g_quad_caller;
  __imp__sub_8235B110(ctx, base);
  fable2::fitwindow::ui::detail::SqueezeQuad(base, rect, verts, caller);
}


namespace fable2::fitwindow::ui::detail {

// The title atlas also supplies the logo. Identify the fade by its full-screen
// geometry and swatch so the logo and legal text keep their authored size.
inline bool IsOpeningFade(const uint8_t* v, uint32_t material) {
  constexpr uint32_t kTitleAtlas = 0x6B8D400F;
  const auto matches = [v](unsigned offset, float value) {
    return std::abs(LoadBEFloat(v + offset) - value) < 0.0001f;
  };
  return material == kTitleAtlas && g_opening_title.load(std::memory_order_relaxed) &&
         matches(0, -6.4f) && matches(72, 6.4f) && matches(8, -3.6f) &&
         matches(2 * 72 + 8, 3.6f) && matches(48, 0.82f) && matches(52, 0.672f);
}

// The scrolling backdrop uses a repeated strip of seven columns and two rows.
inline bool IsTitlePanorama(const uint8_t* v, uint32_t material) {
  constexpr uint32_t kTiles[] = {0x099E8683, 0x1D960609, 0x2FB5325B, 0x3FE165C6,
                                 0x45DACAF7, 0x5882A67F, 0x6F7F6A18, 0x8D74118E,
                                 0x8EF49D45, 0xBE651C14, 0xDC3604ED, 0xE1243C8A,
                                 0xE4B1DD00, 0xEBBDA5CC};
  const float width = LoadBEFloat(v + 72) - LoadBEFloat(v);
  return std::abs(width - 5.12f) < 0.001f &&
         std::binary_search(std::begin(kTiles), std::end(kTiles), material);
}

#ifdef FABLE2_RUST_HOST
inline bool MatchesPanel(const uint8_t* vertices, uint32_t material) {
  return fable2_ui_panel_matches(vertices, material);
}
inline void ClipGlyphGutters(uint8_t* vertices, uint32_t count) {
  fable2_ui_clip_glyph_gutters(vertices, count);
}
#else
// GameFace animates the nine pieces of a translucent panel independently.
// Their nominally shared vertices drift by a fraction of a canvas pixel.
// Use the center tile as the common boundary for its following eight pieces.
struct PanelEdges {
  uint32_t material;
  unsigned remaining;
  float depth, left, right, bottom, top;
};
inline thread_local PanelEdges panel{};
inline bool MatchesPanel(const uint8_t* v, uint32_t material) {
  if (LoadBEFloat(v + 48) == 0.117f && LoadBEFloat(v + 52) == 0.758f &&
      LoadBEFloat(v + 3 * 72 + 48) == 0.133f &&
      LoadBEFloat(v + 3 * 72 + 52) == 0.742f) {
    panel = {material, 8, LoadBEFloat(v + 4), LoadBEFloat(v),
             LoadBEFloat(v + 72), LoadBEFloat(v + 8), LoadBEFloat(v + 2 * 72 + 8)};
    return false;
  }
  if (!panel.remaining) return false;
  --panel.remaining;
  if (material != panel.material || LoadBEFloat(v + 4) != panel.depth) return false;
  const float u = LoadBEFloat(v + 48), t = LoadBEFloat(v + 52);
  return (u == 0.016f && t == 0.75f) || ((u == 0.014f || u == 0.125f) && t == 0.75f) ||
         (u == 0.121f && (t == 0.748f || std::abs(t - 0.859f) < 0.00001f));
}
inline float JoinPanelEdge(float value, float a, float b) {
  // One vertex unit spans 100 authored pixels. Match edges within a quarter pixel.
  constexpr float tolerance = 0.0025f;
  if (std::abs(value - a) <= tolerance) return a;
  if (std::abs(value - b) <= tolerance) return b;
  return value;
}
// Stop the outline filter at the transparent gutter around a packed glyph.
inline void ClipGlyphGutters(uint8_t* data, uint32_t count) {
  constexpr unsigned stride = 20;
  for (uint32_t i = 0; i < count; i += 4, data += 4 * stride) {
    const float u0 = LoadBEFloat(data + 12), v0 = LoadBEFloat(data + 16);
    const float u1 = LoadBEFloat(data + 2 * stride + 12);
    const float v1 = LoadBEFloat(data + 2 * stride + 16);
    // ASCII occupies the first two rows, then v through z at the start
    // of the third. Their blank gutters can be trimmed without touching ink.
    const bool ascii = v0 == 1.f / 256.f || v0 == 29.f / 256.f ||
                       (v0 == 57.f / 256.f && u1 <= 63.f / 512.f);
    if (!ascii ||
        std::abs((v1 - v0) * 256.f - 27.f) > 0.01f || u1 - u0 < 2.f / 512.f) continue;
    const float dx = (LoadBEFloat(data + 2 * stride) - LoadBEFloat(data)) *
                     (0.65f / 512.f) / (u1 - u0);
    const float dy = (LoadBEFloat(data + 2 * stride + 4) - LoadBEFloat(data + 4)) *
                     (1.f / 256.f) / (v1 - v0);
    for (unsigned j = 0; j < 4; ++j) {
      uint8_t* v = data + j * stride;
      const float xSign = j < 2 ? 1.f : -1.f;
      const float yInset = j == 0 || j == 3 ? 0.65f : -1.5f;
      StoreBEFloat(v, LoadBEFloat(v) + xSign * dx);
      StoreBEFloat(v + 4, LoadBEFloat(v + 4) + yInset * dy);
      StoreBEFloat(v + 12, LoadBEFloat(v + 12) + xSign * (0.65f / 512.f));
      StoreBEFloat(v + 16, LoadBEFloat(v + 16) + yInset / 256.f);
    }
  }
}
#endif
}  // namespace fable2::fitwindow::ui::detail

// Widen backdrops that already cover the authored canvas. The title uses an
// animated fade quad, and the modal screenshot already includes the scene aspect.
DECLARE_REX_FUNC(ProcessAndProcessAndProcess575_8220A528);
extern "C" void ProcessAndProcessAndProcess575_8220A528(PPCContext& ctx,
                                                        uint8_t* base) {
  constexpr uint32_t kGuiQuadUploadReturn = 0x821EAF78;
  constexpr uint32_t kScreenshotTextureKey = 0x8349797C;  // Art\GUI\Persistant\Screenshot
  constexpr uint32_t kMaterialKeyOffset = 624 + 496;  // prepared quad in the GUI draw object
  constexpr uint32_t kVertexStride = 72;
  constexpr uint32_t kVertexCount = 4;
  constexpr float kAuthoredAspect = 16.0f / 9.0f;
  const float aspect = fable2::fitwindow::CurrentAspect();
  if (ctx.lr == 0x821DDDE8 && ctx.f22.f64 == 512 && ctx.f21.f64 == 256 &&
      ctx.r3.u32 <= 256 && ctx.r3.u32 % 4 == 0) {
    fable2::fitwindow::ui::detail::ClipGlyphGutters(base + ctx.r6.u32, ctx.r3.u32);
  }
  if (ctx.lr != kGuiQuadUploadReturn) {
    __imp__ProcessAndProcessAndProcess575_8220A528(ctx, base);
    return;
  }
  using namespace fable2::fitwindow::ui::detail;
  const uint32_t material = REX_LOAD_U32(ctx.r19.u32 + kMaterialKeyOffset);
  const auto* vertices = base + ctx.r6.u32;
  const bool screenshot = aspect > 0 && aspect != kAuthoredAspect && material &&
                          material == REX_LOAD_U32(kScreenshotTextureKey);
  const bool fade = aspect > kAuthoredAspect && IsOpeningFade(vertices, material);
  // The first tile begins at -8.96. Translate the entire strip at wider aspects
  // so the pan starts with a little overscan and keeps its existing animation.
  const float panorama_shift = 8.84f - 3.6f * aspect;
  const bool panorama = panorama_shift < 0 && IsTitlePanorama(vertices, material);
  if (fade) {
    static std::atomic_flag logged;
    if (!logged.test_and_set(std::memory_order_relaxed))
      Log("[title-fade] Widened opening fade for aspect %.4f", aspect);
  }
  const bool join = MatchesPanel(vertices, material);
  if (!screenshot && !fade && !panorama && !join) {
    __imp__ProcessAndProcessAndProcess575_8220A528(ctx, base);
    return;
  }

  // At this call site r6 points to four prepared vertices. The GUI retains and
  // reuses them. Give the upload a per-call copy so a resize takes effect on
  // the next draw and the original positions and texture coordinates survive.
  const auto saved_sp = ctx.r1;
  constexpr uint32_t kFrameSize = 0x180;
  constexpr uint32_t kVertexOffset = 0x50;  // after the PPC linkage and argument area
  static_assert(kVertexOffset + kVertexCount * kVertexStride <= kFrameSize);
  ctx.r1.u32 -= kFrameSize;
  REX_STORE_U32(ctx.r1.u32, saved_sp.u32);
  const uint32_t scratch = ctx.r1.u32 + kVertexOffset;
  std::memcpy(base + scratch, vertices, kVertexCount * kVertexStride);
  const float scale = panorama ? 1.0f : aspect / kAuthoredAspect;
  const float offset = panorama ? panorama_shift : 0.0f;
#ifdef FABLE2_RUST_HOST
  fable2_ui_correct_modal(base + scratch, scale, offset, join);
#else
  for (uint32_t vertex = 0; vertex < kVertexCount; ++vertex) {
    uint8_t* x = base + scratch + vertex * kVertexStride;
    if (join) {
      StoreBEFloat(x, JoinPanelEdge(LoadBEFloat(x), panel.left, panel.right));
      StoreBEFloat(x + 8, JoinPanelEdge(LoadBEFloat(x + 8), panel.bottom, panel.top));
    } else {
      const float scaled = LoadBEFloat(x) * scale;
      StoreBEFloat(x, panorama ? scaled + offset : scaled);
    }
  }
#endif
  ctx.r6.u64 = scratch;
  __imp__ProcessAndProcessAndProcess575_8220A528(ctx, base);
  ctx.r1 = saved_sp;
}

// Videos (Bink, art\videos\*.bik) are drawn full-screen by the game, so with
// the frame stretched to the window (present_letterbox = false) they came out
// stretched. While one plays, the presenter goes back to letterboxing, which
// keeps the game's 16:9 video-mode shape with bars at the sides, and returns
// to filling the window when it ends. "Playing" = one of the ten Bink entry
// points the game calls (the BINK section 0x832B3600-0x832C2A3C; call sites
// in the game's wrapper around 0x82A3B900) ran in the last 300 ms.
namespace fable2::fitwindow::ui::detail {
inline constexpr int kBinkEntries = 10;
inline std::atomic<uint32_t> g_bink_calls[kBinkEntries];
inline std::atomic<int64_t> g_bink_last_ms{0};
inline int64_t NowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}
inline void NoteBink(int entry) {
  g_bink_calls[entry].fetch_add(1, std::memory_order_relaxed);
  g_bink_last_ms.store(NowMs(), std::memory_order_relaxed);
}
}  // namespace fable2::fitwindow::ui::detail

namespace fable2::fitwindow::ui {
// Call once a frame (the console poll does). Switches letterboxing on while a
// video plays and back off after, if the fit is on.
inline void TickVideo() {
  static bool playing = false;
  const int64_t last = detail::g_bink_last_ms.load(std::memory_order_relaxed);
  // A menu's own preview video (Abilities) is not a full-screen video.
  const bool menu_up = detail::NowMs() - g_menu_ms.load(std::memory_order_relaxed) < 600;
  const bool now_playing = last != 0 && detail::NowMs() - last < 300 && !menu_up;
  if (now_playing == playing) return;
  playing = now_playing;
  if (rex::cvar::GetFlagByName("fit_game_to_window") != "true") return;
  fable2::fitwindow::SetVideoCanvas(playing);
  std::string counts;
  for (int i = 0; i < detail::kBinkEntries; ++i)
    counts += " " + std::to_string(detail::g_bink_calls[i].load(std::memory_order_relaxed));
  REXSYS_INFO("[fit-window] video {}: letterbox {} (Bink entry calls:{})",
              playing ? "started" : "ended", playing ? "on" : "off", counts);
}
}  // namespace fable2::fitwindow::ui

DECLARE_REX_FUNC(sub_832B3DE0);
extern "C" void sub_832B3DE0(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(0);
  __imp__sub_832B3DE0(ctx, base);
}

DECLARE_REX_FUNC(sub_832B3EB8);
extern "C" void sub_832B3EB8(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(1);
  __imp__sub_832B3EB8(ctx, base);
}

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1677_832B4F98);
extern "C" void ProcessAndProcessAndProcess1677_832B4F98(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(2);
  __imp__ProcessAndProcessAndProcess1677_832B4F98(ctx, base);
}

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1675_832B5530);
extern "C" void ProcessAndProcessAndProcess1675_832B5530(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(3);
  __imp__ProcessAndProcessAndProcess1675_832B5530(ctx, base);
}

DECLARE_REX_FUNC(sub_832B57E8);
extern "C" void sub_832B57E8(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(4);
  __imp__sub_832B57E8(ctx, base);
}

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1678_832B5A18);
extern "C" void ProcessAndProcessAndProcess1678_832B5A18(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(5);
  __imp__ProcessAndProcessAndProcess1678_832B5A18(ctx, base);
}

DECLARE_REX_FUNC(sub_832B5C18);
extern "C" void sub_832B5C18(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(6);
  __imp__sub_832B5C18(ctx, base);
}

DECLARE_REX_FUNC(sub_832B5E40);
extern "C" void sub_832B5E40(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(7);
  __imp__sub_832B5E40(ctx, base);
}

DECLARE_REX_FUNC(ProcessAndProcessAndProcess499_832B6110);
extern "C" void ProcessAndProcessAndProcess499_832B6110(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(8);
  __imp__ProcessAndProcessAndProcess499_832B6110(ctx, base);
}

DECLARE_REX_FUNC(sub_832B6440);
extern "C" void sub_832B6440(PPCContext& ctx, uint8_t* base) {
  fable2::fitwindow::ui::detail::NoteBink(9);
  __imp__sub_832B6440(ctx, base);
}
