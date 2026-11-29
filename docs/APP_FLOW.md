> November 29 v0.4.30. Twin Auto Load follows the reported countdown and
> shows a first-rep prompt until the machine reports a rep. Fresh Twin
> workout notifications can return Live to Adjust through the observed
> Auto Load motor transition. Live shows measured cable **Force** on both
> standalone and Twin. It follows incoming samples and sums the two
> channels of each valid Twin packet. The remote requests 50 Hz and uses
> partial screen redraws on Live. [Report and protocol evidence](TWIN_AUTO_AND_LIVE_2026_11_29.md)
>
> November 28 v0.4.29. During standalone Live, an available streamed target
> still takes priority. If the fallback read is confirmed for this connection,
> the remote can ask for new device targets more often. The displayed weight
> still comes from the VOLTRA. See [cadence evidence](LIVE_CADENCE_2026_11_28.md).
>
> November 28 v0.4.28. After the Auto Load hold, large Pull & Stabilize and
> Progressive Loading instructions follow the VOLTRA's confirmed stages.
> Keep Cancel visible and use a countdown only from the device. Live can
> carry the last valid target through short Bluetooth gaps in the same
> loaded workout. Settings offers **Adjust while loaded**, on by default
> for manual dial changes when the VOLTRA's loaded controls are available.
> See [video and protocol evidence](LIVE_GUIDANCE_2026_11_28.md).
>
> November 27 v0.4.27. Opening Updates from Settings checks automatically.
> The current screen offers Back. A newer release adds Install & Update.
> Installing still requires that explicit action. Standalone Live prefers
> fresh B4 target samples and can use an isolated motor-target readback if
> those samples are unavailable. A tap with the cable extended offers
> Load Weight and Cancel when fresh single-device readiness and Direct Load
> safety readbacks allow the existing guided sequence. Current settings that
> block Direct Load get an inline message. See [Grey VOLTRA follow-up](SINGLE_LIVE_2026_11_27.md).
>
> November 27 v0.4.26. An idle linked VOLTRA disconnect returns directly to
> Devices. Live disconnects and confirmed mounting-lock release retain the
> appropriate notice. A Twin selection visits each Bluetooth identity at most
> once, with up to two radio attempts. A verified controller can open the
> pair from its link alone. Twin Live returns to Adjust on confirmed rest
> or after 15 seconds of fresh, continuous reported idle. The idle presentation
> has no effect on reported set boundaries, load or automatic controls.
> See [Twin connection and Live follow-up](TWIN_RECOVERY_2026_11_27.md).
>
> November 27 v0.4.25. Both Drops editors offer Back. Unsupported Twin
> recipes can be edited and saved locally without arming an automatic drop.
> RP selection uses a distinct outline and accent text. Remote Auto Load
> reports its availability without inferring the VOLTRA menu setting.
> Settings includes an opt-in BLE trace attached on Send. See
> [Diagnostic reports](DEBUG_REPORTS.md).
>
> November 26 v0.4.24. An idle exit from Weight Training gets a bounded Twin
> check before closing the connection. A direct Twin load stays on Adjust
> until fresh rep activity. Rest or set end returns to Adjust while loaded.
> The Auto Load refusal wording was superseded by v0.4.25. See
> TWIN_LIFECYCLE_2026_11_26.md.
>
> November 26 v0.4.23. A connected single that joins Twin transitions to its
> verified controller. Keep the live link if it becomes primary. Wait for
> a fresh local idle read before following a verified follower's controller
> address. A confirmed direct Twin load opens Live without waiting for a rep.
> Show received counters and preserve unload. A weight hold shows progress or
> unavailable feedback based on current Auto Load support. See
> TWIN_HANDOFF_LIVE_2026_11_26.md.
>
> Devices shows the selected VOLTRA name while connecting. A known Twin shows
> both names during discovery and handoff; unavailable names use a generic
> label. Names are presentation only and do not appear in the debug log.
>
> v0.4.21 extends the confirmed Auto Load handoff to Twin. The verified
> controller's loaded completion opens Live before the first rep. Calibration
> counts and a reported return to Auto Load armed can keep Live during the
> first-set handoff. Confirmed unload returns to Adjust and the unload/cancel
> control stays available. This is a screen change; it sends no commands.
>
> November 23 v0.4.18 supersedes Stairs' old completed-report trigger: AA82 phase2
> is return START. Wait for fresh matching AA81 return3-to-idle0 and stillness;
> reject a late or moving window and cancel unsent automatic edits if motion or
> context changes before their base write. No catch-up on later reps. This is a
> conservative remote policy, physically unverified at continuous-rep ROM ends.
> See STAIRS_BOUNDARY_2026_11_23.md. v0.4.17 remains unpublished; its changes below
> are included in v0.4.18.
>
> November 23 v0.4.17: request activation status early after acceptance with a
> bounded read-only priority budget, keeping exact positive status mandatory for
> Load/Auto Load. On a single VOLTRA, confirmed Auto Load completion opens Live
> before the first rep; old retained rest/end status cannot immediately bounce
> back to Adjust. Ordinary dial changes have no waiting caption. Actual errors
> and unload remain visible/available. A successful single Auto trigger gets one
> paced status read and stream refresh, matching both reference implementations.
> Its effect on the missing feed still needs physical confirmation; no target or
> telemetry settings are guessed. See
> LOAD_READINESS_2026_11_23.md.
>
> November 22 v0.4.16 supersedes v0.4.15's opening-message order: cache one
> complete GATT characteristic snapshot, establish at least one documented
> response subscription, then send HELLO before optional telemetry setup.
> Support the known command or notify-capable transport response channel; the
> telemetry channel alone is insufficient. Authentication and fresh state/role
> checks remain separate. Preserve a queued real disconnect reason on failed
> discovery. See TWIN_GATT_REVIEW_2026_11_22.md for the ten-repo comparison.
>
> November 22 v0.4.15: Devices periodically refreshes machine-reported Twin
> membership through short read-only sessions while keeping the icons visible.
> A fresh Alone response splits a group; a fresh paired response joins/updates it.
> Manual selection cancels the background session. Start discovery at a currently
> advertising member before an absent remembered primary, then resolve the live
> control route. Keep connection progress on one screen without per-device
> Checking screens.
> Send the protocol hello immediately after locating its write channel, before
> notification descriptor work. See TWIN_DISCOVERY_2026_11_22.md. This does not
> authorize a presumed secondary relay or treat saved roles as control permission.
>
> November 21–22 v0.4.13 supersedes the physical Twin read-only policy below:
> fresh own-matched primary A7 supports the coordinated pair profile. Send settings
> once in per-unit wire values with combined display/steps/reported limits. Use exact
> paired motor commands and Auto status; secondary/unknown routes cannot load.
> Separate retained connection/unload route from fresh edit/load readiness: TTL alone
> must not disconnect the primary or replay intent. Canonical discovery refreshes
> current radio type without changing saved logical identity. See
> TWIN_COMPARISON_2026_11_21.md. Manual loaded base edits require fresh stationary
> readings from both cables and unchanged accessories, with their own capability.
> Paired target resistance, loaded modifier edits and automatic drops remain
> unsupported; no force/base/percentage fallback or load reassertion is introduced.
>
> November 21 v0.4.12: retry host connection timeout once within the previous radio
> budget, using shorter attempts and real terminal evidence. Keep application
> discovery to two endpoints. If a fresh follower points to the failed first
> endpoint, display its actual connection failure and retain Retry; do not replace
> it with unknown-role text. See TWIN_TIMEOUT_2026_11_21.md. Twin controls remain
> unavailable; no additional resistance or automatic-load action is introduced.
>
> November 21 v0.4.11: use the bounded fresh A7 role profile for read-only master
> discovery, hand off immediately from a known follower, and remember only the next
> navigation candidate. Revalidate each endpoint; cached roles never authorize
> controls. A fresh master can open Main read-only with the backend probe retained.
> Replace the unsupported Bluetooth-occupied guess with stage/code and Retry.
> Manual update checks reconnect saved Wi-Fi with a bounded wait before HTTPS;
> disconnected status alone never implies deleted settings. No reset or auto install.
> See TWIN_HANDOFF_2026_11_21.md. Physical Twin commands remain unavailable.
>
> November 21: v0.4.10 is an explicitly diagnostic update for report357833b6.
> Retain Twin identity independently of optional metadata, record sanitized
> rejection details and offer Send debug log after an unresolved connection.
> Physical Twin controls remain unavailable. Earlier publication-hold notes
> describe the incomplete full-control candidate, not a completed Twin fix.
> See TWIN_STATUS_REPORT_2026_11_21.md. Remove "peer" and redundant Twin status
> words from ordinary screens; use known device names only.
>
> November 20 battery follow-up: warn when the remote's valid battery estimate
> reaches 10% or below. Queue the warning throughout Live or a known active set;
> show it after the set on an idle screen. OK acknowledges once for that low
> episode; a known recovery to 15% rearms it. Preserve explicit UNLOAD and block
> underlying gestures while the alert is open. Missing/USB-range readings cannot
> trigger a warning. See REMOTE_BATTERY_2026_11_20.md for the board profile.
>
> November 20 Twin follow-up: paired overlapping named circles are one selection
> with consistent availability across both rings. Save pair navigation metadata
> across restarts, resetting live freshness/readiness. Weight Training shows only
> the paired names at the top: no Twin caption, TOTAL label, extra dial glyph or
> technical host/peer banner. Absolute combined-LB settings use a two-pound grid.
> See TWIN_PRESENTATION_2026_11_20.md. Live uses separate reported target resistance,
> superseding the v0.4.9 runtime-wire source; see LIVE_TARGET_SOURCE_2026_11_20.md.
> The owner subsequently requires actual-master resolution for any pair. Saved
> endpoint/scan order/names cannot choose that role. Keep selection read-only and
> defer training until fresh master or standalone evidence; unknown must not enter
> a follower's settings. Physical master discovery is unresolved and v0.4.10
> remains unpublished until that requirement is met.
>
> November 18 hold/load follow-up: ordinary hold actions use capture-time press
> duration on release, preserving the six-second debug-only gesture. Show no
> debug hint before three seconds, then "Keep holding to send a debug log".
> Report bb697e8f identifies the fresh status-0 load refusal. Explicit load and
> Auto Load accept only fresh catalog-default 0 or previously observed 6, with
> all other readiness requirements unchanged. Live-write eligibility remains
> unchanged. See HOLD_LOAD_2026_11_18.md for scope and evidence limits.
>
> November 16 Wi-Fi follow-up: opening an already configured Wi-Fi screen shows
> the current network, a bounded ping to Google DNS 8.8.8.8 and RESET WI-FI for
> a new connection. A newly completed setup still shows only OK, returning to
> Settings. This supersedes the older rule that every saved connection shows
> only OK. See SETTINGS_RETENTION_2026_11_16.md.
>
> November 16 settings follow-up: retain saved Wi-Fi and remote preferences across
> OTA. Successful Wi-Fi setup has only OK, returning to Settings; do not reopen
> setup or offer Restart setup after success. Check durable saves before OTA and
> protect existing settings from automatic storage formatting. See
> SETTINGS_RETENTION_2026_11_16.md.
>
> November 15 debug follow-up supersedes the manual-disconnect flow: show that
> SEND disconnects Bluetooth and uploads over Wi-Fi, then perform the handoff
> without another question. Preserve immediate overlay unload and show its
> pending/confirmed/error state. See DEBUG_REPORTS.md and DEBUG_FLOW_2026_11_15.md.
>
> November 9 bug follow-up: retain settings across OTA; verify dim/sleep; release
> BLE on returning to Devices; explain connection failures; keep the last 20
> diagnostic events and offer consented submission after a six-second hold.
> Ordinary short holds now act on release so that debug holds cannot first load.
> Physical Twin grouping/control and the reported unrecognized safety state
> remain unresolved: see PROTOCOL_AUDIT_2026_11_09.md and DEBUG_REPORTS.md.
>
> November 9: check GitHub firmware releases at power-on over saved Wi-Fi and
> through Settings -> Updates. Show an explicit install prompt; never install
> merely from a startup check. Download and restart only while disconnected from
> VOLTRA, preserving settings and never restoring load intent. See FIRMWARE_UPDATES.md.
>
> November 2 later Wi-Fi feedback supersedes the PIN flow: Settings -> Wi-Fi
> immediately opens the temporary hotspot and instructions. No hotspot password
> or page PIN. The phone shows a network dropdown, Refresh, and a separate
> hidden-network entry option; only the chosen home network's password is needed.
> The browser cannot transfer saved phone Wi-Fi credentials to the remote.
>
> November 2 Wi-Fi follow-up: replace the long temporary hotspot password with
> an open setup AP and a four-digit page PIN (WPA2 cannot use four characters).
> The remote labels both steps. Phone setup must accept IPv4 clients reported
> as IPv4-mapped IPv6 sockets; serve HTML for the page, including readable
> errors. See [portal repair](WIFI_PORTAL_2026_11_02.md).
>
> October 31 later follow-up: after a real dropset ends, unload and restore its
> original starting base (50 -> 20 ends unloaded at 50). Never reload. Restore
> only after confirmed unload, within the current connection/unit/limits, and
> never from a weight-induced statistics segment close. User clarified that
> only the rest-alert duration needs persistence, not elapsed rest time; retain
> remote-wide storage and use 5 s dial steps. Wi-Fi phone setup is now requested.
> Loaded Magic/EO amount edits may use verified loaded register paths; curve
> and unit switches still require unload under current protocol evidence.
> See [follow-up implementation](TRAINING_WIFI_2026_10_31.md).
>
> October 31 RP follow-up: show a vertical draining pause bar on Live only,
> after at least 250 ms of a qualifying hold. It uses the actual RP hold window,
> including that first 250 ms, and disappears on movement, invalid telemetry,
> trigger or exhaustion. Read Auto Unload holding time without changing it;
> cap RP hold at its positive delay minus one second, retaining 1..9 s when
> unavailable/off. Auto Unload at 1 s leaves RP unavailable. Presets and an
> already-armed recipe must respect the same limit. See
> [implementation and evidence](RP_COUNTDOWN_2026_10_31.md).
>
> October 31 follow-up: Auto Load must preserve the selected dropset recipe.
> During its countdown the tile retains the recipe, with amber values while
> execution is unavailable; this is not OFF. Completed Auto Load can execute
> drops through the same guarded base-only path as ordinary loaded training.
> Ordinary control taps allow 5% of the short display side in finger drift;
> device/preset pickers retain their stricter 2.5% swipe cancellation threshold.
>
> October 24 feedback supersedes conflicting behavior below:
> - Group device weight-change segments into one dropset, but finish it on an
>   actual device between-set rest as well as unload. The next moving set gets
>   a new logical set and rep total; RP quota resets only at that real boundary.
> - RP sends a base-only target when its continuous hold qualifies, without the
>   rotary coalescing delay. Magic/EO configuration stays unchanged. Confirmed
>   target changes get a visible cue; target readback is not proof that cable
>   force has already changed during an unfinished rep.
> - A brief RP motion-stream gap resets the hold and requires fresh movement
>   before a new full hold can trigger. A loss beyond two seconds stops RP.
> - Live always shows the machine-confirmed selected base weight, including
>   during reps. Do not substitute measured cable tension. Raw force remains
>   available internally for motion/hold logic.
> - Respect the profile's base minimum for rotary edits, Stairs, RP and previews.
>   Black clamps requests below 5 LB to 5. End descending drops at that floor
>   with a MIN label, without another write or a confirmation error. This
>   supersedes the earlier one-tick base floor; modifier minima remain 1/1%.
> - Drops must distinguish an observed new set from a broken rep sequence even
>   when the device remains loaded between sets. After a confirmed close/rest,
>   a fresh moving zero-rep report for a different set establishes its baseline;
>   completed-rep reports still trigger changes, with no catch-up or replay.
>   A weight change can itself close a device statistics set. Track the next
>   observed start while that change is pending; require confirmation before
>   the next completed rep triggers another drop. RP's drop quota persists
>   across weight-induced set IDs until genuine rest, unload or explicit rearming.
> - Once a rotary stroke accelerates, retain 5/10-unit grid values through its
>   slowdown. A 300 ms pause, reversal or new touch selection restores fine
>   1 LB / 0.5 KG / 1% steps. Device limit clamps can end off the coarse grid.
> - The user confirmed first-rep tracking and post-set counts after restoring
>   the default Weight Training telemetry subscription. Prefer a published
>   elapsed rest value; if unavailable, the user now authorizes a remote clock
>   anchored to the machine's confirmed set-close event. Never start it from a
>   load/unload tap. Keep the local clock separate from machine-confirmed state.
> - The latest follow-up requires % / machine-unit editing and real local
>   dropsets. See [unit and dropset implementation](DROPSETS_UNITS_2026_10_24.md)
>   for shared-unit behavior, source evidence, loaded-write guards and pending
>   physical verification. The older preview-only notes below are historical.
> - On accepted connection, open Weight Training automatically from confirmed
>   idle/unloaded state, once; wait for mode readback. Never load resistance.
> - Show Twin information only for a detected pair. Missing status alone is not
>   evidence of Twin; retain internal safety guards without the spurious banner.
> - Coalesce physical settings until rotary input pauses for 100 ms. Show local
>   requested weight immediately with a pending label; confirmation stays separate.
> - Magic and EO writes are independent. Send only changed fields, with reductions
>   before increases when applying a combined-limit adjustment or preset.
> - Disabling Magic/EO retains its last confirmed positive amount as a local
>   editor default, independently per device. Reopening the editor recalls that
>   amount within current limits; it does not reactivate the modifier by itself.
> - Later October 24 feedback confirms modifier recall works. Rotary acceleration
>   should ramp gradually and faster changes should land on round 5/10 values.
>   Keep the dropset tile/editor visible when execution is unavailable; saved
>   local recipes must remain disabled until the device supports execution.
>   Mountain is available on Black and must use its separate confirmed selector.
> - Synthetic Yellow/Pink have explicit Overdrive limits of 250 LB each and
>   500 LB combined (113 / 226 KG). Do not assign 250 LB to all real 2.x devices.
>
> October 18 testing priority: finish the single available VOLTRA first. The user
> has other units but explicitly deferred real Twin work until later. Keep unknown
> or active physical Twin states blocked; this does not change simulator limits.
> Base selection now stops at one display tick (1 LB / 0.5 KG), superseding the
> older zero-selection text below. Loading has its own device readiness minimum.
>
> October 18 clarification: Auto Load **enabled in settings** is distinct from
> Auto Load **armed by the explicit long press**. Enabling that preference must
> not block ordinary unloaded weight adjustment. Leave its configuration alone;
> determine active/armed state from the machine's current reports.
>
> October 17 Normal-mode request supersedes the earlier offline-only milestone:
> boot Normal, hide Simulator behind rotary press + three left clicks, auto-connect
> one discovered VOLTRA, retain remembered devices, hold/confirm to forget, and
> continue discovery while disconnected. All real Weight Training functionality
> is requested; its incomplete implementation and protocol blockers are recorded
> in [Normal mode status](NORMAL_MODE_2026_10_17.md). Existing load-safety invariants
> and the prohibition on autonomous physical motor testing still apply.
>
> October 17 feedback supersedes conflicting rules below: see
> [all sixteen fixes](UI_FIXES_2026_10_17.md) and [unit/limit policy](WEIGHT_LIMITS.md).
> Devices support arrows, swipe and rotary paging. Off modifier tiles open their
> editors; active tiles disable on tap, hold edits. Save returns to Main.
> Magic/EO amount taps apply/return without a Back button. Weight uses 1 LB or
> 0.5 KG steps, with speed-dependent acceleration. 2.x Twin is 460 LB, with
> reported effective limits preferred over firmware and native-unit fallbacks.
>
> October 11 follow-up supersedes older interactions below: mode/unit
> selection is touch-only, rotary always edits the main amount, and percent/absolute
> toggles convert with nearest-integer rounding and remember unit-only roundtrips.
> Main load stays on setup until confirmed rep-start telemetry. Presets are global,
> convert absolute units, and require an OK notice for firmware incompatibility.
> Stairs supports signed steps, zero at the top, no central circle, and keeps an
> Apply button per the user's final clarification (center tap also applies).

> Follow-up: tapping the large Magic/EO value returns to setup; its outer scale
> selects amount editing. X controls are removed. Exact preset modifiers replace
> current settings, lowering base only as needed (explicitly approved by user).
> See UI_IMPLEMENTATION_2026_10_11.md for current maximum-feedback behavior.

> October 11 presentation extension: see [implementation status](UI_IMPLEMENTATION_2026_10_11.md)
> and [supplied revision](UI_REVISION_2026_10_11.md). Limits, safety, dropset
> calculations remain authoritative. The user explicitly approved the new
> selectable modifier units and immediate editing on October 11, superseding
> the older unit/Apply rules below.

# Revised application flow — September 7, 2026

This records the user's later five-screen specification. It supersedes the
single-screen foundation UI. Initial physical-board validation and offline-only
restrictions remain in place. Auto Load's explicit trigger is now authorized;
editing Auto Load/Unload configuration is still outside this app.

## 1. Devices

- Start here without connecting or loading automatically.
- Discover available VOLTRAs; remember the last four successful connections
  across launches. Keep their names/opaque IDs, not resistance or load intent.
- Show online devices bright and remembered offline devices dim. Offline taps
  do nothing; online taps connect and open the weight screen.
- Refresh availability every five seconds. Rotary rotation and press do nothing.
- Show four circular tiles per page, with touch arrows for additional discoveries;
  discovering a device does not evict a saved connection. Online tiles glow cyan;
  offline tiles, their link icons and status badges are dim.

## 2. Weight

- Connected name above the main number; tap the name to return to Devices.
- Show confirmed Twin status, using reported combined limits with no doubling
  or duplicated commands. Unknown Twin state blocks loading.
- Rotary adjusts weight from zero to the reported maximum. The colored outer
  arc under the markers shows the reported selection.
- A short tap toggles load/unload. A 650 ms hold requests existing Auto Load
  once; releasing a long press must not also send a short-tap load.
- Loaded weight is bright; unloaded weight is dark. Zero can be selected, but
  loading requires at least one display unit in this simulator. Unload before
  selecting zero; a loaded device never silently becomes zero resistance.
- Show device-returned values, even when a requested value is not applied.
  No retries, automatic correction, reconciliation writes or force loading.
- Below the weight: Magic, EO, and a stairs/dropset icon. A short tap toggles
  each saved setting. A long press opens its editor. This detailed gesture rule
  takes precedence over the earlier sentence saying a push opens the editor.
- Magic shows IC/C/MTN, with the selected active mode bright and others dim,
  its value and an arc. It can be off. Unsupported modes cannot be selected.
- EO shows its value and arc and is dim when off. It works alongside Magic.
- Dropsets show Stairs and its negative weight, or RP and drops/%/hold seconds.
  All displays reflect actual modifier reports or active local dropset settings.

## 3. Magic

- Shared circular editor: rotary changes the central value and colored arc.
- IC, C and MTN selectors transfer the same value between supported modes.
- Device selects percentage vs absolute units; the remote has no toggle for it.
- Percentage ceiling 300%, further restricted by the combined weight envelope.
- Absolute limits account for base + active magic + active eccentric weight.
- Apply & Back sends the setting and enables it; main-screen activation waits
  for a report. No report means no invented activation.

## 4. Eccentric overload

Same editor, unit policy, envelope constraints and Apply & Back behavior as
Magic, without the IC/C/MTN selector.

## 5. Dropsets

- Select Stairs or Rest Pause; switching keeps each mode's draft settings.
- Stairs: zero or negative integer weight, default -2 in the displayed unit.
  Subtract it after each distinct completed-rep report. Example 30,28,26...
  Clamp reductions to one; never use dropsets to command zero.
- RP: defaults two drops (three sets), 50% reduction and one-second hold.
  Drops are 0–9; percentage 0–80; hold 1–9 seconds. Single-digit ceilings follow
  the requested single-digit fields. Zero drops or 0% produce no reduction.
- Tap the RP field to assign the rotary dial to it. The center shows that value.
- All three mandatory RP settings stay visible and active together (e.g. Drops
  2, Drop % 50%, Hold 1s). An outlined field indicates rotary editing focus;
  the other fields are not disabled or deselected.
- The supplied visual mockup places these values in three large circular dials
  across the center. The outer tick scale and caption follow the editing focus.
- Require movement before a qualifying stationary hold. One uninterrupted hold
  produces one drop, not repeated drops. Movement rearms the next set.
- RP reductions compound from the last reported weight, rounded down to one
  display-unit step, with a floor of one.
- Dropsets run in the controller, independent of which editor is visible.
- Stop reductions after disconnect/device switching, stale/invalid telemetry,
  rep counter resets/gaps, or an unconfirmed reduction. Never catch up missed
  reps, replay a drop, retry, or reapply a requested weight.
- Returning to Devices disarms local dropsets; saved parameter values remain
  available during the current process. No dropset intent survives app restart.

## Limits and implementation choices

All display values use integer steps in the device-reported LB or KG unit.
The initial -2 step is consequently -2 LB or -2 KG. No unit selector is exposed.
The envelope uses base * (1 + active percentage modifiers / 100), or base plus
active absolute modifiers. Limits round down, never up. Increasing base weight
trims active EO first, then Magic, before capping base at the device maximum,
as required by the original brief's maximum-weight test case.

Modifier changes are sent while unloaded. Weight changes while loaded and
remote dropsets require an explicit device capability. Unknown capability means
unavailable; the mock is the only implementation that currently supplies it.
Encoder press remains an unload/load shortcut outside Devices; a small weight
status target provides unload/cancel on editor screens.

## Evidence boundary

November20 owner request supersedes the earlier base-only Live rule: Live now
uses fresh device-reported whole-pound runtime wire load, with selected BASE
separate and no calculated overload fallback. Missing/stale readings show --.
Twin setting readbacks and topology are independently valid even when motor state
is unsupported. See [implementation and physical limits](TWIN_LIVE_READBACK_2026_11_20.md).

November 18 follow-up: the owner confirms Auto Load works on the machine and
requests clearer hold/armed feedback. Weight touch now uses a 300 ms tap boundary
and a 2000 ms Auto Load hold, with progress appearing after 300 ms; an intermediate
release cancels. Release at completion sends the one-shot trigger. Other ordinary
holds remain 650 ms and six-second debug still suppresses earlier control actions.
This replaces the weight-specific 650 ms rule above. See
[Auto Load feedback](AUTO_LOAD_FEEDBACK_2026_11_18.md) for references and state scope.

The user's five supplied visual mockups guide the native LVGL presentation:
cyan rings and active ticks, white active numbers, dark inactive numbers,
pink EO accents, circular device/mode selectors, and outlined Apply buttons.
Scale endpoints and midpoint are computed from the current reported limit;
the illustrative 230/300 maxima in artwork are not hard-coded capabilities.
Remote battery comes through HardwarePlatform. Desktop explicitly simulates
75% and labels the footer SIM; hardware without a reading shows unknown.

CONFIRMED (official UI documentation): long press on the weight activates Auto
Load; the existing device behavior uses a stable cable hold.
[Beyond Power reference](https://help.beyond-power.com/en/articles/14167829-advanced-mode-quick-reference).

CONFIRMED (this source only): desktop scenarios implement all five screens and
synthetic capabilities, modifier reports, rep/hold telemetry and Auto Load.
The new TrainingReport adapter is not a physical protocol decoder.

UNVERIFIED on hardware: IC selector/value mapping and width, Auto Load trigger/response mapping, MTN wire semantics,
device-selected percentage representation, combined envelope and Twin routing,
rep/hold detection thresholds and safe live weight changes. No BLE resistance
commands or physical motor tests have been added.

The [September 20 SDK review](SDK_REVIEW_2026_09_20.md) reinforces that the
upstream heartbeat contains per-rep means, not a live stationary-cable signal.
Physical RP requires a verified live motion source; the simulator's explicit
hold/movement events do not establish that mapping.
