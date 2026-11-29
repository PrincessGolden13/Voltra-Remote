# Twin Auto Load and Live presentation

## Reports aef2014a and c3520b52

The two v0.4.29 reports contain 181 and 463 AA81 rep notifications and no B4
frames on any recorded channel. The configured base readback is 10 lb per
unit and both accessory settings are 30%. Both AA82 phase markers retain
the base. The 68-byte AA81 tail is 100 during pull and 130 during return.
The controller's 20859 readbacks span 100 to 156 in the first report and
one sample of 80 in the second. The parameter catalog defines 20859 as a
local motor target in tenths of a pound. The reviewed extended AA81 layout
places the final word in the follower block. None of these observations
establishes the primary LCD's combined value. [Parameter catalog](https://github.com/dylanmaniatakes/Beyond-Power-Voltra-Android/blob/da514d2db1a16ebb4ded3156bc8fd200bed1e6eb/app/src/main/assets/voltra/paramInfo.csv#L869)

## Measured cable force

Albert's remote verifies the paired B4 format and reports the two measured
forces summed from a single frame. Its physical test captured 7.5 and 8.5 lb
and displayed 16.0 lb. The same implementation cross-checks paired AA81
positions and measured force against Cortex. The 68-byte AA81 packets in
the owner's reports carry both measurements at payload offsets 11 and 46.
For example, report `aef2014a` shows 9.7 and 10.1 lb together on the pull.
[Paired force evidence](https://github.com/albertzhang86/voltra-remote/blob/c4f2884798941babd83788cf79609620e767bc85/README.md#L184-L210)

The remote now labels a fresh measured reading **Force**. It sums a valid
pair from one B4 or exact extended AA81 packet and can display fresh force
during a stationary hold in Live. Standalone Live keeps its existing target
while valid, then can show a fresh B4 or AA81 measurement. Values display in
whole pounds or half kilograms. Connection, load and pairing transitions
invalidate the measurement. The fitness subscription and rate are unchanged.

With BLE trace enabled, the remote can collect the catalogued read-only
21429 total-force field and nearby AA81 values for comparison. The catalog
leaves its units and target semantics unspecified. The extra read is
bounded and scoped to an active workout on the verified Twin controller.
The result has no effect on display values or controls.

## Countdown and first-rep prompt

Report `c3520b52` records paired motor `0x2003` with Auto Load status 11,
then status 12 and a transition to status 15 about three seconds later.
The remote opened Live immediately at 15. Status 14 and motor `0xA003`
followed. The trace records no confirmed countdown value or observed 13.
The native capture documents status 12 and the 21448 millisecond readback.
[Physical protocol notes](https://github.com/stevenpoint/voltra_remote/blob/1c14860b53b805a789b8bed2095e63443e355d7d/docs/PROTOCOL.md#L124-L136)

The remote tries the optional countdown read in the active Twin countdown
phase if an earlier idle probe did not find support. A valid reading is
usable only in its current phase and while fresh. After confirmed Twin
Auto Load, a first-rep prompt stays visible until the machine reports
movement. The original motor-state rules, manual unload and control gates
remain in force.

## End of set

The previous report discarded Live state when the motor changed to `0xA003`.
That prevented the normally independent workout phase from reaching the
screen. The updated presentation can use exact Twin workout packets through
the observed `0x2003`/15 to `0xA003`/14 sequence, on the same verified
controller and pairing. `0xA003` remains unknown to control logic. The
presentation follows the device's rest and unload events, and can use a
reported idle-to-rest duration when available.

Physical confirmation is pending for received countdown digits, first-rep
and set-end timing, and the measured readout on this pair. The native
combined target remains unverified. When the display
is filmed from the start of the BLE trace, readings can be aligned to the
report's relative sample times.
