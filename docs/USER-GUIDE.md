# (re)gauss user guide

(re)gauss is **electromagnetic interference on a CRT, and the coil that clears it**, as an FFGL
effect for [Resolume](https://resolume.com) Arena and Avenue, and the same thing again as an
OpenFX plugin for Resolve, Nuke, Natron and Vegas.

It's built on one idea: **there's a single magnetic vector field over the tube's face, and it's
read once per electron gun.** Three effects everybody recognises fall out of that, and not one of
them is drawn as an effect in its own right. The picture leans and bulges: that's the field's
strength. Every edge grows coloured fringes: that's the field's *gradient*, because the three
cathodes sit in different places and fly different paths. Whole regions turn the wrong colour:
that's the field measured in shadow-mask pitches, and displacing a beam by one whole phosphor
width lands the red gun squarely on the green stripe.

![A CRT mid-degauss: the picture swollen and dimmed, the raster skewed, colours rotated off their phosphors](hero.png)

*Half a second into a degauss. The coil has pulled the HT down, so the picture has dimmed and
**swelled**: slower electrons are bent further by the same yoke current.*

> **Before you rely on this:** the physics is checked numerically by a harness that drives the
> real plugin class in a headless GL context. The GLSL field matches the C++ field it mirrors to
> under 1e-6 across all five layouts, the purity model is the identity at rest and rotates cleanly
> at one whole phosphor, the coil peaks on firing and is down to one per cent after exactly the
> stated Duration, and all 40 parameters are shown to change the picture.
>
> **It loads into Resolume Arena and renders there**, and the Degauss button fires once per press
> as intended. Still open: Beat and Bar assume Resolume's transport and have never been checked
> against real music; the audio path has only ever seen synthetic spectra, never Resolume's own
> FFT; the Windows build comes from CI and has never been loaded into Resolume on Windows; the
> OpenFX build renders as a tool on Resolve's Fusion page from v0.1.7, which fixed every render
> failing there, but has never been run on Resolve's other pages, in Nuke, Natron or Vegas; and
> none of it has been run in a live show. Try it on a spare layer first.
>
> This codebase was created with AI assistance, directed and reviewed by a human author.

---

## Installing

Drop the plugin into Resolume's FFGL folder and restart Resolume:

```
macOS    ~/Documents/Resolume Arena/Extra Effects/
Windows  %USERPROFILE%\Documents\Resolume Arena\Extra Effects\
```

Avenue uses the same layout under its own folder name. There's also a macOS disk image and a
Windows installer in the release, which put it there for you.

The macOS builds are **Developer ID-signed and notarised**, so there's nothing to clear. The
Windows builds are unsigned; plugin files aren't gated the way `.exe` files are, so Resolume
loads them normally, and only the installer trips SmartScreen, once.

### OpenFX hosts (Resolve, Vegas, Nuke, Natron)

Copy `Regauss.ofx.bundle` from the `-ofx-` download into the OpenFX folder and restart the host:

```
macOS    /Library/OFX/Plugins/
Windows  C:\Program Files\Common Files\OFX\Plugins\
Linux    /usr/OFX/Plugins/
```

The OFX build has **no Audio group**, because an OFX host delivers no spectrum, so there's
nothing for it to listen to.

---

## Start here: put a magnet somewhere

**Layout** is where the magnetism is, and it decides everything else. *Speaker Left* (an
unshielded speaker sitting beside the set) is the default because it's the most familiar
failure, and because it's the one the Audio group is built around.

**Magnetisation** is how strongly the shadow mask has taken the field up. It's the control
that makes the effect a stain that builds up rather than a filter: the mask *remembers*, and the
memory is what the coil later clears.

**Wander** moves the magnets. **Interference** and **Frequency** add an alternating field leaking
in from the room. Mains hum is 50 or 60 Hz, and the bar rolling slowly up the picture is what
that looks like.

---

## Deflection and Purity are two controls, and they must be

**Deflection** is how far the field bends a beam (the geometry error). **Purity** is how much
colour error that bend causes.

On a real tube those are set by different hardware: the yoke and the anode voltage for one, the
mask pitch and gun-to-mask distance for the other. Their real ratio is why **a magnet far too weak
to visibly move the geometry will still rotate the colours completely**, which is the commonest
real purity fault there is. Derive either one from the other and that whole region of the effect
becomes unreachable, so they're separate.

**Convergence** is how far apart the three cathodes sit. It's what turns a field *gradient* into
coloured fringes: crank it and every edge grows a rainbow; wind it to nothing and the three beams
move as one and fringe nothing at all.

---

## The Degauss button

**It isn't an animation played over the top.** Pressing it fires a decaying alternating field (a
real automatic degausser is a coil in series with a PTC thermistor, which is why its field dies
away over a second or two rather than switching off), and the mask's stored magnetisation is
walked down by *the same envelope*. The decay is the mechanism, not decoration: demagnetising works
precisely because the applied field passes through every amplitude on its way to zero.

So the button really does clear the state the plugin has built up. The picture is thrown about,
dims and swells while the coil loads the HT, and then the set is clean until it magnetises again
over the **Recovery** time.

That loop (stain builds, degauss, clean, stain builds) is why this is a performance tool rather
than a look. **Coil Sag** is how far the HT drops while the coil pulls, which is what makes
the picture swell; **Duration** and **Intensity** are the coil itself.

It can also fire itself, on an **interval** or on Resolume's **beat** or **bar**.

---

## Audio: the speaker is the field

Set **Audio Drive** above zero and route a source. Nothing twitches until you do.

A speaker's stray field isn't *like* the audio signal; it **is** the audio signal, because the
voice coil current is the music and the magnet assembly leaks it. So the audio doesn't drive a
new effect; it drives the field that was already there, and the lean, the fringing and the colour
stain follow on their own.

**Band** is worded as which driver in the cabinet is doing the leaking, because that's what it
is: Woofer leaks the bass, Tweeter the treble. **Release** is how fast the field falls back after
a peak; the attack is instant. **Trigger Coil** fires a degauss on a transient above
**Threshold**.

One consequence, and it's physics rather than a limitation: **degaussing doesn't stop the audio
stain**. The coil clears what the mask has *stored*; it does nothing about the speaker still
sitting there playing the record. Degauss during a loud passage and the stain returns immediately.

---

## Stacking on somebody else's CRT

Set **Render** to *Interference Only* and (re)gauss applies the magnet and the coil with **no
television of its own**, for layering over
[old-cathode](https://github.com/stoatworks-labs/old-cathode), or over real CRT footage.

Do this rather than stacking two full CRTs. Two shadow masks in a chain is a moiré generator, and
two sets of curvature is a fisheye.

Purity still works in that mode: it uses the mask pitch as an *implied* scale rather than a drawn
one, so the colour stain comes out the right size over whatever tube is underneath.

---

## The rest of the controls

| Group | What it holds |
| --- | --- |
| **Render** | Full CRT, or Interference Only for stacking. |
| **Field** | Layout, Seed, Magnetisation, Wander, Interference, Frequency. |
| **Beam** | Deflection, Purity, Convergence, Overscan. |
| **Degauss** | The button, the Auto schedule, Duration, Intensity, Coil Sag, Recovery. |
| **Tube** | Mask Pattern and Pitch, Scanlines, Line Count, Beam Bloom, Persistence, Halation, Brightness, Contrast. |
| **Geometry** | Curvature, Corner Radius, Perspective, Zoom, Vignette. |
| **Audio** | Audio Drive, Band, Release, Trigger Coil, Threshold. FFGL only. |

From v0.1.8 **Persistence** (the phosphor trail) and the audio **Release** follow the clock.
Resolume renders the same frame again for the preview or a thumbnail, and each of those used to
step them, so the trail got shorter while a panel was open. A repeat render now changes nothing.

Eight factory presets ship with it, from *Speaker Beside It* through *Mains Hum* to *Degauss on
the Bar*. From v0.1.8 the **Preset** control stays on the preset you picked: before, it could drop
to *Custom* on its own when the host repeated a value it had already sent. Now only moving a
control yourself does that.

### Presets in Resolume's own menu

From v0.1.8 Resolume's own preset menu, the dropdown at the top of the effect's panel, has twelve:
the eight factory presets, which also set the Preset control so the two agree, plus four the
control doesn't have. Arena lists *Trinitron, Magnetised* as *Trinitron Magnetised*, because it
drops commas from preset file names; the Preset control keeps its comma.

- *Earth's Field*: the faint, even cast the planet's own field leaves. The Earth's Field layout,
  mild magnetisation, a slot mask.
- *Broadcast Monitor*: a barely-magnetised, flat-faced RGB-stripe monitor with sharp scanlines.
- *Degauss on the Beat*: an automatic degauss on every beat (**Auto** on Beat), shorter and
  lighter than *Degauss on the Bar*.
- *Hum and Wander*: a wandering field with mains interference.

There's nothing to install. The first time Arena or Avenue loads (re)gauss, it writes them into
`Documents/Resolume Arena/Presets/Video Effects/SW (re)gauss/` before Resolume reads that folder,
so they're there on the first launch. They leave **Seed**, **Perspective X** and **Y**, **Zoom**,
the whole **Audio** group and Arena's own Opacity alone. (re)gauss only replaces a preset it wrote
and you haven't changed: edit one and yours stays, delete one and it stays gone. Delete the whole
folder to get them all back. Set `STOATWORKS_ARENA_PRESETS=off` to stop it writing anything.

---

## If it looks wrong

**Nothing is happening.** Magnetisation is at zero, or Layout is set somewhere off the picture.
Raise Magnetisation first: it's the control the others multiply.

**The colours are wrong but the picture is straight.** That's correct: it's what a weak magnet
does to a real tube. Raise **Deflection** if you want the geometry to move too.

**Everything fringes far too hard.** **Convergence** is too high. It exaggerates the gap between
the three cathodes, and the fringing is the gradient seen through that gap.

**The audio does nothing.** **Audio Drive** starts at zero on purpose, so a freshly added
effect doesn't twitch. Check a source is routed as well.

**Degauss doesn't clean it up.** If audio is driving the field, it can't (see Audio above).
Otherwise the **Recovery** time may be short enough that it re-magnetises before you've looked.

**A moiré pattern crawls over everything.** Two shadow masks. Put the upstream plugin's mask away,
or switch this one to *Interference Only*.
