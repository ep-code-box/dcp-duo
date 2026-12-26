# AI Companion Cooking

At a Cooking Camp, AI companions cook through their own cursors: they pick ingredients, cook, season, stir, take dishes
out, serve the party and eat. The game does everything else. It performs every pickup, placement, stir, serving, bite,
score and buff, and a companion only moves its cursor and presses the camp confirm button. A companion never creates food,
bonuses, score or quality, never changes the camp timer and never touches your save.

## Availability

| | |
| --- | --- |
| Default | Off |
| Where | Launcher, **Gameplay** page, and the in-game Options menu (F1), **Gameplay** page. The F1 change applies at once |
| Setting | `ai_companion_cooking` in `dcp.ini` (`0` or `1`) |
| Online Play | Not available. Camps are offline only; a camp with a remote player seated leaves the companions to the game |
| Builds | All eight supported builds |

At startup the port finds the camp code in the build's own executable and checks every hooked site, the code around it
and the recipe table before it changes anything. The sites of USA 1.00/1.01, Japan 1.00/1.02/1.03 and Asia/Hong Kong
1.00 were checked against those executables. Asia/Hong Kong 1.02 and Europe 1.03 have no local executable to check against,
so their sites are only found and verified at startup. If any check fails, nothing is installed, the log says why, and
the in-game Options menu does not list the option.

With the option Off, or outside a cooking camp, the game behaves exactly as before.

## The six cooks

Each camp with companions gives every companion a different cook, chosen at random for that camp. One of them is always
the Gourmet Cook. A companion keeps its cook until the camp ends, and the next camp draws again, avoiding repeats where
there is a choice.

| Cook | How it plays |
| --- | --- |
| Traditional Cook | Balanced dishes, steady pace, serves companions first |
| Host Helper | Looks after you first, but never forces you to eat or waits for your plate |
| Multitasking Cook | Keeps several dishes going when there is spare cookware; serves the closest companion |
| Gourmet Cook | Goes for the best dishes the table offers, with up to three seasonings |
| Party Support | Serves whoever has eaten the least |
| Fast Cook | Quick, simple dishes to the nearest free plate |

## What they cook

Companions use the ingredients that are on the table now. They compare what each ingredient gives on each cookware for
the party and for the time left, and if the best ingredient is gone they take the next best. They season while a dish
cooks, stir when the game allows it, take a dish out while it is well cooked, and serve a free plate. Near the end of the
camp they stop starting dishes that cannot finish.

You keep full control. A companion does not touch an ingredient or cookware your cursor is on, and never takes, seasons
or moves your dish. If you take something a companion had planned, it chooses again. You decide when to eat.

## Leaderboards and results

Food a companion served counts as assistance. Once a companion has served a dish at a camp, the Combat Statistics
adventure and the Boss Battle attempt in progress are marked as assisted and stay off the competitive boards. The
characters themselves get no permanent mark, so what they play afterwards can rank. With the option on but no dish
served, nothing is marked. The feature only runs offline.

## Stop Cooking Timer

A separate option that stops the Cooking Camp countdown, so you can cook at your own pace. It is independent of AI
Companion Cooking: either works without the other, and neither changes how fast the companions or you cook. There is no
speed setting.

| | |
| --- | --- |
| Default | Off |
| Where | Launcher, **Gameplay** page, after AI Companion Cooking, and the in-game Options menu (F1), **Gameplay** page. The F1 change applies at once, also during a camp |
| Setting | `stop_cooking_timer` in `dcp.ini` (`0` or `1`) |
| Online Play | Not available. With Online Play on, or a remote player seated at the camp, the countdown runs as usual |
| Builds | All eight supported builds |

On, the camp's countdown keeps its current value. The rest of the camp runs as usual: cursors, ingredients, cookware,
cooking progress, seasonings, the companions and the score. The timer on screen shows the same value. Off, the countdown
continues from that value, with no reset and no extra time, and the camp ends the game's usual way. The game's own
pauses (tutorial and message windows) and the camp's own early end are left as they are. Only the camp's countdown is
affected; other timers keep running.

At startup the port finds the timer code in the build's own executable and checks it before it changes anything, the
same way as for AI Companion Cooking; the option needs AI Companion Cooking's camp code to be found as well (the option
itself does not need to be On). The code was checked in the USA 1.00/1.01, Japan 1.00/1.02/1.03 and Asia/Hong Kong 1.00
executables. Asia/Hong Kong 1.02 and Europe 1.03 are only found and verified at startup. If a check fails, nothing is
installed, the log says why, and the in-game Options menu does not list the option.

While the countdown is actually being held, companions no longer stop for lack of time: they keep picking ingredients,
cooking, seasoning and serving, each with their own cook, and one that had stopped resumes at once. The remaining time
is not changed or replaced. With the option Off, with Online Play, or on a build where the timer code was not found, the
original limits apply, and they return on the next frame when the option is turned Off.

A camp where the countdown was actually stopped counts as assisted, the same way as a cheat: Combat Statistics, Boss
Battle results and the party's Character Integrity are marked, and those results stay off the competitive boards. Turning
the option Off again does not clear that mark. Turning it On without a camp, or during a camp the game itself has paused,
marks nothing. The log has `Stop Cooking Timer:` lines for each camp.

## Cursor placement

Companions place their cursor on the point they want, the way a touch would, instead of steering it with the stick: the
camp's hover test reads only the cursor's point, so the target is hovered the next frame. Serving takes about a quarter
of the time it took with the stick. `DCP_AI_COOK_STICK=1` (environment, or `env.txt` on Android) brings the stick steering
back.

## Player order (Android bottom screen)

On the Retroid Pocket Duo's bottom screen, tapping a dish in the cooking tab makes your own cursor cook that dish and put
it on an empty plate (your own first), then hands the cursor back; a cancel button stops it. It runs whatever the
companions' setting, never in an online camp. docs/ANDROID_DASHBOARD.md has the details.

## Limits

- Online Play and camps with a remote player are not covered.
- Real play has been checked on USA 1.00 only. The other builds share its camp code and recipe table byte for byte,
  apart from where the code sits; they have not been played.
- The game's own companion logic is not replaced outside the camp.
- The recipe tables the cooks read are listed in [COOKING_RECIPES.md](COOKING_RECIPES.md).
- When something goes wrong at a camp, the log has `AI Cooking:` lines for each companion. Please attach it to a bug
  report.

## Test recording (Android dashboard)

The cooking tab has **테스트 기록 시작 / 테스트 기록 종료**. Capture is off at app startup and is not saved as a setting.
Start it before reproducing one dish, then stop it. Records go to the current game log in `files/logs/`, between
`TEST_RECORD_START` and `TEST_RECORD_STOP`; this captures events, not screen video.

Each record names the seat, flow step, action, input edges, observed cursor/hover/held object and native handler result.
Capture includes events without a normal text log, such as the press/release latch and station/plate handler entry.
No extra polling or recording thread runs. The handheld's existing periodic state summary is enabled only during capture.
A capture automatically stops after 2,000 events (`reason=limit`) to bound the file size; another press starts a new capture.
Turning capture off flushes the log. The legacy `DCP_AI_COOK_LOG` diagnostic environment switch is independent.

## Headless original-code input probe on Mac

`bash tools/test-cooking-native.sh /external/path/to/CUSA10209-1.00/boot.bin`

This focused target builds the cooking hook code with the host compiler, exports five virtual pads from its
actual input writer (idle, press, held, release, idle after release), and runs the user's original x86 input readers
`0x44340`, `0x44490`, `0x445b0` in an isolated Unicorn VM. No Mac game runtime, Android device, CPK assets or save
changes are needed. The original game executable stays external to the repository. Python Unicorn must be installed;
on macOS its JIT must run in an environment that permits JIT memory.

The probe checks 24 original-code results, including the former wrong release-byte negative control and the native
blocked/disabled action gates. The pressed reader ignores the disabled byte checked by held/released, so the test
preserves that native distinction. The C-hook fixture export passes 94 checks. The existing full host suite still
passes 59,217 checks. The report defaults to `/tmp/dcp-cooking-native-report.json` (second argument overrides it).

This is a headless input-component test. It does not launch or render a camp and does not verify live picking,
placing, stirring, seasoning or serving, the Android Box64 bridge, GPU, or touch-device delivery. A complete native
camp replay requires additional captured state and runtime work; passing this probe is not real-game verification.

## Held physical-device movement isolation

The cursor controller's held-confirm update calls `0x3998d0` from `0x39a841` on HK 1.00.
That function gets the physical pointer through global `0x45260`, independently of the virtual pad returned by
our cursor-pad hook, then writes controller `+0xabc/+0xac0`. Reapplying the target at the manager frame cannot
prevent that later write. This path was missing from the previous pad-reader and placement-only tests.

A thirteenth, byte-located call hook now skips that physical mover only for a fresh, driven camp cursor with an
owned touch anchor matching its current actor. The hook reapplies its anchor and leaves the native press/release
and world-interaction dispatch running. Uncontrolled humans, released orders and cursors with no touch anchor
keep the original device path. The call window, callee entry, full cursor-region digest, hook overlap and stub
capacity are checked before installation. The additional site is not stored as an assumed fixed offset.

`tools/cooking_motion_native_probe.py` executes the original held mover using actual hook-exported pads and
controlled physical-device/config/render fixtures. It checks that an inactive physical device preserves the target,
while an active physical device overwrites it regardless of virtual-pad held state. This is an unpatched-path
regression demonstration, not Android verification; the C host tests separately exercise the production hook's
ownership/skip logic, including 1P orders with companion cooking off and cancellation back to manual control.

The complete host suite passes 59,394 checks, and locating/verifying/installing all 13 hooks on a host-memory copy
of the user's original CUSA10209-1.00 boot passes 43 checks. No executable or save file is patched on disk.

## Wrong-object pickup recovery regression

Capture 080 showed intended food pickups returning seasoning instead. The new host
`PlayerWrongPickupRecoveryTest` injects this result at the model's release boundary,
with companion cooking off, for both cookware choices and one or three consecutive
wrong pickups. Before the correction, three wrong pickups caused an escalating
inaccessible-target penalty and the order ended as `stuck`, although the requested
food remained available. A wrong carried unit now triggers geometry reevaluation
without marking the intended ingredient inaccessible. Genuine unreachable-target
failures retain their existing avoidance policy.

All four recovery cases now put down each wrong item, pick the requested food once,
use the selected cookware kind, serve, and return the cursor. These tests execute
the production planner against a model; they do not replay native hover/movement
or prove Android cooking. The original physical mover and production ownership
hook are still tested separately. Live pickup-to-serving remains unverified.

## Hover changed while confirm is held

`PlayerHeldHoverFaultTest` injects an unrelated seasoning hover for 8 or 40 held
frames, before picking and while placing food, for both cookware choices. Before
the correction the 40-frame pickup cases released on the unrelated seasoning;
the previous `HOLD_EXTRA` limit merely delayed the incorrect release.

The held phase now keeps aiming at the verified press point. If the native hover
does not recover within that allowance, it keeps confirm held while seeking an
empty table point. Corner points are candidates, not presumed empty: the cursor
must reach one and report stable empty native hover before releasing. The action
then fails without penalizing the intended target and the normal recovery flow
continues. A changed hover is no longer permission to release on another object.
The camp/order lifetime guards still apply if no empty point can be confirmed.

All eight injected hover cases serve in the model without picking the wrong
seasoning or issuing a logged release with mismatched expected hover. Full host
suite: 59,816 checks, zero failures. This is a newly reproduced unsafe path, not
proof of the cause of the latest device report: the device is offline and its
latest failure log has not been obtained. Android gameplay remains unverified.
