# (re)gauss

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. The physics is checked
> numerically by an offline harness that drives the real plugin class in a
> headless GL context: the GLSL field is compared against the C++ field it's
> meant to mirror, the purity model is checked for identity at rest and a clean
> rotation at one phosphor, and the degauss coil is checked to actually
> demagnetise the mask and let it recover (see [Status](#status)). It **has been
> loaded into Resolume Arena** and renders there, and the Degauss button fires
> once per press as intended, but it's **never been run in a live show**, and
> the OpenFX build has only been run as a tool on Resolve's Fusion page (from
> v0.1.7, which fixed every render failing there). Check it in your own rig
> before you trust it in front of an audience.

Electromagnetic interference on a CRT, and the coil that clears it, as an FFGL
effect for [Resolume](https://resolume.com) Arena and Avenue, and the same
thing again as an OpenFX plugin for Resolve, Nuke, Natron and Vegas.

**Video:** [What it does, in 40 seconds](https://www.youtube.com/watch?v=p3-tEdHAAlc)

The [project page](https://stoatworks-labs.com/software/regauss/) has the downloads, the [user guide](https://stoatworks-labs.com/software/regauss/guide/), the video and the [browser demo](https://regauss-demo.stoatworks-labs.com/).

![A CRT mid-degauss: the picture swollen and dimmed, the raster skewed, colours rotated off their phosphors](docs/hero.png)

<sub>Half a second into a degauss. The coil has pulled the HT down, so the
picture has dimmed and *swelled*: slower electrons are bent further by the same
yoke current. Rendered by `rgtest`, the offline harness.</sub>

## The idea

A colour CRT paints its picture by steering three electron beams with a magnetic
field. Put another magnetic field anywhere near it and the beams go somewhere
else.

That's the whole plugin: **one vector field over the tube's face, read once per
gun.** Three things everybody recognises fall out of it, and none of them is
drawn:

- **The picture leans and bulges**: the field's strength.
- **Every edge grows coloured fringes**: the field's *gradient*. The three
  cathodes sit in different places, so the three beams fly different paths and
  see different fields. A uniform field displaces all three equally and fringes
  nothing, which is just what the Earth's field does to a set somebody has
  turned to face a different wall. A fridge magnet on the glass fringes savagely.
- **Whole regions turn the wrong colour**: the field measured in shadow-mask
  pitches. Displace a beam by one whole phosphor width and the gun meant for the
  red stripe lands squarely on the green one. That's why a magnetised corner
  goes green rather than just dim.

## The button

**Degauss** isn't an animation played over the top. It fires a decaying
alternating field (a real automatic degausser is a coil in series with a PTC
thermistor, which is why the field dies away over a second or two rather than
switching off), and the mask's own magnetisation is walked down by *the same
envelope*. The decay isn't decoration: demagnetising works because the applied
field passes through every amplitude on its way to zero.

So pressing it really does clear the state the plugin has built up. The picture
is thrown about, dims and swells while the coil loads the HT, and then the set is
clean until it magnetises again over the **Recovery** time. That loop (stain
builds, degauss, clean, stain builds) is why it's a performance tool rather than
a filter.

It can also fire itself: on an **interval**, or on the **beat** or the **bar** of
Resolume's transport.

## Audio

The default layout is *Speaker Left*: an unshielded speaker beside the set.
A speaker's stray field isn't *like* the audio signal; it **is** the audio
signal, because the voice coil current is the music and the magnet assembly
leaks it.

So the audio doesn't drive a new effect. It drives the field that was already
there, and everything downstream of the field (the lean, the fringing, the
colour stain) follows on its own. **Band** is worded as which driver in the
cabinet is leaking, because that's what it is: a woofer leaks the bass, a
tweeter the treble.

| Control | |
| --- | --- |
| **Audio Drive** | How much the signal adds to the field. Zero by default, so nothing twitches until audio is routed. |
| **Band** | Full Range, Woofer, Mid, Tweeter. |
| **Release** | How fast the field falls back after a peak. Instant attack, 20 ms to 1.5 s release. |
| **Trigger Coil** | Fire the degauss on a transient, with a **Threshold**. |

One consequence worth knowing, and it's the physics rather than a limitation:
**degaussing doesn't stop the audio stain.** The coil clears what the mask has
*stored*; it does nothing about the speaker still sitting there playing the
record. Degauss during a loud passage and the stain comes straight back.

FFGL only: an OFX host delivers no spectrum, so the OpenFX build doesn't offer
the group at all.

## Stacking on old-cathode

Set **Render** to *Interference Only* and (re)gauss applies the magnet and the
coil with no television of its own, for layering over
[old-cathode](https://github.com/stoatworks-labs/old-cathode) or over somebody's
real CRT footage. Two shadow masks in a chain is a moiré generator and two sets
of curvature is a fisheye.

Purity still works in that mode: it uses the mask pitch as an *implied* scale
rather than a drawn one, so the colour stain comes out the right size over
whatever tube is underneath.

## Controls

| Group | What it does |
| --- | --- |
| **Render** | Full CRT, or Interference Only for stacking. |
| **Field** | Where the magnets are (Layout, Seed), how strongly the mask holds it (Magnetisation), whether they move (Wander), and any alternating field leaking in from the room (Interference, Frequency). |
| **Beam** | The two sensitivities — Deflection for the geometry error, Purity for the colour error — plus Convergence (how far apart the three cathodes sit) and Overscan. |
| **Degauss** | The button, the Auto schedule, and what the coil does: Duration, Intensity, Coil Sag, Recovery. |
| **Tube** | Mask Pattern and Pitch, Scanlines, Line Count, Beam Bloom, Persistence, Halation, Brightness, Contrast. |
| **Geometry** | Curvature, Corner Radius, Perspective, Zoom, Vignette. |
| **Audio** | Audio Drive, Band, Release, and an optional coil trigger. See [Audio](#audio). |

**Deflection and Purity are separate on purpose.** On a real tube, how far a
field bends the beam is set by the yoke and the anode voltage, and how much colour
error that bend causes is set by the mask pitch and the gun-to-mask distance.
That's different hardware, and their real ratio means a magnet far too weak to
move the geometry visibly will still rotate the colours completely. It's the
commonest real purity fault there is, and one control derived from the other
couldn't reach it.

From v0.1.8 **Persistence** (the phosphor trail) and the audio **Release**
follow the clock. Resolume renders the same frame again for the preview or a
thumbnail, and each of those used to step them, so the trail got shorter while a
panel was open. A repeat render now changes nothing.

Eight factory presets, from *Speaker Beside It* through *Mains Hum* to *Degauss
on the Bar*. From v0.1.8 the Preset control stays on the preset you picked:
before, it could drop to Custom on its own when the host repeated a value it had
already sent. Now only moving a control yourself does that.

**Resolume's own preset menu** (the dropdown at the top of the effect's panel)
has twelve from v0.1.8: the eight factory presets, which also set the Preset
control so the two agree, plus four the control doesn't have. *Earth's Field* is
the faint, even cast the planet's own field leaves; *Broadcast Monitor* is a
barely-magnetised, flat-faced RGB-stripe monitor with sharp scanlines; *Degauss
on the Beat* fires the coil itself on every beat, shorter and lighter than
*Degauss on the Bar*; *Hum and Wander* is a wandering field with mains
interference. Arena lists *Trinitron, Magnetised* as *Trinitron Magnetised*,
because it drops commas from preset file names; the Preset control keeps its
comma. There's nothing to install: the first time Arena or Avenue loads
(re)gauss, it writes them into `Documents/Resolume Arena/Presets/Video
Effects/SW (re)gauss/` before Resolume reads that folder. They leave Seed,
Perspective X and Y, Zoom, the whole Audio group and Arena's Opacity alone.
(re)gauss only replaces a preset it wrote and you haven't changed: edit one and
yours stays, delete one and it stays gone. Delete the folder to get them all
back, or set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

<!-- downloads:start -->

## Download

**[v0.1.8](https://github.com/stoatworks-labs/regauss/releases/tag/v0.1.8)** — prebuilt for macOS, Windows and Linux. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`regauss-0.1.8-macos-universal.dmg`](https://github.com/stoatworks-labs/regauss/releases/download/v0.1.8/regauss-0.1.8-macos-universal.dmg) | 277 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`regauss-macos-universal.zip`](https://github.com/stoatworks-labs/regauss/releases/latest/download/regauss-macos-universal.zip) | 232 KB |
| Universal (Apple Silicon + Intel) · .zip archive (OpenFX — Resolve, Vegas, Nuke) | [`regauss-ofx-macos-universal.zip`](https://github.com/stoatworks-labs/regauss/releases/latest/download/regauss-ofx-macos-universal.zip) | 271 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`regauss-0.1.8-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/regauss/releases/download/v0.1.8/regauss-0.1.8-windows-x86_64-setup.exe) | 270 KB |
| x64 · .zip archive | [`regauss-windows-x86_64.zip`](https://github.com/stoatworks-labs/regauss/releases/latest/download/regauss-windows-x86_64.zip) | 147 KB |
| x64 · .zip archive (OpenFX — Resolve, Vegas, Nuke) | [`regauss-ofx-windows-x86_64.zip`](https://github.com/stoatworks-labs/regauss/releases/latest/download/regauss-ofx-windows-x86_64.zip) | 75 KB |

</details>

<details>
<summary><b>Linux</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .zip archive (OpenFX — Resolve, Vegas, Nuke) | [`regauss-ofx-linux-x86_64.zip`](https://github.com/stoatworks-labs/regauss/releases/latest/download/regauss-ofx-linux-x86_64.zip) | 724 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/regauss/releases](https://github.com/stoatworks-labs/regauss/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## Building

```bash
git clone --recursive https://github.com/stoatworks-labs/regauss
cd regauss
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build     # into ~/Documents/Resolume Arena/Extra Effects
```

The OpenFX bundle is built alongside as `build/Regauss.ofx.bundle`; copy it into
`/Library/OFX/Plugins` for Resolve. `-DBUILD_OFX=OFF` skips it.

**Resolve's Fusion page reports the frame rate on the effect but not on its clips.**
The first OpenFX builds read a clip's rate, which Fusion leaves out, and failed
every render there. Now (re)gauss asks the output clip, the source clip and then the
effect, so in Fusion Wander, Interference and the Auto degauss schedule run at the
timeline's own rate (checked at 24 and 25 fps). It only assumes 24 fps, Resolve's
default timeline rate, where a host reports no rate at all.

See [`CLAUDE.md`](CLAUDE.md) for the full command reference and
[`AGENTS.md`](AGENTS.md) for the mental model and the traps.
First run on macOS or Windows: [`docs/UNSIGNED.md`](docs/UNSIGNED.md).

## Status

Run `tools/verify.sh`. Here's what it shows:

- The GLSL field matches the C++ field to under 1e-6 relative across all five
  layouts, including seeded and drifting ones. The probe is assembled from *the
  same strings* the beam pass uses, so it isn't checking a copy.
- The purity model is the identity at zero field, rotates cleanly at one whole
  phosphor, wraps at a full triad, conserves light from −3 to +3 phosphors,
  produces no purity error on a maskless tube, and produces no *vertical* purity
  error on an aperture grille.
- The coil peaks at the moment of firing, is down to one per cent after exactly
  the stated Duration, decreases monotonically throughout, and lets the HT
  recover faster than the field. The whole loop runs: magnetisation 1.0 → 0.09 at
  0.77 s after the button → back to 1.0 over the Recovery time.
- All 40 parameters change the picture.
- Resolume's preset menu matches the Preset control:
  `tools/arena_presets_table.py --check`, and the preset kit's `build . --check`
  on the compiled-in XML.
- Each mask gain is within 0.4% of the unmasked reference.
- The audio path carries a synthetic spectrum end to end: the field pumps with
  the injected bass, the four bands read different levels from it, and the coil
  re-arms and fires per kick rather than once.

**Confirmed in the host:** it loads into Resolume Arena and renders, and the
Degauss button behaves: Resolume draws the `FF_TYPE_EVENT` as a button and
sends one rising edge per press, so the coil fires once per click rather than
twice or continuously.

**What's still not established:** Beat and Bar assume Resolume's transport,
and that hasn't been checked against real music. The audio path has only ever
seen `rgtest`'s synthetic spectrum, never Resolume's own FFT, so the bin count
and whether the magnitudes need the sqrt are taken from the fleet's other
plugins rather than measured here. I don't know whether Resolume redraws the
sliders when a preset is picked. It hasn't been run in a live show. The OpenFX
bundle renders as a tool on Resolve's Fusion page (DaVinci Resolve Studio 21.1
on macOS, MediaIn → (re)gauss → MediaOut, 2026-10-04) from v0.1.7, which fixed
every render failing there; it has never been run on Resolve's other pages, in
Nuke, Natron or Vegas. The macOS build is universal and verified with `lipo`.

Windows and Linux are built, and neither has been run by a person. The release
workflow builds the FFGL DLL on `windows-latest` with GLEW from vcpkg, packages
an NSIS installer, and ships both alongside the Windows OpenFX bundle; nobody
has loaded any of them into a Windows host. The Linux OpenFX bundle is built in
an `almalinux:8` container for the glibc 2.28 floor Resolve's supported Rocky 8
needs, and a separate job `dlopen`s the shipped `.ofx` in `rockylinux:8` and
calls the two entry points a host calls first. That's a load, not a render, and
nothing there stands in for Resolve.

## Licence

MIT — see [LICENSE](LICENSE). Third-party components are listed in
[ATTRIBUTIONS.md](ATTRIBUTIONS.md).
