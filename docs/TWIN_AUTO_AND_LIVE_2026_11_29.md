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

Live labels the measured reading **Force**. It shows fresh standalone AA81
or B4 force and sums a valid pair from one extended AA81 or Twin B4 packet.
Readings remain available during stationary holds with fresh samples. Values
display in whole pounds or half kilograms. Connection, load and pairing
transitions invalidate old measurements. The firmware no longer schedules
20859 or 21429 reads. B4 target words remain available to the packet inspector.

The remote uses the default fitness subscription and requests the catalogued
maximum of 50 Hz in parameter 20866. The VOLTRA controls its actual published
cadence. Live renders the latest sample and uses partial display transfers
when the rounded number changes. With BLE trace enabled, the report includes
the received sample count, span and longest gap for the measured stream.
[Notification rate catalog](https://github.com/dylanmaniatakes/Beyond-Power-Voltra-Android/blob/da514d2db1a16ebb4ded3156bc8fd200bed1e6eb/app/src/main/assets/voltra/paramInfo.csv#L861-L862)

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

Physical confirmation is pending for the measured readout and published
cadence, received countdown digits, first-rep prompt and set-end timing.
