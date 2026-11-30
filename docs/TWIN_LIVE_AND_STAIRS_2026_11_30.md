# Twin Live release and Stairs continuity

## Live weight

The owner observed 3–6 LB readings for a few seconds after returning both
cables in Twin. The VOLTRA's screen retained the weight shown at release.
v0.4.31 kept displaying fresh measured force until AA80 reported rest. That
included low, changing residual readings within the earlier AA81 idle phase.

GitHub stars on November 30 rank the three leading independent public
hardware remotes as follows. The reviewed paths are from their default
branches at the listed commits.

| Hardware remote | Stars | Weight readout |
| --- | --- | --- |
| Omar Shahine | 11 | Confirmed base and dial target. The firmware uses rep phase for status. [Source](https://github.com/omarshahine/voltra-knob/blob/1ec6bded08783d695f1cb9b7cb3ec7a1f3722e5b/firmware/VoltraKnob/VoltraKnob.ino#L53-L103) |
| Kirby | 8 | Standalone AA81 cable force during active rep phases when an accessory is active. The configured base remains at idle. [Source](https://github.com/kirby6365/voltra_remote/blob/8e1ea1cb752acd3108c61f1a502b63978a172832/src/ui/ui.cpp#L628-L670) |
| Ryan Markoff | 5 | Configured base or requested dial target. AA82 counts and timing drive recipes independently. [Source](https://github.com/RyanMarkoff-eaton/voltra-diy-remote/blob/dff6227ddbc9bb1767698898e166b1ff019ad18f/src/main.cpp#L675-L685) |

Albert's Twin remote provides an additional check. It requires fresh
same-frame paired force and motion in at least one cable to display the sum.
That implementation uses configured weight when both cables are still.
[Source](https://github.com/albertzhang86/voltra-remote/blob/c4f2884798941babd83788cf79609620e767bc85/src/link/voltra_link.h#L95-L129)

The remote now retains the last measured return value while fresh exact
AA81 Twin frames report the same rep idle and neither cable feeds outward.
Moving and stationary active phases still update directly from the received
measurements. A new pull, outward movement, an expired or invalid sample,
or a change of session ends the hold. It also ends at reported rest or
unload. This is display behavior. It makes no assertion about the cable's
calibrated home and sends no resistance command.

## Stairs

The photo shows a clipped `Rep sequence changed; drops stopped` warning.
The current inbox contains no v0.4.31 report for this test. Earlier paired
captures show a valid native pull starting at count 2 and return at 3.
An integrated replay gives v0.4.31 precisely the photographed warning
because the app compares its first qualified endpoint against a default
zero. This reproduces the source fault. The exact physical sequence
behind the photo is still unverified.

An uninitialized Twin session can adopt the first fresh, independently
verified endpoint and drop only for that rep. An observed zero-count first
pull establishes a real zero baseline. Established gaps, regressed counts,
stale or moving endpoints and unconfirmed writes retain the stop rules.

The integrated replay also exposes a normal motion reset when the base
write changes the measured configuration. The app now lets the existing
protocol transaction reach its readback and allows one 500 ms sample window
in the new context. Control qualification remains in the protocol. A new
drop requires a new verified rep. No delayed reduction or motor reassertion
is sent. A confirmed Stairs base update can retain the last measured return
in the same idle display sequence.
