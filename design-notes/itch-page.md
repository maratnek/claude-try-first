# itch.io page kit: first free Web playtest

Status: draft for owner approval, 2026-12-03. Text is checked against `dev` source (`src/input.cpp`, `src/main.cpp`, `src/menu.cpp`, `src/level.cpp`, `src/level_def.cpp`, `src/settings.cpp`, `src/progress_store.cpp`). Placeholder `[GAME NAME]` everywhere. Builds on `design-notes/rollout-plan.md` (entry criteria, measurement) and `design-notes/release-notes/v0.1.md`. Re-check every "known issue" line against the final build before pasting.

Name ideas, suggestions only (owner picks, and checks the name is free on itch.io and later the App Store):
- A: Little Biplane
- B: Gate Run
- C: Low Pass

## 1. Tagline and short description

Tagline: `A short, calm 1920s biplane flight: take off, fly the rings, land.`

Short description (itch.io limit 160 characters; this is 123):
`Fly a 1920s biplane over low-poly hills: take off, pass the rings, cross the gate and land. One short level. Free playtest.`

## 2. Long description (paste into the page body)

> **[GAME NAME]** is a small arcade flight game. You fly a 1920s biplane along a 1 km course: roll down the runway, lift off, thread four checkpoint rings, fly through the gold finish gate and land.
>
> This is an early playtest build, not the finished game. What is in it:
>
> - One level, from takeoff to landing.
> - One plane, a 1920s biplane. The throttle sets engine power and stays where you leave it. With the power off it glides down, and too slow it stalls.
> - Turns come from banking the plane. On the ground it only steers while rolling.
> - Obstacles: pine trees on the course crash the plane, green treetop and bush spheres only damage it (the plane shows bent, scorched parts). A hard landing or crash breaks the plane apart.
> - A results screen with your time, a medal, 1 to 3 stars and your best time.
> - Low, Medium and High graphics presets, procedural sounds, works with keyboard or touch.
>
> What is not in it: more levels, unlocks, plane customization, a phone app. If you want those, say so in the survey below. It helps decide what gets built.
>
> **Please tell me what you think:** [LINK TO SURVEY]. One question, takes ten seconds.

## 3. Controls

Keyboard (verified in `ReadFlightInput`, `UpdateMenu`, `UpdateFrame`):

| Key | Action |
| --- | --- |
| Down arrow | Pitch up (nose up, like pulling back) |
| Up arrow | Pitch down |
| Left / Right arrow | Bank left / right |
| A / D | Rudder left / right |
| W / S | Engine power up / down (stays where you leave it; for braking after landing set power to 0, then hold S) |
| Up/Down + Enter or Space, or click | Menu: choose and press Play |
| R | Restart. Works on the crash and results screens, and after a safe landing |
| M | Back to the menu (crash and results screens only) |
| F1 | Cycle graphics preset Low / Medium / High |
| - / = | Master volume down / up (in 10% steps) |
| Q (desktop build only) | Exit on the menu and crash screen; not in the browser |

Touch (phone or tablet; the overlay appears after the first touch):

| Control | Action |
| --- | --- |
| Drag anywhere on the left half of the screen | Virtual stick. Drag down: nose up. Drag up: nose down. Drag left / right: bank left / right. The stick starts where your thumb lands |
| Right side `+` / `-` buttons | Engine power up / down |
| Menu: tap Play | Start |
| Top-right buttons during a run: `Gfx: <preset>`, `Vol -`, `Vol +` | Change graphics preset and volume |
| `RESTART` / `MENU` buttons on the crash and results screens | Same as R / M. Mouse click also works on them |

Touch has no rudder: banking is enough to turn. The browser page also has a Fullscreen button and asks you to rotate to landscape.

## 4. How to play in 60 seconds (paste as its own section)

1. Press Play (Enter, Space, click or tap).
2. Hold W (touch: hold `+`) to raise engine power. The plane rolls forward; on the ground you steer with A / D.
3. At speed, pull back (Down arrow, touch: drag the stick down) to take off.
4. Fly straight ahead toward the gold gate, 1 km away. Pass through the checkpoint rings (they are optional but give stars). Avoid the pine trees on the course (they crash the plane); green treetop and bush spheres only damage you.
5. To turn, bank (Left / Right arrow) and pull back a little. A banked plane sinks unless you pitch up.
6. After the gate, a message says "Land to finish": set power to 0 early (a plane that touches down with power left on rolls a long way), glide down gently and touch down on the flat ground. When the plane has slowed right down (about 29 km/h) the results screen appears.
7. Hard landing or crash? Press R (touch: RESTART) and try again.

## 5. Known issues (paste as its own section)

> This is a test build. Things you may run into:
> - Flying feel has not been tuned by many people yet. High-speed turns are wide, and a plane rolled over without pulling up sinks fast.
> - Set power to 0 before touchdown, or the plane rolls on for a long time before the results screen appears.
> - On phones the controls and sound have only had a little testing. If the screen scrolls, the sound stays silent after your first tap, or it runs slowly, please say which phone and browser.
> - The browser version defaults to Low graphics. Your best time is stored in your browser, but the graphics preset is not.
> - Background scenery trees and rocks have no collision: you can fly through them (only the pine trees on the course are solid).
> - The damage look and the snow and smoke can look chunky. Sound has not been checked on every device.

## 6. Feedback survey

Question (exact wording): `Would you play this again?`

Answers (single choice, required): `Yes` / `Maybe` / `No`

Optional comment prompt: `Anything you want to tell me? (what was fun, what was confusing, what broke). Mention your device and browser if it did not run well.`

Optional second field (not part of the 60% number, makes sorting easier): `Did you play on: Phone / Computer`. Leave it out if the owner wants one question exactly. Do not ask for name or email.

Counting rule (from `rollout-plan.md`): only `Yes` is positive. `Maybe` and `No` are not. The goal is met at 10 or more responses with 60% or more `Yes`.

Create it in a free form tool (Google Forms is the example; Tally or Microsoft Forms work the same way):
1. Create a new blank form titled `[GAME NAME] playtest`.
2. Add a multiple-choice question with the exact wording above. Add `Yes`, `Maybe`, `No`. Mark it required. Turn off "Other".
3. Add a paragraph (long text) question with the comment prompt. Not required.
4. In settings: do not collect email addresses, do not require sign-in, do not limit to one response (that needs a login), turn on the "response received" confirmation text: `Thanks, that helps.`
5. Check the form in a private browser window and on a phone: it must submit without logging in.
6. Copy the public link (not the edit link) and paste it into the long description at `[LINK TO SURVEY]`. Also paste it once more into the page's community or "more information" section.
7. Link the responses to a spreadsheet (Responses tab, "Link to Sheets") so the data can be exported.

Copying responses into `PLAYER_FEEDBACK.md` (one entry per piece of feedback, as the file header asks), for example:

```
## 2026-12-10 survey, Maybe (phone, Safari)
Source: itch.io survey form, response 4. Group: stranger.
"Fun but the stick was too sensitive."
```

- One entry per response that has a comment. Responses with no comment go into a single tally line (`Yes x, Maybe y, No z`) at the top of that day's entries.
- Copy the player's words as written. Do not paraphrase. Do not copy names or emails (none are collected). Mark each entry friend or stranger, since the tally separates them.
- Copy relevant itch.io comments the same way, with `Source: itch.io comment`.
- Whoever tallies (release-manager, owner confirms) writes the Yes percentage into `rollout-plan.md` and `PROGRESS_LOG.md`.

## 7. itch.io page settings checklist

- [ ] Kind of project: HTML. Upload the CI artifact `FlightGame-web` as a `.zip` with `index.html` at the zip root. Tick "This file will be played in the browser".
- [ ] Embed: viewport 960 x 540 (proposed). Tick "Fullscreen button". Leave "Automatically start on page load" off (the Play tap also unlocks browser audio). Leave "Click to launch in fullscreen" off for the first test. Tick "Mobile friendly"; orientation landscape. Leave scrollbars off.
- [ ] Visibility: Draft first, then Restricted (link or password) for the first 10 to 15 players. Public only on the owner's go.
- [ ] Pricing: free / no payments. No donation prompt.
- [ ] Genre: Simulation (alternative: Action).
- [ ] Tags (suggested): flight, airplane, biplane, low-poly, arcade, 3D, relaxing, singleplayer, short, touch-friendly. Add `Playtest` or `Early prototype` wording in the description, not as a hype tag.
- [ ] Classification: Games. Release status: In development (or Prototype). Average session: A few minutes. Languages: English. Inputs: Keyboard, Touchscreen. Accessibility: none claimed.
- [ ] Cover image 630 x 500 (itch.io recommends 315 x 250 minimum, 630 x 500 for sharp display). Use a gameplay shot, not a logo-only image.
- [ ] 3 to 5 screenshots (shot list below). A short GIF is optional, not required.
- [ ] Description: sections 1, 2, 4 and 5 above; survey link twice.
- [ ] Community: comments on (feedback source 2). Leave the discussion board off unless it will be read.
- [ ] No claims about iOS or App Store dates anywhere on the page.

Screenshot shot list. Debug-build output exists only under `FLIGHT_DEBUG` (`--autoplay`, files `<prefix>-NN-<step>.png`; `--crash-test`, files `<prefix>-0.1.png`, `-0.3`, `-1.0`, `-3.0`), set `FLIGHT_PRESET` 2 for High. Names below are the ones the scripts produce; check the actual images before using them:
1. Cover and shot 1: `autoplay-03-cruise.png` (the plane cruising over terrain). Crop to 630 x 500 so the plane and horizon stay in frame. If it looks bare, hand-capture a shot with a ring and the gold gate in view.
2. `autoplay-06-bank_left.png` or `autoplay-08-bank_right.png`: the bank in the air.
3. `autoplay-01-ground_roll.png`: takeoff roll with the HUD.
4. `crash-1.0.png` (made locally, CI does not run it; from `--crash-test` with `FLIGHT_SPEED=40`, `FLIGHT_FUEL=0.5`): crash with debris and smoke.
5. Results screen with medal and stars: no script captures it, so it needs a hand-captured shot (finish a run, then take a screenshot).

Screenshots from the debug build include the HUD with the FPS counter. Crop or mention that it is a debug view only if the owner minds.

## 8. What the owner must decide or do

1. Pick the game name and replace `[GAME NAME]`; confirm the name is free.
2. Create the itch.io account and the draft page; paste sections 1, 2, 4, 5; set the checklist in section 7.
3. Approve or change: 960 x 540 viewport, Low as the browser default, the Yes / Maybe / No survey, the 60% bar and the 14 / 28 day window.
4. Create the form (section 6) and paste its link; confirm it submits without login.
5. Capture or approve the cover and screenshots (section 7); the results-screen shot is manual.
6. Upload the zip from the CI run on the exact `release` head (agents never upload). After upload, open the page once on desktop and once on a real phone before sending any link.
7. Decide who gets the restricted link and keep friend and stranger apart in the tally.
8. Give the explicit go for the public page. Nothing here goes public without it.

Note: the in-game menu title and window title still read "Flight Game"; they must be renamed once `[GAME NAME]` is chosen.
