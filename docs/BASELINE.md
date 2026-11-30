# Foundation baseline

## November 30 v0.4.32 Twin Live and Stairs

- Twin Live holds the last measured return through fresh same-rep idle
  observations. Active force continues to update. The verified device rest
  or unload ends the Live readout.
- Twin Stairs accepts the first fully verified native endpoint after an
  uninitialized counter and allows fresh motion to resume after confirmed
  readback. One step per eligible rep. Main shows **Stairs paused** with
  the reason and counters in debug reports.
  [Source comparison and evidence](TWIN_LIVE_AND_STAIRS_2026_11_30.md)
- Release 462784283 is latest. The public manifest and image match the
  reviewed tag. Timing and resistance on the physical pair remain open.
  [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.32)

## November 29 v0.4.31 Live rest and dropsets

- Live uses a short unit label and clears at confirmed standalone cable home
  or reported Twin rest. Earlier Twin cable park remains unverified.
- Stairs waits for a settled return within the same rep. A verified normally
  loaded Twin can reduce its combined weight once after both cables settle.
  Post-Auto Twin Stairs remains gated. Rest-Pause uses the same received
  motion samples for hold progress and the drop trigger.
- Debug reports expose the final connection result and last drop outcome near
  the top. The intermittently hidden Twin controller remains open.
  [Report and protocol evidence](DROPS_AND_LIVE_REST_2026_11_29.md)
- Release 462725650 is latest. The public OTA manifest and image match the
  reviewed tag. Physical dropset timing and resistance remain unverified.
  [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.31)

## November 29 v0.4.30 Live measured force and Twin Auto Load

- Live uses measured cable force in standalone and Twin. Twin adds two valid
  channels of the same packet. The remote requests 50 Hz telemetry and Live
  uses partial redraws for changed measurements.
- Twin Auto Load shows the received countdown and a first-rep prompt. The
  observed post-Auto transition keeps verified workout presentation available
  through rest and unload. [Report and protocol evidence](TWIN_AUTO_AND_LIVE_2026_11_29.md)
- Published release 462692512 as latest. The public manifest and image match
  the reviewed release. Actual physical cadence and Twin Auto Load timing
  remain unverified. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.30)

## November 28 v0.4.29 standalone Live cadence

- A confirmed standalone motor-target fallback can read every 180 ms when
  the link is available. In a matched replay, median sample spacing fell
  from 360 to 180 ms. The native display comparison remains unverified.
  [Video and cadence evidence](LIVE_CADENCE_2026_11_28.md)
- Published release 461254127 as latest. The public manifest and image match
  the reviewed build. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.29)

## November 28 v0.4.28 Auto Load guidance, Live continuity and loaded dial

- Auto Load keeps the hold ring and adds larger instructions after release,
  following the reported Pull & Stabilize and Progressive Loading stages.
  The reported countdown and Cancel are visible on the remote.
- Standalone Live preserves the exact last device target across a short gap
  in the same reported phase. **Adjust while loaded** is on by default and
  allows eligible manual base-only dial turns. [Video and protocol evidence](LIVE_GUIDANCE_2026_11_28.md)
- Release 461222807 was published as latest. Its update feed and normal
  image match the reviewed firmware. White's loaded adjustment, physical
  Live matching and the Twin Live target source remain hardware checks.
  [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.28)

## November 27 v0.4.27 Updates, standalone Live and Direct Load

- Settings opens Updates and checks the feed automatically. An available
  release adds the explicit Install & Update action.
- Grey report `98abc5dd` contained rep telemetry without B4. Standalone
  Live now has an isolated motor-target readback path. Stairs preserves the
  return candidate when a transition frame still carries the preceding count.
  [Protocol and report evidence](SINGLE_LIVE_2026_11_27.md)
- An eligible standalone with its cable extended can offer Load Weight and
  Cancel. Confirmation is consumed after current BLE readback and uses the
  existing guided Safety Check sequence. Blocked settings show inline.
- Release 461135346 and the public update feed passed verification. Grey's
  live target response, physical Stairs timing and the new confirmation flow
  remain hardware checks. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.27)

## November 27 v0.4.26 Twin recovery and Live

- The phone video opens the pair from one visible device. The failed remote
  reports reached a follower and then timed out attempting its controller.
  Connection attempts are bounded to two per identity and the verified
  controller can keep its link. [Evidence](TWIN_RECOVERY_2026_11_27.md)
- Idle loss returns to Devices. Live loss and a confirmed mounting-lock
  release retain notices. Fresh Twin idle telemetry can return Live to
  Adjust after 15 seconds without changing the loaded state.
- Release 461114157 passed package review and the public feed matched the
  reviewed image. Physical connection recovery and the exact combined Live
  target remain open. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.26)

## November 27 v0.4.25 Twin Drops and BLE trace

- Both Drops editors have Back. Twin Save keeps a disabled recipe locally,
  and the RP selection uses a distinct outline and matching text.
- The Auto Load refusal describes the remote's availability. A fresh,
  verified device state is still required for an explicit trigger.
- Settings can capture bounded BLE telemetry on demand and include it in
  a debug log. Report `00886881` has neither the single VOLTRA target stream
  nor a verified combined target. [Protocol evidence](TWIN_LIFECYCLE_2026_11_26.md)
- Public release 460032338 passed validation and the latest update feed matches
  the reviewed image. Physical verification and exact Twin live weight remain
  open. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.25)

## November 26 v0.4.24 Twin workout recovery and rep timing

- Report `00886881` and the photo match the v0.4.23 idle workout-exit
  teardown. A brief read-only check can keep the newly verified primary or
  hand off from the idle follower. The regular-load Live screen now follows
  actual rep start and returns at reported rest. See
  [source and report evidence](TWIN_LIFECYCLE_2026_11_26.md).
- Reported disabled Auto Load settings get a specific message. The verified
  rep stream still has no validated combined target. Bounded diagnostics can
  record candidate observations without making them control or display data.
- Application, protocol, LVGL and public builds pass. Tagged images match the
  reviewed PR. Release 460010579 published as latest, and public delivery
  matches checked images. Physical behavior and the combined Live weight are
  unverified. [Validation](TESTING.md) · [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.24)

## November 26 v0.4.23 Twin handoff and Live

- Report `24b52042` on v0.4.22 shows the earlier connection-ended message,
  successful direct Twin load and unload, no Twin stream in that brief
  connection and Auto Load enable and Safety Check reports both off.
- Adopt a newly confirmed controller in place or recover the reported controller
  from a fresh idle follower. Discard old input and pending settings. Confirmed
  direct Twin loading opens Live and requests the stream promptly. See
  [the evidence and scope](TWIN_HANDOFF_LIVE_2026_11_26.md).
- Mock application, protocol and UI checks passed. Both public firmware builds
  and reviewed packages passed. The tagged images match the reviewed source
  build and the remote update feed was verified. See [validation](TESTING.md).
- Published v0.4.23 as latest. Physical handoff and stream reception remain
  unverified, and combined live target weight still needs device evidence.
  [Release](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.23)

## November 23 Stairs boundary follow-up v0.4.18

- Owner reports Stairs changing weight midrep after Auto Load. Already-pinned
  SDK79f6c55 calls the AA82 event return START; the old source incorrectly used
  it as completion. Actual protocol/application MOCK baselines reproduce the
  early request and a queued edit surviving resumed movement.
- Qualify the reported return counter with fresh matching AA81 return-to-idle
  and stillness. Require its current window in Stairs and keep a backend motion
  guard until the base write is issued. No catch-up, retry or motor reassertion.
  See STAIRS_BOUNDARY_2026_11_23.md for the conservative policy and limitations.
- v0.4.17 PR/tag/artifact/draft checks pass, but publication is held. Tag run
  45261755158/artifact14860886764 matches reviewed PR images exactly; draft
  455975057 remains unpublished. All its changes are included in v0.4.18.
- PASS actual protocol MOCK53/210 and application12/120, combined activation
  15/13,436 plus31 prior regressions, refresh22/121 and captured target4/72.
  Fresh LVGL matrices Single51/795 and quiet-dial57/306 pass at360/466/480.
  Core/packet-inspector and diff checks pass. See TESTING.md for scoped receipts.
- Physical ROM agreement, continuous-rep endpoint availability and Auto Load
  target-feed recovery remain UNVERIFIED.
- CONFIRMED current PR CI45265879282 at6603e4d5 and artifact14862881979 pass
  public Normal/isolated Simulator/core/package and full package/symbol review.
  Merge d1fa73b3 has the exact reviewed tree. Tag CI45266887723/artifact14863162889
  passes and both images exactly match the reviewed PR. Four assets/notes pass.
- Published [v0.4.18](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.18)
  as latest ordinary release at2026-11-23T21:17:16Z. The bare public latest
  manifest and pinned Normal download pass identity/size/SHA-256 and exact tag
  comparison. v0.4.17 remains an unpublished draft. No physical operation.

## November 23 load readiness and Auto Load presentation v0.4.17

- Owner confirms a primary connection and working Twin weight edits on v0.4.16.
  Report7fff983a records a refused Load/Auto action before activation was known;
  activation was positive by submission. See LOAD_READINESS_2026_11_23.md.
- Prioritize bounded read-only activation discovery while preserving exact
  same-session authorization, no replay and immediate explicit unload.
- Single Auto completion opens Live before first rep; consume that transition
  once and distinguish retained previous-set rest/end from a new boundary.
  Quiet ordinary dial waits while retaining real errors and drop feedback.
- Both Steven and Dylan Android follow standalone Auto with a status read and
  AA13 01 stream refresh. Restore that missing bounded follow-up; preserve mask,
  rate and Twin refresh behavior. The sequence omission is reproduced offline;
  its effect on the owner's feed still needs physical confirmation.
- PASS actual-session offline MOCK:15 scenarios/13,436 assertions plus31 existing
  regressions. Synthetic starvation differential:0 activation reads before,
  3 after, zero motor/Auto writes. PASS combined actual LVGL matrices:51 Auto
  scenes/795 assertions and57 quiet-dial cases/306 checks at360/466/480. Existing
  core/packet-inspector and diff checks pass. See TESTING.md for receipts.
- PASS source-backed standalone refresh MOCK matrix:22 scenarios/121 assertions;
  one trigger, ordered status/refresh at200/520 ms under100/260 ms cadence, zero
  motor-setting writes. All activation and31 prior regressions pass combined source.
- Owner clarifies normal tap-load Live weight works; missing weight is specific
  to Auto Load. No single-unit failing Live report yet. Stream recovery and
  physical effect of these changes remain UNVERIFIED.

## November 22 response-channel setup v0.4.16

- Latest1cb1cbf1 confirms v0.4.15 reaches a usable link and HELLO but fails before
  the first response subscription completes. Its generic text/None stage does not
  distinguish missing properties from a disconnect during blocking discovery.
- Rechecked current public heads and connection code across ten implementations,
  plus official captured CCCD/frame order and exact HELLO bytes. See
  TWIN_GATT_REVIEW_2026_11_22.md for pinned sources and evidence limits.
- Correct repeated characteristic scans with one cached snapshot; subscribe a
  supported response path before HELLO, require successful55ca/a010 response
  registration and retain independent protocol/state/role authorization. Optional
  telemetry cannot satisfy the response requirement. Preserve real queued errors.
- Physical recovery and the official app's actual paired route remain unverified.
- PASS native-adapter/mock-SDK16/126 with ASan/UBSan, actual-controller/session
  20/1301 plus31 existing regressions, and unchanged LVGL72/1566 at three sizes.
  Independent HELLO bytes match Steven and official capture for identical inputs.
- CONFIRMED CI45078070078 at95cc2de7 builds both public images, core and package.
  Artifact14776605308 passes descriptors/manifest/USB/hash/map, backend isolation
  and strong NVS/rollback hooks. Merge02aa967 has the exact reviewed tree.
- CONFIRMED tag CI45078626045 at02aa967 passes; both images exactly match the
  reviewed PR and all four assets/notes pass inspection. Published
  [v0.4.16](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.16)
  as latest ordinary release at22:41:28UTC. After a stale latest redirect was
  revalidated, the bare public latest manifest and pinned Normal image pass
  identity/length/SHA-256 and exact tag comparison. Physical recovery unverified.

## November 22 device-screen Twin refresh v0.4.15

- Owner reports Beyond+ sees Red alone, discovers Black's existing relationship
  after selection and works in Twin. Latest 27aee9ac on v0.4.14 shows first-member
  code 13 then second-member usable link terminated with 531 before acceptance.
  See TWIN_DISCOVERY_2026_11_22.md for exact evidence and limits.
- Start read-only discovery at an advertising pair member, refresh topology on
  idle Devices, keep tiles visible and revalidate controls only after explicit
  selection. Fresh Alone detaches; stale/failed probes never assert unpaired.
- Send one protocol hello before notification setup with targeted GATT lookup,
  fresh bootstrap timing and failure cleanup. Continue discovery on failed
  selection; use generic Connecting text and bounded service-filtered callbacks.
- PASS independent source review, core/inspector and 11/111 early-hello plus 31
  existing PhysicalSession offline MOCK cases. Physical authentication and the
  app's actual current Red-to-pair control route remain unverified.
- PASS actual LVGL/application matrix: 72 cases / 1566 assertions across
  360/466/480, including async scan completion and actual Retry after changed
  visibility. Zero resistance intents or Wi-Fi/GAP overlaps in these mock cases.
- CONFIRMED CI45071575628 at31ab87dc builds both public images, core and package.
  Artifact14772873798 passes descriptor/manifest/USB/hash/map, backend isolation
  and strong NVS/rollback-hook checks. Merge fcf39ba has the exact reviewed tree.
- CONFIRMED tag CI45072079593 at fcf39ba passes; both images exactly match the
  reviewed PR and all four assets/notes pass inspection. Published
  [v0.4.15](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.15)
  as latest ordinary release at 21:31:21 UTC. Public latest manifest and pinned
  Normal image pass identity/length/SHA-256 and exact tag comparison. Physical
  authentication recovery and the current Red-to-pair route remain unverified.

## November 22 v0.4.14 physical follow-up: primary still times out

- CONFIRMED latest report fc71b3c6, received 19:24:21 UTC on v0.4.14, retains
  the same first-candidate pre-authentication Radio/code 13 timeout, two attempts,
  9519 ms radio elapsed. The Wi-Fi ordering correction did not resolve it.
- Second candidate connects as secondary and reports the first endpoint as its
  partner. No wrong-MAC/byte-order/connection-flag defect was established.
  See TWIN_CONNECTION_REPORT_2026_11_22.md for exact evidence and visibility limits.
- Source comparison supplies a verified connection-before-pairing flow and only
  best-effort cold reconnection. No additional product change/release is justified
  as a timeout repair. Fresh official-app access to the same already-paired primary
  is still needed to distinguish endpoint availability from remote interoperability.

## November 22 Wi-Fi/Bluetooth handoff v0.4.14

- CONFIRMED report b47444b1 on v0.4.13: first candidate times out before usable
  link/discovery/authentication, final host code 13 after two attempts; the second
  connects as a fresh secondary. No evidence another app is using Bluetooth.
  See TWIN_CONNECTION_REPORT_2026_11_22.md for exact attribution and source limits.
- CONFIRMED source defect: queued GAP started before the same frame paused Wi-Fi.
  Pause first and sample time after synchronous shutdown; retain the immediate
  idle-frame Wi-Fi/report/update handoff. No timeout increase or Twin protocol change.
- PASS independent offline MOCK differential checks: 8 scenarios / 83 assertions,
  including manual, actual Retry, automatic selection and a 37 ms shutdown clock.
  Pending explicit unload, first idle report handoff and saved-Wi-Fi update checks
  pass. Existing update previews are identical in 39 size/scene combinations.
- Physical effect on the reported primary timeout remains UNVERIFIED. No physical
  connection, motor operation or settings reset was performed.
- CONFIRMED CI45058145716 at 0aa1fe4 builds Normal/isolated Simulator, core and
  release package. Artifact14767984048 passes archive/image/manifest/USB/hash/map,
  backend isolation and strong NVS/rollback-hook checks. Merge aa223a5 has the
  exact reviewed tree.
- CONFIRMED tag CI45058676409 at aa223a5 passes; both images exactly match the
  reviewed PR and all four assets/notes pass inspection. Published
  [v0.4.14](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.14)
  as latest ordinary release on November 22 at 19:09:48 UTC. Public latest
  manifest and pinned Normal image pass identity/length/SHA-256 and exact tag
  comparison. Physical installation and connection recovery remain unverified.

## November 21–22 native Twin comparison v0.4.13

- Compared current native repos, their histories/captures and official Cortex.
  Found definite stale radio-type routing and TTL-triggered primary disconnect
  defects, plus blanket standalone-only control gates and incorrect paired wire
  setting/motor semantics. See TWIN_COMPARISON_2026_11_21.md for pinned evidence.
- Implement a fresh primary A7 control profile with per-unit setting commands,
  current reported envelope, native display conversion, exact paired load/unload/
  Auto states, stale-data unload retention and strict paired motion/count decoding.
  Secondary/unknown routes and unknown motor load remain blocked. No independent
  secondary safety query, arbitrary mask, duplicate command or fixed max is invented.
- Source-backed manual loaded base edits have a separate both-channel stationary
  capability and no motor reassertion. Paired Live target, loaded modifier edits
  and automatic drops remain unsupported. Physical compatibility is unverified;
  no motor operation.
- PASS independent source review,31 actual-PhysicalSession offline MOCK scenarios,
  real capture/scoped conversion checks, app/canonical route checks and three-size
  LVGL matrix plus final recovery/feedback checks. These do not prove physical
  compatibility; exact scopes/receipts are in TESTING.md.
- CONFIRMED CI44965504418 at fd2ad585 builds both public images, core and package.
  Artifact14730718768 passes all descriptor/manifest/USB/hash/partition, backend
  isolation and strong NVS/rollback checks. Merge127c8fb has the reviewed tree.
- CONFIRMED publication: tag CI44965962167 passes at127c8fb; both images exactly
  match the reviewed PR, and all four assets/release notes pass verification.
  [v0.4.13](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.13)
  is latest ordinary release, published November22 at00:23:59UTC. Public latest
  manifest and pinned image pass identity/length/SHA-256 and exact tag comparison.
  No physical installation or motor operation was performed; compatibility and
  remaining paired target/automatic-feature limitations are explicit above.

## November 21 connection timeout v0.4.12

- CONFIRMED report58926a2a is installed v0.4.11: first endpoint connection times out
  before protocol after10.14s(code13); second accepts fresh Follower after2.94s.
  Follower recognition works. Generic role text hides the original timeout.
- Pinned NimBLE code13 is terminal host timeout, not proof another app holds the
  unit. Retry this failure within the previous radio budget, preserve terminal
  handoff barriers and keep one retry layer/two application endpoints. Surface
  the actual prior failure and compact duplicated diagnostics.
- See TWIN_TIMEOUT_2026_11_21.md. Physical recovery remains unverified and Twin
  resistance controls remain unavailable.
- PASS independent source review, existing core/inspector and real LVGL at
  360/466/480: exact report sequence preserves typed timeout, two automatic
  candidates only, explicit Retry opens Master read-only with probe1 and zero
  control calls, and fresh contradictions win including at the global deadline.
- CONFIRMED CI44960382285 at e1de93d builds both public firmware images, core and
  package. Artifact14729287754 passes descriptor/manifest/USB/partition/hash,
  backend isolation and strong NVS/rollback checks. Hashes are in TESTING.md.
  Merge4365182 has the exact checked tree.
- CONFIRMED publication: tag CI44960798145 passes at4365182; both images exactly
  match the reviewed PR build and all four assets/notes pass verification.
  [v0.4.12](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.12)
  is published as latest at23:20:17UTC on November21. Public latest manifest and
  pinned image pass identity/length/SHA-256 and match the tag. No physical
  installation or radio/motor operation was performed; Twin controls remain blocked.

## November 21 connection handoff v0.4.11

- CONFIRMED report2ab11a8e: the first endpoint connects and returns own-matched
  marker1/raw0x22; the next never opens a session. The generic occupied-Bluetooth
  claim had no evidence. Unknown role caused a six-second wait on the first member.
- Added bounded INFERRED read-only0x12/0x22 role routing, fresh reciprocal master
  verification, persisted navigation candidate only and read-only Main with the
  backend probe retained. Every physical Twin command remains blocked.
- BLE client reuse now requires terminal callback evidence, drained events and
  cleared handle/GAP. Neutral stage/code failures and explicit Retry replace the
  occupied-device guess. No physical operation; hardware behavior unverified.
- Existing core/inspector and real LVGL360/466/480 pointer checks pass, including
  zero control calls from read-only inputs. See TWIN_HANDOFF_2026_11_21.md.
  Wi-Fi previews pass pending/checking/failure/cancel/duplicate/scan-wait and fast
  completion paths, with no extra joins/checks, setup calls or installs.
- The v0.4.10 update did not change Wi-Fi storage/networking. The offline Updates
  message tested connection only, even while the saved profile was reconnecting.
  Manual Check now retries that profile before checking GitHub, without reset,
  credential writes or automatic installation. Board profile presence is unverified.
- CONFIRMED CI44956073824 at674e6da passes public Normal/Simulator, core and package.
  Artifact14727611985 passes digest, image/manifest/USB/partition/backend/NVS and
  rollback checks; hashes are in TESTING.md. Merge7128705 has the checked tree.
  No physical operation performed.
- CONFIRMED publication: tag CI44956593104 passes at7128705; Normal/Simulator
  images exactly match the reviewed PR build, and all four assets and notes pass
  review. [v0.4.11](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.11)
  is published as latest at22:30:00UTC on November21. Public latest manifest and
  pinned image match identity, length, SHA-256 and the reviewed tag. Physical
  reconnection remains unverified; Twin resistance controls remain unsupported.

## November 21 Twin diagnostic update

- CONFIRMED report357833b6 runs v0.4.9 with successful BLE/authentication and
  known unloaded motor0. Full-length A7 messages are rejected, but the old report
  lacks the rejected fields. ownMatch0 follows shape failure and does not prove
  an address mismatch. See TWIN_STATUS_REPORT_2026_11_21.md.
- Separate full identity from optional battery/marker/state semantics; record
  sanitized header/both-slot match detail and bound status logging. Unknown
  role/state cannot authorize paired controls or totals. Screen text omits
  "peer" and redundant Twin captions.
- v0.4.10 is published as a diagnostic update to expose the missing fields
  through the remote update workflow. This supersedes the earlier release hold
  as a diagnostic step, not as proof of working Twin controls.
- CONFIRMED: CI44952181058 at55c5139 passes Normal/Simulator, offline core and
  packaging. Downloaded image/manifest/USB/partition/backend/NVS/rollback checks
  pass; exact hashes are in TESTING.md. Mergea238b7f has the checked tree.
- CONFIRMED publication: tag CI44952693885 passes at934b070f; tagged images
  exactly match the reviewed PR build and all release assets pass verification.
  [v0.4.10](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.10)
  is latest, published November21 at21:45:22UTC. Public feed and pinned image pass
  identity, length and SHA-256 checks. Physical Twin commands remain blocked;
  no physical installation or motor action was performed.

## November 20 remote battery alert addition

- Implemented remote-battery warning at10% or below, queued through Live and
  known active sets, acknowledged once until a known15% recovery. Explicit unload
  stays accessible; modal input cannot toggle the obscured weight control.
- Passive K518 GPIO1 ADC cache uses the source/schematic-backed divide-by-two
  rail input and an inferred LiPo estimate. USB-range, invalid and stale readings
  are unavailable. See REMOTE_BATTERY_2026_11_20.md for evidence and limitations.
- Static review and real LVGL previews pass, including confirmed set end while
  loaded with zero control calls. Public CI44770074824 at5ea859f passes both
  firmware images, offline core and packaging. Downloaded descriptors, manifest,
  USB/OTA, backend isolation and NVS/rollback checks pass; hashes in TESTING.md.
  Owner hardware calibration and actual threshold timing remain unverified.
  This is added to the held v0.4.10 draft and does not resolve its Twin blocker.

## November 20 paired navigation and target correction v0.4.10

- RELEASE HELD: the owner clarified that both icons must resolve the actual
  current master for any pair. First-observed/cached endpoints are not role
  evidence. PR10 is a draft, with no v0.4.10 tag or publication. The physical
  current-role decoder is unresolved; generic read-only resolution is being
  separated from saved navigation metadata and exercised with synthetic roles.

- Owner feedback removes redundant Twin captions, TOTAL heading, overlapping
  glyph and technical banner. Black is the host and Red the follower in the
  observed pair. Paired circles now share availability and one navigation
  endpoint, remembered across restarts without retaining readiness/load state.
- Combined-LB settings use a two-pound grid, separate from base minimum and
  effective maximum. No combined maximum or motor capability is guessed.
- New pinned albert source captures distinguish B4 target resistance from
  16003 runtime cable tension. Live now uses only the fresh standalone target,
  whole-LB/half-KG formatting and no selected-base/sensor/modifier fallback.
  See LIVE_TARGET_SOURCE_2026_11_20.md and TWIN_PRESENTATION_2026_11_20.md.
- Offline core/reference validators, four published B4 source captures and real
  LVGL renders/pointer previews pass. Generic renamed Master/Follower/Unknown/
  Cancel previews pass with read-only probes; only explicit synthetic Master can
  enter training. Saved pair metadata does not establish a current master.
- CONFIRMED build only: CI44766603773 at ea1552b passes both public firmware
  builds, offline core and packaging. Downloaded artifact/image identities,
  manifest, USB hashes/partition map, backend isolation and strong NVS/rollback
  hooks pass; exact hashes are in TESTING.md. PR10 remains draft, with no merge,
  tag or release publication. The latest stored Twin report is still v0.4.8.
  Physical Twin controls and exact Live LCD agreement remain unverified;
  no physical motor commands or new automated test source.

## November 20 Twin readback and Live v0.4.9

- CONFIRMED: report4ac675b8 connects and accepts the session, then reports motor
  A003, current coworker2/02004701 and base65. The owner/photos show combined130
  with absolute modifiers150/50 versus remote75/25. Only one report from today is
  stored; the next newest report is from November18. See TWIN_LIVE_READBACK_2026_11_20.md.
- Implemented read-only own-matched A7 topology, independent paired setting
  readback, named Venn display, explicit saved-endpoint selection, bounded BLE
  teardown handling and device-reported whole-pound Live weight. Existing source
  validators/core and actual LVGL render checks pass; details in TESTING.md.
- UNRESOLVED: current Twin host/follower, peer safety, combined limits and A003.
  Twin resistance controls remain blocked; this does not claim full Twin repair.
  Physical Live LCD agreement and fresh Twin/reselection observations remain needed.
  No physical commands or new test source.
- CONFIRMED: CI44755705290 at d29a578 passes both public firmware builds, offline
  core and packaging. Artifact digest, image identities, manifest, USB/OTA and
  ELF isolation/NVS hooks pass. Normal is 1,968,944 bytes; exact hashes are in
  TESTING.md. Merge325bf0a has the checked tree.
- CONFIRMED publication: [tag build44756585032](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/44756585032)
  passes at v0.4.9 /d84fb4b18c12520e6ec8dcac57b0164593bb783e. Tagged assets
  pass identity, manifest and USB/OTA checks and exactly match the reviewed images.
  [v0.4.9](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.9)
  is published as latest; downloaded public feed/pinned-image identity, size and
  SHA-256 pass. Physical installation, Twin control and Live LCD agreement remain
  unverified as described above; publication does not resolve the missing mapping.

## November 18 Auto Load feedback and unload reset v0.4.8

- CONFIRMED publication: the owner approved v0.4.8 in chat. [Tag build44342205239](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/44342205239)
  passes at89d1dcac168cac133baa1b5e0152e73447c254da; both image descriptors,
  manifest, USB/OTA consistency and backend isolation pass. The release is latest;
  public feed/pinned-image downloads pass identity, size and SHA-256 checks.
- CONFIRMED (owner): Auto Load reaches the expected state on VOLTRA; the remote
  lacked useful hold/armed feedback. See AUTO_LOAD_FEEDBACK_2026_11_18.md.
- CONFIRMED: source review preserves unload priority, the two-second latched
  gesture, six-second debugging and all load guards. Actual LVGL headless renders
  inspect hold/starting/armed/countdown/cancel/loaded scenes at 360/466/480.
- CONFIRMED: CI44330719778 at aae14dc passes both public firmware builds, offline
  core and release packaging. Download digest, descriptors, manifest, USB/OTA and
  backend isolation pass; final hashes are recorded in TESTING.md. Merge cfd23d2
  matches the checked tree. Earlier CI44327915449 predates the new feedback UI.
- UNVERIFIED: new visual/touch behavior on the physical board, countdown telemetry
  compatibility and unload/reset timing. No physical motor or USB operation and
  no new automated test source. Installation remains the owner's explicit action.

## November 18 hold/load v0.4.7

- CONFIRMED publication: [tag build 44322395772](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/44322395772)
  passes at v0.4.7 / c0ba428206ec36c328fbf6d010fa5e846f5ddfd7. Reviewed tag
  assets pass independent image identities, manifest hash/length and USB/OTA
  Normal consistency; the Normal hash matches the reviewed image below.
  [v0.4.7](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.7)
  is the latest ordinary release. Public latest manifest and pinned firmware
  downloads return v0.4.7 with matching descriptor, length and SHA-256.
- CONFIRMED: [CI 44321393881](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/44321393881)
  at 7948fdc28ad16c28af636b0a8d9a43569fb58ec6 passes public Normal, isolated
  Simulator, offline core and packaging. Local core, existing inbound fixture
  and pinned packet/upstream validators pass; no new test source was added.
- CONFIRMED: artifact digest matches GitHub:
  `2fab58410ea6dadb302c20b83b2b488dc530b763db79cbd1e10bc0f53d798710`.
  Normal is 1,945,184 bytes, SHA-256
  `389e00dc38527d4c838182778e5cfe69eb2e765f58bb5c6a7a5c8c2af5c72174`;
  Simulator is 982,720 bytes. Both descriptors, manifest/USB consistency and
  backend isolation pass; strong NVS/rollback hooks remain in both images.
- CONFIRMED report cause: bb697e8f dispatched Auto Load and tap Load, but the
  exact-6 policy refused fresh status 0. The catalog default supports a bounded
  explicit-load 0/6 compatibility inference; no general lock-bit decoder or
  physical compatibility pass is claimed. See HOLD_LOAD_2026_11_18.md.
- UNVERIFIED: physical status-0 load/Auto Load, timestamp-based hold classification,
  preset override, the three-second hint and six-second consumption. No physical
  motor/USB or Linux visual test was performed. Live-write eligibility is unchanged.

## November 16 settings-retention and Wi-Fi v0.4.6

- CONFIRMED publication: [tag build 43891852006](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/43891852006)
  passes at v0.4.6 / 7cce754a82fcbe88bcddf8f959fa7d92599b0710. Tagged
  assets pass both image descriptors, manifest size/hash and USB/OTA Normal
  consistency. The Normal hash matches the final reviewed image below.
  [v0.4.6](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.6)
  is the latest ordinary release. The public latest-manifest and pinned OTA image
  downloads were verified as v0.4.6, including identity, length and SHA-256.
- CONFIRMED final ping/reset source: [CI 43890790858](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/43890790858)
  at e1c1e637840d9b51588e36bbf2a514e9dee18b76 passes both public images, core
  and packaging. Artifact SHA-256 matches GitHub:
  `d95183fadee1a35b7bbf0a47c10bff4810ce5fefb142eef2524e2a97d53f7388`.
  Normal is 1,944,336 bytes, SHA-256
  `ee9ee18540014a36ede0db8661b8fc1cf8eaa738248bad19be552ef0bb622d68`;
  Simulator is 981,904 bytes. Image/manifest/USB consistency and strong NVS hooks
  pass; ping and physical/network implementations link only in Normal, mock
  transport only in Simulator. Live network behavior remains unverified.
- CONFIRMED: [CI 43885326367](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/43885326367)
  at 3b702fa49fb903c443d6e9ab6f614fb997b0c772 builds public Normal, isolated
  Simulator, offline core and release package. Local core/packet inspector,
  existing fixture and pinned packet/upstream validators also pass.
- CONFIRMED: downloaded artifact SHA-256 matches GitHub:
  `e4afe8884262c4811839aa6fa46c6cf2a097a329879515a33f073735f6b03579`.
  Normal is 1,937,744 bytes, SHA-256
  `d2663a251a68cd874f490b5ddfb2306202d40744dec39db1038207d1991b4940`;
  Simulator is 980,400 bytes. Both descriptors, manifest length/hash and USB/OTA
  Normal consistency pass. Both ELFs have strong GLOBAL definitions of
  `__wrap_esp_partition_erase_range` and `verifyRollbackLater`. Physical/network
  code remains exclusive to Normal, mock transport exclusive to Simulator.
- UNVERIFIED: actual storage-fault/rollback recovery, Wi-Fi OK interactions and
  settings survival on the owner's next physical OTA. No new test source,
  graphical Linux pass or motor tests. Already-erased settings cannot be restored
  by this change. See SETTINGS_RETENTION_2026_11_16.md for evidence and limits.

## November 15 debug-report v0.4.5

- CONFIRMED: baseline core at 2e76d66 and changed core/packet inspector build
  with CMake 3.31.6 and GNU 14.2.0. Existing pinned Ryan packet/upstream
  validators pass. Existing inbound fixtures pass framing/CRC inspection;
  deliberately corrupted CRCs are rejected. No new test source was added.
- CONFIRMED: [CI 43762944735](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/43762944735)
  at 3a71e948185eb4c5453bdc220f529cb32dfa5bb5 builds public Normal, isolated
  Simulator, offline core and the release package. Downloaded artifact SHA-256
  matches GitHub: `5a9d344ca4fae3c051cdfe186230f62896865c200d4b6b669b695e3cf9d52c74`.
- CONFIRMED: Normal is 1,935,008 bytes, SHA-256
  `21c2386b9c133ec1479dc21abe1fdfbc0c5b6348c175846e74b3f0f07dc97847`;
  Simulator is 977,232 bytes. Both independent descriptors match v0.4.5 and
  their channels; Normal length/hash match its manifest. ELF inspection finds
  physical BLE/OTA/debug networking/certificate code only in Normal and mock
  transport only in Simulator. Public source excludes LocalConfig.h; no private
  bootstrap values were available here for byte-comparison checks.
- CONFIRMED: [tag build 43766736376](https://github.com/PrincessGolden13/Voltra-Remote/actions/runs/43766736376)
  passes at v0.4.5 / 2e71053471b92d6e314e55388ec58e7437362672. The merged tree
  matches the checked PR. The tagged Normal image has the same SHA-256 above;
  its manifest, both image identities and USB/OTA Normal consistency pass.
  [v0.4.5](https://github.com/PrincessGolden13/Voltra-Remote/releases/tag/v0.4.5)
  was published as the latest ordinary release on November 15. Public downloads
  through the remote's latest-release manifest and version-pinned OTA image URLs
  return v0.4.5 and pass identity, size and SHA-256 verification.
- UNVERIFIED: physical dialog input/unload, Bluetooth handoff, upload retry and
  OTA settings retention. No Linux graphical pass or physical motor test was
  performed. The received e354d15a report has no session/failure context; it does
  not diagnose the earlier RP/load problem. See DEBUG_FLOW_2026_11_15.md.

## November 9 public source and firmware updates

- CONFIRMED v0.4.1 (source 910ad9c): both GitHub main/tag builds and release
  packaging passed; Windows public Normal, embedded Simulator and desktop builds
  passed. Public Linux firmware is 1,897,952 bytes; local public firmware is
  1,898,016 bytes and Simulator is 955,520 bytes. Final ELF checks preserve
  physical/simulator isolation; neither private bootstrap field appears in the
  unauthenticated GitHub download. Manifest SHA-256 and image identity match.
- CONFIRMED on the owner's remote: after the owner's explicit INSTALL & RESTART
  tap, firmware downloaded from GitHub to the other Normal slot, passed hash/image
  checks and rebooted as `Firmware 0.4.1 / slot normal_b`. Display, input, BLE
  backend and shared UI initialized; the retained device-local bootstrap loaded,
  saved Wi-Fi reconnected and the automatic startup update check began. Evidence:
  ignored `build/update-v041-ota.log`. No USB flash was used for this upgrade.
  The first post-update check encountered a DNS failure after reaching GitHub;
  this did not affect the completed installation or saved configuration.
- UNVERIFIED: power-cut rollback/recovery, Simulator return after this OTA, and
  live VOLTRA pairing/control after the public update. Loading the saved profile
  is confirmed; it does not by itself prove physical connectivity. No motor test
  was performed. The full pre-migration backup remains private and retained.

- CONFIRMED: public MIT repository `PrincessGolden13/Voltra-Remote`; existing
  GitHub history retained without force-pushing. Release source is tag `v0.4.0`,
  commit 3703aed. Both the main and tag GitHub Actions runs compiled both embedded
  images and the offline core/packet inspector, validated the package, and passed.
- CONFIRMED: Windows desktop simulator/packet inspector, public Normal, private
  Normal migration and isolated Simulator builds pass. Public local image is
  1,895,504 bytes; Simulator is 955,328 bytes. The GitHub Linux-built Normal image
  is 1,895,440 bytes. Compilation timestamps/toolchains can change binary hashes.
- CONFIRMED: public release v0.4.0 has the Normal OTA image, board manifest,
  USB installer and relink object archive. An unauthenticated download through
  the latest-release feed matched the manifest's length/SHA-256 and the image's
  independent board/channel/version descriptor.
- CONFIRMED: final link inspection found NimBLE/updater/IDF certificate bundle
  in Normal and no mock transport; Simulator contains mocks and no NimBLE,
  updater or certificate-bundle entry point. Both ignored local bootstrap arrays
  were checked and absent from the public image. A credential-pattern/device-
  address scan of 539 unique local/previous GitHub history blobs found no matches.
- CONFIRMED: pinned Ryan validators pass (203 SDK vectors, generated 5..230 LB,
  593 modifier packets, and pinned-SDK consistency). The existing packet inspector
  accepts the documented inbound fixture and rejects its corrupted CRC. No new
  automated test code or physical motor test was created.
- CONFIRMED: offline Updates/About renders at 360 px and Updates at 480 px succeed;
  the 360 px unavailable-service explanation was visually inspected. This is not
  a physical update-screen interaction check.
- Before edits, previous Normal/Simulator/partition binaries and SHA-256 hashes
  were retained under ignored `build/pre-github-update`. Public/private packaging
  is separate; private profiles, local images and flash backups are never releases.
- CONFIRMED on COM3 after the owner verified all VOLTRAs unloaded: full 16 MiB
  flash backup read and verified before USB layout migration; hashes verified
  for every written image. Backup and manifest remain in ignored
  `build/hardware-backups/guition-before-update-20261109T155743584094Z.*`.
  Display/touch/encoder, physical BLE backend and shared UI initialized normally.
- CONFIRMED on the owner's remote: manual HTTPS release check followed two
  GitHub redirects and returned HTTP 200 / latest firmware. Hardware debugging
  found the IDF default transmit buffer too small for signed asset URLs; v0.4.1
  increases it to 8 KiB, separates DNS resolution, allows 30-second sockets and
  pauses discovery during saved-network startup/checks. One connection reset was
  recoverable with a manual check. No VOLTRA commands were used for these checks.
- CONFIRMED after scheduling saved Wi-Fi before discovery: the remote connected
  at startup, automatically checked GitHub, followed both redirects and reported
  latest firmware. Evidence: ignored `build/update-startup-radio-boot.log`.

## October 17 Normal-mode build and upload

- CONFIRMED: Windows simulator/packet inspector and both remote targets build.
  Normal uses 1,181,369 program bytes / 31,692 static RAM bytes; simulator uses
  927,001 / 21,236. Binary files are 1,181,728 and 927,360 bytes respectively.
- ELF symbol inspection: no mock classes in Normal, no NimBLE/physical-session
  classes in Simulator; each expected backend is present in its own image.
- Fifteen offscreen renders at 360/466/480 cover Devices, Main, Updates, About and
  ForgetDevice. Visual review of the 360 px screens confirms the new dialog and
  labels fit. These checks do not prove physical touch/gesture behavior.
- Existing pinned Ryan validators pass: 203 vectors, generated 5–230 LB range,
  593 modifier packets and SDK consistency. They validate reference bytes,
  not this project's new physical session. No new test code was created.
- CONFIRMED: added OTA region recovery verified against COM3 before writing.
  Both firmware images plus bootloader/partition/boot selection uploaded; all
  written hashes verified. A 15-second restart capture reports Normal/physical
  BLE, display initialized, touch ACK, encoder active and shared UI startup.
  No reset loop appeared in that interval. Existing old-coredump warning and
  first-use missing device-list NVS namespace did not prevent startup.
- Build log: ignored build/normal-mode-build.log. Renders: build/normal-mode-renders.
  Image copies, SHA256 manifest, upload log and startup capture:
  build/guition/2026-10-17-normal. Prior baseline: build/mode-switch-baseline.
- UNVERIFIED: mode-switch gesture on hardware, Simulator boot-return behavior,
  physical device discovery/approval, remembered devices across board reset,
  and all resistance/real-telemetry behavior. Physical training implementation
  remains incomplete; see NORMAL_MODE_2026_10_17.md for the exact blockers.
- Final review correction: invalid unit/motor/workout reports clear normalized
  state immediately, preserving the unknown-state unload target. Report revisions
  remain monotonic when valid state returns. Both images rebuilt and reflashed.

## October 17 feedback build

- CONFIRMED: final Windows simulator/packet inspector and `guition_k5_offline`
  builds pass. Embedded program usage 915,553 bytes; static RAM 21,760 bytes.
- 39 final offscreen renders at 360/466/480 px include device/main/editor/preset
  layouts, RP values, 460 LB Twin, fractional KG, the 81% endpoint, and no-headroom
  OFF. Visual review corrected number/status overlap and endpoint margins.
- Existing pinned Ryan packet and SDK-consistency validators pass (203 vectors,
  generated 5–230 range, 593 modifier packets). No new automated test code.
- Prior executable preserved in ignored `build/native/voltra_simulator-before-oct17.exe`.
  Final firmware copies and SHA256 manifest: ignored `build/guition/2026-10-17/`.
- After the user connected the remote, CONFIRMED: COM3 upload completed with
  every written image hash verified. A captured restart initialized the display,
  acknowledged touch, enabled encoder inputs and started the shared UI; no reset
  loop appeared during the 10-second capture. Physical input feel remains
  UNVERIFIED. Real BLE, wire capability discovery and Twin routing remain
  unimplemented/unverified; these are offline artifacts.
- Implementation/evidence: UI_FIXES_2026_10_17.md and WEIGHT_LIMITS.md.

Validated on Windows 10 x64, 2026-09-06.

- Offline native build: CMake 3.31.6 + Ninja 1.11.1 + Zig 0.14.1 completed
  `voltra_simulator.exe` and `packet_inspector.exe`.
- Offline render smoke checks completed at 360, 466 and 480 pixels. The output
  is synthetic and does not connect to Bluetooth.
- Packet inspector accepted the documented base-weight state frame and rejected
  corrupt CRC, truncated input and non-hex input.
- Ryan starter reference compiled successfully for `elecrow21_ui` using
  PlatformIO 6.1.19, Espressif32 6.12.0, Arduino framework, NimBLE 2.3.6 and
  Arduino GFX 1.4.7. It used only the template dummy address in ignored
  `LocalConfig.h`; no upload was performed.
- Existing upstream checks passed: 203 packet vectors and the pinned SDK check.
- Existing Node SDK protocol suite passed: 229 tests in 10 files. No radio was
  used.

This baseline does not validate the unidentified physical board, VOLTRA firmware,
BLE handshake, resistance behavior, safety readiness or Twin semantics. Those
remain explicit future milestones.

## Five-screen update — September 7, 2026

- Native CMake/Ninja/Zig build passes for the expanded application and simulator.
- LVGL offscreen renders completed for Devices, Main, Magic, EO, Stairs and RP
  at 360, 466 and 480 px; additional loaded, KG, Twin and no-MTN renders completed.
- Visual review corrected small-screen RP header overlap and Magic label clipping.
- Native window launched and closed successfully. Interaction verification was
  blocked by the Windows capture helper's unsupported SetIsBorderRequired API.
- No new test code was created; no new interaction/safety pass is claimed.
- Physical BLE remains unimplemented and no physical motor was engaged.

## Mockup visual update

- Native build passes after adding the smaller/larger dial fonts and vector UI.
- All six layouts (including Stairs and RP) render at 360, 466 and 480 pixels.
- Additional KG, loaded Twin and unsupported-MTN layouts render successfully.
- Visual review corrected device-name wrapping, Magic footer clipping, and
  RP scale-label stacking. RP keeps all three values visible and active.
- Native interaction capture remains blocked as documented above; no new
  interaction test or physical validation is claimed.

## macOS host implementation

- CONFIRMED on Windows: CMake/Ninja/Zig build passes with the shared
  SimulatorApp runtime. All six layouts render at 360, 466 and 480 pixels.
- Sixteen of 18 BMP files match the saved mockup renders byte-for-byte. The
  other two are Main at 466/480, whose old references predate the previously
  committed unit/hint spacing adjustment; UI source is unchanged in this port.
- Mac AppKit host, native build/setup/launch scripts and portable memory/BMP
  handling are implemented. Build output is isolated in build/mac.
- UNVERIFIED: Mac compilation and interactive execution (including Retina,
  trackpad, window lifecycle and persistence). No Mac or Apple SDK is available
  in this Windows session; shell scripts could not be executed here either.
- No new test code, physical BLE implementation or physical validation added.

## October 18 physical connection follow-up

- Normal 1,195,213 program bytes / 31,768 RAM and isolated Simulator 929,113 /
  21,236 build successfully. Both images flashed with verified esptool hashes.
- Windows native build and existing Devices/Main/Twin 360 px renders pass.
- Physical discovery and a radio link with MTU 247 were captured, alongside
  repeatable HCI establishment failures (574). No resistance was commanded.
- GATT discovery/subscriptions, acceptance after user approval and read-only state
  were captured at approximately ten feet with the ignored local reference profile.
  Generated local identity failed the same corrected handshake comparison. Identity
  provisioning remains unresolved; default builds are not a validated configuration.
- Live readback includes 30 LB base and a device-reported 230 LB maximum. Motor 0/1
  decoding, prioritized reads and unload command 4/readback 0 confirmation are fixed.
  EP1.0 is no longer misidentified as app firmware. Physical training is incomplete.
- Final binary sizes: Normal 1,195,584 bytes; isolated Simulator 929,472 bytes.
- Images/manifests and logs remain ignored locally; see
  [physical connection evidence](LIVE_CONNECTION_2026_10_18.md).

## October 11 revision

- CONFIRMED: Windows native build passes. Pre-edit simulator retained locally.
- 45 offscreen renders completed across 360/466/480, including two live dropset
  layouts, all new settings pages, New preset, KG, Twin and unsupported MTN.
- Visual inspection corrected label coordinates, small-screen layout and footer
  spacing. Existing-preset/override interactions still need manual verification.
- Native Windows capture again failed twice with the previously documented
  SetIsBorderRequired error. No interaction test pass is claimed.
- Existing external reference directories are present but their validator source
  files are absent in this environment; upstream validators were not rerun.
- User approved unit selection/immediate editing; the resulting per-modifier
  model, controller guards and pickers build successfully. Additional final
  editor renders cover percent/LB/KG and unsupported-percent profiles.
- Physical network, update, haptic and BLE adapters remain unavailable.

## October 18 unloaded weight path

- Normal builds: 1,196,269 program bytes / 31,768 static RAM; binary 1,196,640 bytes.
  Simulator remains isolated: 929,113 program bytes / 21,236 static RAM.
- Flash/recovery/partition checks and esptool hashes passed.
- Accepted session, fresh core state and the observed standalone profile are
  physically confirmed. User-driven LB changes were returned by VOLTRA and
  confirmed on both screens, with motor state still unloaded. Rapid-input
  freshness and intermittent startup link failures remain tracked limitations.
- No autonomous weight or load action was issued; no new test code was created.
- Final images/manifests are retained in build/guition/2026-10-18-unloaded-weight.

## October 18 single-device controls build

- Normal: 1,204,833 program bytes / 31,768 static RAM; isolated Simulator:
  932,033 program bytes / 21,236 static RAM. Both final builds pass. Native
  Windows build passes after the shared style/alignment and intent changes.
- Existing Main renders pass at 360/466/480, plus KG Magic at 360. The final
  Main/KG 360 BMPs are byte-identical to the visually inspected preceding renders.
  This verifies appearance, not interaction or safety behavior.
- Final bounded flash passed recovery/partition checks and esptool hash checks.
  Images and SHA256 manifest: build/guition/2026-10-18-single-controls.
- Final capture: repeated discovery found Black, connection attempt one succeeded,
  and remembered application acceptance completed. Modern percentage fields
  returned 2000/2000; background information and activation reads now progress.
  Black reported Weight Training inactive (20400 = 0), so the application correctly
  withheld normalized training controls. A physical settings test still needs
  the user to reopen Weight Training. No motor/resistance command was automated.
- Existing reference validators passed; no new test code was added. UI interaction,
  modifier/KG/preset changes and long-duration connectivity are not marked passed.
  Loading, Auto Load, Mountain, mixed modifier units and dropsets remain blocked;
  real Twin verification is explicitly deferred by the user.

## October 24 connection and control fixes

- CONFIRMED builds: Normal 1,207,569 program bytes / 31,768 static RAM;
  isolated Simulator 934,365 / 21,236. Windows native build also passes.
- Both final images were installed after recovery-image, partition-boundary and
  esptool hash checks. Snapshot: build/guition/2026-10-24-controls-remember.
  Normal binary: 1,207,936 bytes, SHA256
  384CD8F486329DCE6E36637DCE46FD1152ED6F041D4A0677DDB4F4EC5C78E604.
  Simulator binary: 934,736 bytes, SHA256
  082099BA4BE89FEF1988B0490A2B1EA54503D343AEE0AA86F9D8707C1AA5EBBF.
- CONFIRMED on Black: automatic idle-to-Weight-Training entry returned mode 1
  while remaining unloaded at 57 LB. Final installed-image startup reconnected
  on attempt two, accepted the remembered remote and returned 60 LB unloaded,
  mode already 1, IC 20%, EO off and reported maximum 230 LB. Initial link error
  574 remains intermittent. No autonomous motor or resistance-setting test ran.
- Existing reference validators passed: 203 SDK packets, weights 5–230,
  593 modifier packets and pinned SDK/bootstrap consistency. These checks do
  not establish physical compatibility or new transaction correctness.
- Existing 360 px renders inspected: synthetic Twin at 500 LB and 226 KG,
  standalone unknown Twin status without a Twin banner, and a 60% Magic editor.
  The final Twin-500 render matches the preceding inspected BMP byte-for-byte.
  This verifies layout only. No new test code was created.
- The user reports improved controls. The follow-up remembered-value fix is
  installed; physical disable/reopen verification is pending. Loading, Auto Load,
  Mountain, mixed modifier units, loaded edits and dropsets retain their existing
  gates. Real Twin checks remain deferred at the user's request.

## October 24 Mountain and progressive dial follow-up

- Normal: 1,209,113 program bytes / 31,768 static RAM; Simulator: 935,477 /
  21,236. Both firmware builds and native desktop build pass. No new test code.
- Existing packet/upstream validators pass (203 SDK and 593 modifier packets).
  Existing 360 px Main/Stairs/RP renders inspected; final Main matches byte-for-byte.
- Bounded flash passed recovery, partition and esptool hash checks. Snapshot:
  build/guition/2026-10-24-mountain-controls. Normal binary: 1,209,472 bytes,
  SHA256 53C4FCA716EB83F8AB00BC3D53D585F01C53F55C28131130C0D830D2C884B8DF.
  Simulator binary: 935,840 bytes,
  SHA256 3B7688D6007ED1D527DEEE65C06575E0D954531241971AD4C2328CBF17746F4C.
- User confirmed remembered modifier values work. Final startup connected on
  attempt one and returned Mountain=1, percent display=1, 25% Mountain, 3% EO,
  60 LB unloaded and maximum 230. New Mountain/dial interactions are pending
  user verification. Dropset configuration is visible, but actual real drops
  remain disabled. See [control evidence](CONTROL_FEEDBACK_2026_10_24.md).

## October 24 units, loading, live reps and rest follow-up

- Native, Normal and isolated Simulator builds pass. Normal program/static RAM:
  1,214,589 / 31,768 bytes; Simulator: 936,869 / 21,316 bytes. Existing reference
  validators passed earlier in this change (203 SDK / 593 modifier packets).
  No new test code was created; these passes do not verify dropset behavior.
- Both images installed with recovery-region/partition checks and esptool hash
  verification. Snapshot: build/guition/2026-10-24-rest-final. Normal binary:
  1,214,960 bytes, SHA256
  EB1E6779B591D8672C8F31CFE9E6D1252F88B4B45FB7D1A1F98B72AF55664F5A.
  Simulator binary: 937,232 bytes, SHA256
  13FF7FB6180992FCB20F24F91A0BA8B6CBC1D02B1A1521DCE4ACDF1D5F00BD65.
- User confirmed %/LB editing, remote-tap loading, return to Main, post-set
  counts and first-rep tracking. Restoring subscription 20867=0 with 10 Hz
  restored AA81 live reports; custom masks produced an incompatible AA94 layout.
- Local rest fallback is explicitly authorized and implemented, anchored only
  to a device set-close report. On-device timer observation is pending. Audio/
  vibration has no validated Guition driver; the alert wakes/shows the screen.
  Stairs/RP reductions, KG and Auto Load triggering still need physical checks.
  Real Twin remains deferred. See [full evidence](DROPSETS_UNITS_2026_10_24.md).

## October 24 idle-force display follow-up

- User confirmed the preceding rest timer works. Captured idle AA81 force noise
  (0–36 tenths LB, phase 0, stationary 148 mm cable) explained the jumping number
  while the confirmed base remained 10 LB. Live now uses selected base outside a
  fresh active rep, retaining raw force for the controller. No control writes or
  counter/rest logic changed.
- Normal, isolated Simulator and native builds pass. Existing 360 px idle Live
  renders inspected at 10 LB and 10.5 KG. No new test code was created; these are
  presentation/build checks, not a physical retest of the updated display.
- Snapshot: build/guition/2026-10-24-idle-force. Normal binary: 1,215,024 bytes,
  SHA256 DCCC3CD41647F5A58AA76289E67E6F1AA74694FFEC117410D392CF27F18CCECE.
  Simulator binary: 937,296 bytes,
  SHA256 C287B896DC9ACCECDA96D9FD07B41DA09F9CCEBA753EE798E4D1B42A78A25290.

## October 24 dropset boundary and dial rounding follow-up

- Captured Black's failing Stairs trial: completed set 10 / rep 2, then active
  moving set 11 / rep 0 and completed rep 1, with no intervening unload. Drops
  now establish the next set's baseline from that observed start instead of
  comparing with the old set. Within-set gaps/resets and missing start evidence
  still stop execution. Physical reductions require the user's follow-up trial.
- Coarse rotary gears now all land on 5/10 whole-unit grids and retain the grid
  through slowdown. Pause/reversal restores fine input. The gentle gear uses
  two detents per 5-unit step to ease the ramp. Limits still override the grid.
- Native, Normal and isolated Simulator builds pass. Existing upstream validators
  pass (203 SDK packets / 593 modifier packets). No new test code was created;
  these checks do not prove physical drops or rotary feel.
- Snapshot: build/guition/2026-10-24-drops-rounding. Normal binary: 1,215,360 bytes,
  SHA256 82C989F11C7CEDD61D9CEF767D01EAABE6ABE4697B34E9122260C4BC028B1EDA.
  Simulator binary: 937,648 bytes,
  SHA256 594B196BA120C83218DE4645717B4C612853CDCB5C0DB159064E6698C4CAEEB9.

## October 24 confirmation across weight-induced set boundaries

- User and capture confirm the first Stairs change from 10 to 8 LB. Black closed
  statistics set 12 after that rep, stayed in active workout status, and began
  set 13. The controller rejected that start before checking the drop's readback.
  It now observes the start without treating it as confirmation or an error;
  a subsequent drop still requires the preceding change to be confirmed.
- RP's quota persists across device set-number changes until unload/rearming.
  Consecutive physical Stairs reductions and RP remain pending user verification.
- Native, Normal and isolated Simulator builds pass, as do existing upstream
  validators (203 SDK packets / 593 modifier packets). No new test code.
- Snapshot: build/guition/2026-10-24-drops-confirmation. Normal binary: 1,215,312
  bytes, SHA256 319E6BF284AECC126FC41BF7F17799DE5EA5EA7CE326D55DEDBD976FD650E5BA.
  Simulator binary: 937,584 bytes,
  SHA256 126D1386849029725A0D264CEEA47C96BF89C0F4C6B3404A2F0968C2CDEBEBF8.

## October 24 selected-weight display and device minimum

- User/capture confirm consecutive drops 10 -> 8 -> 6 LB. The 4 LB request
  returned 5 LB, consistent with the official minimum; the old code waited for
  4 and stopped at the next completed rep. Profile minimums now bound manual
  base edits, Stairs/RP targets and previews. At Black's 5 LB floor, no further
  descending write is queued and Live shows MIN 5 LB.
- Latest user requirement: Live always displays fresh confirmed selected base,
  including active reps. Measured-force noise no longer changes that number.
  Physical observation of these new changes is pending; KG wire and real Twin
  minimums remain outside the confirmed Black LB evidence.
- Native, Normal and isolated Simulator builds pass. Existing packet/upstream
  validators pass (203 SDK / 593 modifier packets). Existing 360 px renders
  inspected: ordinary 10 LB Live, Stairs 6 / NEXT 5, Stairs MIN 5 LB, and RP
  MIN 2 KG. These are presentation checks, not physical automation tests; no
  new test code was created.
- Snapshot: build/guition/2026-10-24-base-display-floor. Normal binary: 1,217,760
  bytes, SHA256 7C561561E56585244E549509B3AC641ECBDB929598FDB26612F8E69074A0EAC5.
  Simulator binary: 940,176 bytes,
  SHA256 AE88FB0FAE288B38EB435F4FC625D5226A8AF56C3338065C6D01103534268273.

## October 24 grouped dropset counters and session recovery

- Black's capture shows 15 -> 13 -> 11 -> 9 -> 7 -> 5 LB with separate device
  statistics segments. Local presentation now sums observed reps across those
  segments into one loaded dropset, including all RP drops. Raw machine state
  and the event stream used to authorize reductions remain separate.
- The confirmed floor/RP quota ends automatic execution until unload/rearming.
  Further reps still count; no further reduction trigger or minimum write is
  attempted. A subsequent manual dial adjustment switches the recipe off.
- The same capture shows Black exiting Weight Training unloaded while GATT
  remained connected; the exact device error is unknown. Recovery now cancels
  intent and returns to selection after fresh mode-exit/unload evidence, retaining
  the reason. New numeric write-request diagnostics support future investigation.
  No automatic re-entry/load/replay is part of recovery.
- Native, Normal and isolated Simulator builds pass. Existing reference validators
  pass (203 SDK packets / 593 modifier packets). Existing 360 px Stairs-floor and
  RP Live renders inspected; the final floor render matches the inspected image.
  These are build/layout/reference checks, not physical counter/recovery tests.
  No new test code was created; user verification remains pending.
- Snapshot: build/guition/2026-10-24-drop-progress. Normal binary: 1,219,152 bytes,
  SHA256 0598C98840969D85F312DBC446881FF5B13EAC651CDEF8C3729BE160A7FA59E7.
  Simulator binary: 941,232 bytes,
  SHA256 0900A3751B7FEE55260CFE7E2F8CDDDBC64277132F185231A6A67CCA9327490C.
- Installed with recovery/partition bounds and esptool flash-hash verification.
  Black reconnected on the second link attempt, accepted the remembered remote,
  and reported fresh 5 LB, unloaded, Weight Training selected, maximum 230 LB.
  No resistance command was issued by the installation/connection check.

## October 24 RP timing and genuine between-set rest

- User/capture confirm the preceding grouped counting and floor continuation.
  Black's status 3 between-set rest now ends the logical dropset even while
  loaded. The next observed moving set starts a new rep total and RP quota.
  Weight-induced statistics closes while status 2 remains active keep the group.
- RP pauses through brief motion gaps, discards partial holds, and requires
  fresh movement plus a new full hold. A gap beyond 2000 ms still stops it.
  The previous permanent stop at the first 500 ms freshness failure explained
  why no second drop was sent in the captured trial.
- Automatic drops have a dedicated base-only session operation, bypassing the
  manual rotary quiet period and one background poll. Confirmed Magic/EO
  settings are preserved; loaded preparation emits only the base parameter.
  Live highlights a settled target for two seconds. The K5 has no verified
  sound/vibration implementation, so this build's cue is visual.
- The old capture already showed base=7 before movement resumed, while measured
  force remained near 15 LB. Immediate physical application during a hold remains
  UNVERIFIED; the queue change is not evidence that this device behavior is fixed.
  No load reassertion, retry, bypass, or accessory rewrite was introduced.
- Native, Normal and isolated Simulator builds pass. Existing validators pass
  (203 SDK / 593 modifier packets plus pinned upstream checks). Existing 360 px
  RP renders inspected at 7 LB / NEXT 5 and MIN 5 LB. These are build/layout/
  reference checks, not physical verification of rest reset, RP continuation,
  cue timing or modifier-on drops. No new test code was created.
- Snapshot: build/guition/2026-10-24-rp-rest. Normal binary: 1,220,864 bytes,
  SHA256 DEE9909A9F860DFB44CA99B3E0FB5226141345AB49A4D83139178ADD9A0391BD.
  Simulator binary: 942,896 bytes,
  SHA256 99AD93317A7C34D8D0E155B8DE588BB039B0269ED507B3B27E87BC2393BE47B7.
- Installed with verified recovery/partition bounds and flash hashes. Normal
  boot initialized display/touch/encoder and continued BLE discovery; Black
  was not detected in the initial post-install scan window. The connection-only
  diagnostic did not issue any load or resistance command. Physical retest is
  pending; the read-only capture is retained locally.

## October 31 motor report variant on connection

- CONFIRMED (capture): Black accepted the BLE/application session and reported
  Weight Training, 42 LB, motor=256, 25% IC/EO and maximum 230 LB. Whole-word
  comparison of the motor register made the prior build clear its training
  report and show an unknown-state error despite the working connection.
- The physical decoder now uses the low-byte mode for the supported high-byte
  0/1 variants, following the pinned Android/ESP32 references. Raw uint16 values
  remain in diagnostics. Unknown upper bits or modes remain blocked. Readiness,
  load/unload confirmation, mode entry and exit use this same interpretation;
  outgoing commands and required explicit-load guards are unchanged.
- Normal and isolated Simulator builds pass; the Simulator binary is unchanged.
  Existing validators pass (203 SDK / 593 modifier packets and pinned upstream
  checks). No new test code was created; regression cases are tracked in TESTING.
- Installed with recovery/partition checks and verified flash hashes. Black
  connected on the second radio attempt, accepted the remembered remote and
  again returned raw motor=256. The updated application reported connected=1,
  accepted=1, fresh=1, weightTicks=42, loaded=0, with the error cleared. No load,
  base, accessory or mode write was needed for this connection verification.
  Physical loading with the prefixed motor states remains untested.
- Snapshot: build/guition/2026-10-31-motor-mode. Normal binary: 1,221,120 bytes,
  SHA256 D96063FCFFAD3BE3C8461CFA9C8097EEA362D36B9F2656C438F0CCDC01986C20.
  Simulator binary: 942,896 bytes,
  SHA256 99AD93317A7C34D8D0E155B8DE588BB039B0269ED507B3B27E87BC2393BE47B7.

## October 31 pending firmware update and unloaded dial controls

- CONFIRMED (user): the earlier display error cleared, but turning the dial
  produced "Unload / wait for fresh control state". The follow-up capture
  confirmed a working connection with 42 LB unloaded, 25% IC/EO, 230 LB max and
  OTA_STATUS=261. The user identified an update ready to install on Black.
- The prior `OTA_STATUS==0` guard incorrectly blocked that pending-update
  state. The physical profile now accepts fresh 0 or exactly 0x0105, the
  user-correlated pending value. Missing/stale status and other nonzero values
  remain blocked. Feedback now identifies update status when that is the cause.
  No update command, preference change, force-load or control replay was added.
- Normal and isolated Simulator builds pass; the Simulator binary is unchanged.
  Existing validators pass (203 SDK / 593 modifier packets and pinned upstream
  checks). No new test code was created; pending regression cases are tracked.
- Snapshot: build/guition/2026-10-31-pending-update. Normal binary: 1,221,312 bytes,
  SHA256 A39D7C733153FE75762C83EDC5D2F9FB06229EB6AE70D6A8A4A4D9BAB5892F28.
  Simulator binary: 942,896 bytes,
  SHA256 99AD93317A7C34D8D0E155B8DE588BB039B0269ED507B3B27E87BC2393BE47B7.
- Installed with recovery/partition validation and verified flash hashes. After
  initial radio establishment failures, the connection-only retry succeeded.
  Black again reported OTA_STATUS=261, base=42 LB and unloaded; the remote's
  accepted/fresh session cleared its control-state message. The installation
  check sent no resistance, mode, modifier or update command.
- CONFIRMED (user follow-up): with Black unloaded and its update still pending,
  slow dial adjustments and the return adjustment followed on both screens
  without the error. This verifies unloaded base editing on this build; loading,
  RP and other OTA states are outside this particular check.

## October 31 dropsets after Auto Load and control taps

- CONFIRMED (source): the existing live-edit guard only accepted motor 1,
  despite decoding completed Auto Load (35/14) as loaded. The pinned kirby
  capture documents that Auto Load stays in motor 35 after loading. The
  guarded base-only path now accepts fresh 35/14 as well; 11-13 cannot run
  drops. No motor reassertion, safety bypass, retry or Auto Load setting write.
- The local dropset recipe stays selected through countdown. A new accepted
  explicit Auto Load clears execution counters/holds, not the recipe. Main
  retains its values and uses amber while live execution is unavailable;
  tapping an enabled recipe disables it even during countdown.
- Control taps now tolerate drift up to 5% of the short display side (18 px
  on K5), instead of 2.5%/9 px. Device/preset pickers retain strict swipe
  rejection. Small modifier hit-area extensions fill caption/circle gaps
  without overlapping neighboring tiles. Diagnostics distinguish recognized
  touch actions from drag cancellation; session logs include recipe/Auto Load/
  live-edit state. Physical touch improvement remains UNVERIFIED.
- Native, Normal and isolated Simulator builds pass. Existing validators pass
  (203 SDK / 593 modifier packets and pinned upstream checks). Existing 360 px
  main-screen Stairs/RP renders inspected. No new test code was created.
  These checks do not verify physical drops after Auto Load or touch behavior.
- Snapshot: build/guition/2026-10-31-autoload-touch. Normal: 1,222,192 bytes,
  SHA256 81388D609427FE8743102D9E42022BE17E69CB6F30D44DAA4DF761552BA0E57C.
  Simulator: 943,024 bytes,
  SHA256 7730C79155F6DB979049A0FD54ADA19C476FBB5E4A7A833ED370D4BE7C03124B.
- Installed with recovery/partition checks and verified flash hashes. Physical
  Auto Load/drops and single-tap checks are pending human observation.
- Post-install connection verification hit the pre-existing BLE establishment
  failure (574); one remote-only restart and connection-only retry recovered.
  Black accepted the remembered remote and returned 15 LB unloaded, 230 LB max,
  Auto Load enabled/safe, status 0, mount 2 / void lock 6. No motor, base or
  modifier write was issued by this connection check.

## October 31 independent touch capture

- CONFIRMED (user): Auto Load with drops now works, but Drops Apply and other
  controls still sometimes need a second tap. The unloaded diagnostic trial
  logged one recognized Apply and successful local activation, no refusal.
  INFERRED cause: a short gesture can fall inside main-loop BLE/render work;
  increasing the movement tolerance alone cannot recover an unsampled tap.
- K5 now captures input independently in a board-local task, using a bounded
  queue consumed by the shared UI. No application/BLE/LVGL calls run on that
  task. Press/release/movement order is retained; stale (>350 ms), overflow or
  invalid input cancels rather than clicks. Screen changes discard old input
  and suppress held fingers until release. Explicit input reads refresh the
  UI clock; new diagnostics report delivery age and Apply refusals.
- Native, Normal and isolated Simulator builds pass. Existing packet/upstream
  validators pass (203 SDK / 593 modifier packets and pinned upstream checks).
  Existing 360 px Drops render inspected. No new test code was created. The
  desktop interaction comparison was unavailable because window screenshot
  capture timed out; no interactive native or physical touch pass is claimed.
- Snapshot: build/guition/2026-10-31-buffered-touch. Normal: 1,225,296 bytes,
  SHA256 8AB3ACF766DCA5B789E71C03A7AC31FECBCBA48640852B99722C8F4BBA867462.
  Simulator: 946,128 bytes,
  SHA256 2CB6D857572C3CCF9CB12D4B578E602850A58E060708B76A7A875C2A776BB3DA.
- Installed with verified recovery/partition bounds and flash hashes. Boot
  confirmed the buffered sampler started. Black connected on the first radio
  attempt, accepted the remote and returned fresh 15 LB unloaded with controls
  available. No resistance command was issued by installation/verification.
  User verification of repeated first-tap Apply remains pending.

## October 31 RP countdown and Auto Unload limit

- CONFIRMED (user): repeated first-tap Drops Apply works with 540ef06.
- Live now shows a vertical RP hold countdown after 250 ms, derived from the
  executor's hold window. Movement, invalid/stale motion, pending drop,
  rest/unload, floor and quota hide it. No separate UI trigger or device-time
  claim. Confirmed base/rep presentation and the weight unload target remain.
- Read-only Auto Unload holding-time parameter 21525 supplies an optional
  seconds value. Positive values cap RP at delay minus 1 s (maximum 9 s);
  absent/off preserves 1..9. A 1 s delay leaves RP unavailable. Apply, preset
  and ongoing execution guards enforce the same policy. No Auto Unload write.
  See RP_COUNTDOWN_2026_10_31.md for source evidence and scope.
- CONFIRMED (user): Black's holding time is currently 2 s. Bluetooth correlation
  after installation returned 21525=2; RP maximum resolves to 1 s.
- Native, Normal and isolated Simulator builds pass. A C++ LVGL flag-type build
  error was corrected before these successful builds. Existing validators pass
  (203 SDK / 593 modifier packets and pinned upstream checks). No new tests.
- Offline renders inspected at 360/466/480 px: hidden at 200 ms, 75%/50%/10%
  at 250/500/900 ms of a 1 s hold; hidden after a simulated confirmed drop.
  A 3 s hold renders half full at 1.5 s. Auto Unload 2 s editor shows max pause
  1 s; 1 s shows unavailable. These are mock/UI observations, not physical
  timing or protocol compatibility proof.
- Snapshot: build/guition/2026-10-31-rp-countdown. Normal: 1,228,080 bytes,
  SHA256 C2CBE408D5AC936748554698A6C89893B1960887097E43B31CCA0E20B892ECC1.
  Simulator: 948,736 bytes,
  SHA256 D16BF2A39B5313D6F2750DA3E0779D136E10B86241145F98F10BC52DB2DA1021.
- Installed source b6925de with verified recovery/partition checks and flash
  hashes. Black connected on the first radio attempt and returned fresh 15 LB
  unloaded, max 230 LB, Auto Load enabled/safe, status 0, mount 2 / void lock 6,
  and Auto Unload holding time 2. No resistance or Auto Unload configuration
  command was issued by installation/verification. Physical countdown and
  editor behavior await the user's live trial. Ignored capture:
  build/voltra-live/2026-10-31/rp-countdown-installed.txt.

## October 31 training follow-ups and phone Wi-Fi setup

- CONFIRMED (user): RP countdown and Auto Unload editor limit work on Black.
  User clarified dropset completion must unload and restore the original base,
  and only the configured rest-alert duration needs cross-device persistence.
- Implemented one-shot confirmed-unloaded base restoration for Stairs/RP,
  loaded modifier amounts (same curve/units), 5 s global rest-alert adjustment,
  and a password-protected phone Wi-Fi portal isolated from training/simulator.
  See TRAINING_WIFI_2026_10_31.md for evidence and remaining physical limits.
- CONFIRMED (capture): a tap above Stairs missed; another below it reached the
  overlapping unload status. Four captured Apply actions succeeded. Separated
  the status target, enlarged mode/Apply targets and kept cancellation logs.
  This does not prove every occasional missed Apply is resolved.
- Native, Normal and isolated Simulator final builds pass. Existing validators
  pass (203 SDK / 593 modifier packets and pinned upstream checks). No new
  automated test code. Final normal build uses 1,661,225 bytes of application
  flash and 56,036 bytes static RAM, inside the verified partition limits.
- Offline simulator renders: four Stairs reps at 50 produce 42, then explicit
  mock unload restores 50 with 1 set / 4 reps; RP 15 -> 7 restores 15 unloaded.
  These use the real application over mock reports, not physical packets.
  Automatic phase-3/4 unloading and loaded modifier edits remain physical
  trial items. Wi-Fi/Apply pages inspected at 360/466/480; final 360 Drops page
  separates mode/status/Apply. Native interactive capture timed out twice;
  only headless renders are claimed. Static browser portal inspected; phone
  connection, captive detection and credential persistence remain unverified.
- Snapshot: build/guition/2026-10-31-training-wifi. Normal: 1,661,584 bytes,
  SHA256 96896FBCEBCA5C862859D9E64CDB903B72BF9D47012F65AA46042B1ABD7EB8F9.
  Simulator: 953,120 bytes,
  SHA256 E3D210206E9E378C429D2505ABBD6F1F46561C2A2897C2285E233FB53D2EFB88.
  Installation and passive reconnection check are recorded separately below.
- Installed source 6a2c162 with verified recovery/partition boundaries and flash
  hashes. The first BLE establishment returned 574; the existing bounded retry
  connected on attempt 2. Black accepted the remembered remote and reported
  fresh 70 LB unloaded, control path available, Auto Unload 2 s.
  No motor/base/modifier write was issued by the installation connection check.
  The new Wi-Fi namespace was absent on first boot (expected NVS NOT_FOUND);
  no new crash/reboot appeared during connection. The existing core-dump image
  size warning still appears at boot and is not evidence of a crash this run.
  Physical end-of-set restoration, loaded amount edits, phone join/persistence
  and repeated first-tap behavior remain pending user observation. Ignored log:
  build/voltra-live/2026-10-31/training-wifi-installed.txt.
- CONFIRMED (user follow-up, October 31): the tested dropset ended unloaded at
  its original starting weight, and Drops -> Apply responded on the first tap
  ("yep - good"). Scope is that trial on Black; the user did not specify the
  dropset mode or number of attempts. Loaded modifier edits, global rest-alert
  persistence and phone Wi-Fi setup still await physical verification.

## November 2 captive page and four-digit setup PIN

- CONFIRMED (user): the previous protected hotspot accepted the phone, but
  captive/direct page requests returned only {}. Home-network setup was not
  verified. Source audit found an IPv4-only socket filter on the SDK's IPv6
  listener; mapped IPv4 rejection matches the symptom. Physical socket family
  on the old build was not captured. See WIFI_PORTAL_2026_11_02.md.
- Decode sockaddr_storage as native IPv4 or IPv4-mapped IPv6, checking both
  peer subnet and local AP address. Root/redirect/error responses are HTML;
  API failures have readable messages. Diagnostic logs omit credentials/PINs.
- User requested four digits and accepted lower temporary Wi-Fi security.
  WPA2 rejects passwords under eight characters, so the AP is open and a fresh
  four-digit PIN is entered on the phone form. The remote explains both steps.
  Existing expiry, successful-save policy and training isolation remain.
- Native, Normal and isolated Simulator builds pass. Existing validators pass
  (203 SDK / 593 modifier packets and pinned upstream checks). No new tests.
  Remote setup layouts inspected at 360/466/480 and the real HTML template
  inspected in a local browser. This is layout evidence only, not a physical
  captive-portal/server/PIN/credential-persistence pass.
- Snapshot: build/guition/2026-11-02-wifi-portal. Normal: 1,663,328 bytes,
  SHA256 BBC28DA74F1F896723DCC41E1EEA8ECB6796C7C1DA95A0B6E40BE77B64E7A2D1.
  Simulator: 953,104 bytes,
  SHA256 6C0E3ACBA34454F2F61F817446C4AA9E67B25856737F03D96BA1201828230CD7.
- Installed source 11b4d59 on COM3 with verified recovery/partition bounds and
  flash hashes. Normal boot and discovery are running; no connection or motor
  command was sent by the passive capture. Phone HTML/PIN submission and
  home-network save still await user confirmation. Portal diagnostics are in
  ignored build/voltra-live/2026-11-02/wifi-portal-installed.txt.

## November 2 network picker and direct setup

- CONFIRMED (user): the corrected phone page works and joining the open AP
  works. The name field appeared to require manual entry; the user requested
  a network list, immediate setup from Settings -> Wi-Fi, and no page PIN.
  This feedback does not establish home-network save or reboot persistence.
- Replaced the datalist with a select populated from device scans, Refresh,
  scan/empty/failure messages and explicit hidden-network name entry. Keep a
  selected name across refreshes. Scans run in the main loop, bounded and
  separate from credential joins. Connection success is shown only after
  the submission response is accepted. No automatic phone credential access.
- Settings -> Wi-Fi now explicitly starts the temporary AP. No password or
  PIN is required to join/use setup. AP socket/session-token checks, expiry,
  successful credential storage and BLE/training separation remain.
- Native, Normal and isolated Simulator builds pass; diff whitespace check
  passes. No new automated tests. Browser preview with two synthetic SSIDs
  verified dropdown selection, optional hidden entry and no PIN. No connection
  was submitted from the preview. Remote instructions inspected at 360/466/480.
  Physical initial scan, Refresh and network join still await the user's trial.
- Snapshot: build/guition/2026-11-02-wifi-picker. Normal: 1,667,328 bytes,
  SHA256 A32E8B46182AB9D2FC6F92284FCC043BFD7F2B10A1602BD1551808A3100B6A91.
  Simulator: 952,976 bytes,
  SHA256 4D358688AF09DC00427B4796D257C434CA89FF0398283036A12F459928F85F9D.
- Installed source ebc0ce7 on COM3 with verified recovery/partition bounds and
  flash hashes. Normal UI and discovery started. The installation capture is
  passive; no connection or resistance command was sent. Phone scan/list,
  direct-start behavior and successful home-network save remain pending the
  user's trial. Ignored log: build/voltra-live/2026-11-02/wifi-picker-installed.txt.
- CONFIRMED (user follow-up, November 2): Settings -> Wi-Fi starts setup in
  one tap, the phone lists the home network without a PIN prompt, and selecting
  it and entering its password reaches "Connected and saved" ("yep, worked
  great now"). Scope is this phone/remote trial. Refresh, hidden networks and
  reconnection after a remote power cycle were not separately confirmed.

## November 17, 2026: public v0.4.6 USB installation

- CONFIRMED on the owner's remote: flipping the USB-C plug at the remote selected
  the main ESP32-S3 / 16 MiB processor. The other orientation exposes its secondary
  ESP32; no firmware was written to that processor. See HARDWARE_COMPATIBILITY.md.
- Installed the official v0.4.6 GitHub USB bundle after checking its asset and
  image SHA-256 digests. A complete current 16 MiB private recovery copy was
  assembled using device-verified unchanged regions and reads of changed sectors;
  its full-image MD5 matched the device before writing. Partition bounds matched.
- All five installed images passed independent device digest checks. The NVS
  settings range (0x9000 through 0xdfff) remained byte-for-byte unchanged by the
  installation, verified before restarting. Recovery copies and serial receipts
  remain in ignored local build directories and were not published.
- Passive startup capture confirmed Normal firmware 0.4.6, retained device-local
  bootstrap, shared UI startup and a successful GitHub check reporting the latest
  firmware. No resistance commands were sent. Training behavior and full wireless
  firmware-download reliability were not tested by this installation.
