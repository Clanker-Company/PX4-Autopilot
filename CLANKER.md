# Clanker-Company fork of PX4-Autopilot

This fork carries the few changes our drone needs that cannot live outside PX4.
Our own flight code (the `indi_rate_control` module, its uORB messages and
parameters) is not here. It lives in the private repository
`Clanker-Company/drone` under `px4/` and is built in with
`EXTERNAL_MODULES_LOCATION`.

## Branches

| Branch | What it is |
| --- | --- |
| `clanker/v1.18` | PX4 `v1.18.0` (tag) plus our commits. This is what we fly. |
| `main`, `release/*`, `stable` | Untouched copies of upstream PX4. Do not commit to them. |

The exact commit we build is pinned in `drone/px4/PX4_VERSION`, not here.

## Our changes on top of upstream

Keep this list short and every commit small, so moving to a new PX4 release is
a quick rebase.

1. `ROMFS/px4fmu_common/init.d/rc.mc_apps`: `CLK_RATE_CTRL = 1` starts
   `indi_rate_control` instead of `mc_rate_control`. Without the external
   modules the parameter does not exist and upstream behaviour is kept.

2. `FlightTaskAuto::activate` starts each unknown acceleration setpoint
   component at zero. Offboard has no active flight task to supply a previous
   setpoint. Using a single noisy measurement at the switch to Land can
   command lateral motion while the jerk limiter unwinds it. Finite components,
   position, velocity and `MPC_JERK_AUTO` keep their upstream behavior.

3. The uXRCE-DDS client publishes EscStatus at up to 2 Hz so the Field
   gateway can display per-motor DC current when the ESCs report it.
   This does not enable ESC telemetry on its own.

## Rules

- Only changes that cannot be done as an external module, an airframe file on
  the SD card or a parameter go here.
- General fixes (board support, drivers, bugs) are also sent upstream as a PR
  to PX4, so this list gets shorter over time.
- Never force-push `clanker/v1.18` after a commit has been flown. Flight logs
  refer to commit hashes.

## Moving to a new PX4 release

1. Create `clanker/vX.Y` from the upstream tag `vX.Y.Z`.
2. Cherry-pick our commits from the previous `clanker/` branch.
3. In `drone`, update `px4/PX4_VERSION` in its own pull request and test in
   SITL, on the bench and in a tethered hover before flying.

Patch releases (`v1.18.1`, ...) are taken the same way, onto `clanker/v1.18`
by rebasing our commits on the new tag in a new branch `clanker/v1.18.1`.

## Version tags

PX4 reads its version from `git describe` and only accepts tags of the form
`vX.Y.Z` or `vX.Y.Z-A.B.C` (PX4 version plus vendor version). Tag builds we fly
as `v1.18.0-0.1.0`, `v1.18.0-0.2.0`, ... so the version shown in QGroundControl
and in the logs tells both the PX4 release and our revision.

## License

PX4 is BSD 3-Clause (see `LICENSE`). Keep the copyright headers in files we
change.
