# Live rest, Stairs and Rest-Pause — November 29, 2026

## Standalone capture

CONFIRMED in the standalone Stairs report on v0.4.30. The VOLTRA reported five
AA82 return markers and the remote recorded zero qualified endpoints. In the
retained sample, AA81 return set 1 rep 5 gave 48 mm and −426 mm/s. The next
phase-0 sample carried the same counter at 18 mm and −70 mm/s, alongside the
matching AA82 marker. The old handler discarded the candidate at this first
idle sample because the cable was still moving.

Stairs now retains that return through contiguous matching idle samples for
up to one 500 ms motion freshness window. A stationary sample confirms the
endpoint. Outward motion, another rep or phase, invalid sensors, changed
controls and expired evidence invalidate the candidate. The existing motion
guard stays in place through the one base write and the existing settled
readback confirms the setting. There is no queued catch-up on another rep.

The separate Rest-Pause report shows a 919 ms longest force-sample gap.
The inbox preview cuts
off before the request outcome. Source review confirmed that the hold ring
used elapsed wall time while the trigger used received sample timestamps.
Both now use fresh consecutive samples. A gap discards the unfinished hold
and requires fresh motion before starting another. The exact reported failure
and the physical resistance effect remain UNVERIFIED.

## Twin

The earlier Twin traces show an AA81 pull and AA82
pull marker carrying the preceding count, followed by the current count on
return. Stairs pairs the current AA82 return marker with a continuously
observed AA81 return and a stationary matching idle sample for both cables.
Support is restricted to a fresh verified primary in the ordinary loaded
profile and the existing exact base-only accessory and limits checks. The
native post-Auto `A003` profile is presentation only. RP has no paired
automatic hold proof. Physical Twin Stairs and the resistance response after
readback remain UNVERIFIED.

Live keeps the same cable readings and uses only the unit label. A standalone
phase-0 sample can blank its reading at a fresh configured cable home. Twin
clears the reading when the machine reports rest. A paired cable can have its
own offset, so a primary offset or a low force reading cannot establish that
both cables are parked before that report.

The connection report shows the visible follower accepting a link, reporting the
other member through A7, and starting controller recovery. The available
preview ends before that recovery result. The existing recovery keeps an
already verified controller link, or opens the exact identified controller
and checks the reciprocal pairing after starting from a visible follower.
Each endpoint retains at most two radio attempts. The Beyond+ UI can show a
logical pair from a controller connection. Public references supply no
existing-pair wake command or verified follower control relay. This report
does not establish why the controller was unreachable. The next reports put
the connection result and automatic drop outcome before the bulk BLE trace.

See [the previous connection review](TWIN_RECOVERY_2026_11_27.md) and
[the v0.4.30 protocol evidence](TWIN_AUTO_AND_LIVE_2026_11_29.md).
