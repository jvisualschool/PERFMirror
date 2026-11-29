# PERF-1 Mirror

**English** | [한국어](README.ko.md)

## What is the M-VAVE FM-1?

The **M-VAVE FM-1** is a portable digital synthesizer with 27 silicone keys and a built-in speaker. It makes its own sound using frequency modulation (FM). By using one oscillator to vary the frequency of another, it can produce tones ranging from a mellow electric piano to a ringing metallic bell. The factory firmware comes with 128 presets. [M-VAVE FM-1 product page](https://www.cuvave.com/product?id=fm-1)

<img src="web/assets/fm-1-1.webp" width="360" alt="Front of the M-VAVE FM-1 showing its keys, color screen and control knobs">

In this project, the FM-1 runs **PERF-1** and produces the music. A single USB cable carries the instrument’s stereo audio to the Mac for recording and the MIDI data that **PERF-1 Mirror** uses to draw the display.

When you play a piece on the M-VAVE FM-1, the ESP32 beside it follows the screen on the instrument. In the web demo, you can hear **HOUSE 04**, recorded on a real FM-1, while both displays step through 40 pages at three seconds per page.

**[▶ Open the web demo](https://jvibeschool.org/FM1/PERFMirror/)**

[![The Perform page on both the FM-1 and ESP32 displays in the web demo](docs/images/demo-desktop.png)](https://jvibeschool.org/FM1/PERFMirror/?t=114.9)

## What is PERF-1?

**PERF-1** is live performance firmware for the M-VAVE FM-1, created by deamonSLINKY. It includes 220 pieces across 22 genres, with ten pieces per genre. Each piece brings together pad, bass, acid, pluck and drums. As it plays, you can shape a sound with the knobs, edit individual drum steps or balance the parts in the mixer. PERF-1 Mirror uses **PERF-1 v1.1.0**. [Upstream project](https://github.com/deamonSLINKY/PERF-1/tree/v1.1.0) / [Official manual](https://github.com/deamonSLINKY/PERF-1/blob/v1.1.0/docs/MANUAL.md)

## What is the ESP32-S3?

The **ESP32-S3** is a dual-core microcontroller from Espressif. It runs programs on a small board and can drive peripherals such as displays. This project uses the **GUITION ESP32-4848S040C_I** board to read performance data from the FM-1 and draw the current page on its 480×480 LCD. [Espressif ESP32-S3 product page](https://www.espressif.com/en/products/socs/esp32-s3)

## PERF-1 Mirror

| | Hardware mirror | Browser demo |
| --- | --- | --- |
| Music | The piece currently playing on the connected FM-1 | A stereo recording of HOUSE 04 from the FM-1 |
| Display | Recreates the FM-1’s 240×240 page on the ESP32’s 480×480 LCD | Draws both displays in SVG, with the FM-1 screen set into a photo of the instrument |
| Controls | FM-1 knobs and buttons, or mapped MIDI controls | Play, pause, select a page, seek or mute |
| Refresh | The ESP32 draws roughly every 33 ms | Up to 120 fps, paced by the audio clock and the screen’s refresh rate |

These six screens show the pad envelope, acid filter, mixer, FX, Perform and a visualizer.

![Six PERF-1 screens showing the envelope, filter, mixer, effects, performance and visualizer views](검증%20화면.png)

### Screen gallery

The 120 images below were captured from the 480×480 LCD buffer on a **physical ESP32**. Each image was checked against the corresponding 240×240 reference from the official host simulator, scaled to twice its width and height. **Select a main-page thumbnail to open the web demo at that point in the recording.** Select any other thumbnail to see the full-size capture.

<details>
<summary>40 main pages</summary>

<table>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=0"><img src="docs/images/pages/01-tempo.png" width="160" alt="Tempo"></a><br>01 Tempo</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=3"><img src="docs/images/pages/02-pad.png" width="160" alt="Pad"></a><br>02 Pad</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=6"><img src="docs/images/pages/03-pad-env.png" width="160" alt="Pad env"></a><br>03 Pad env</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=9"><img src="docs/images/pages/04-pad-lfo.png" width="160" alt="Pad LFO"></a><br>04 Pad LFO</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=12"><img src="docs/images/pages/05-chords.png" width="160" alt="Chords"></a><br>05 Chords</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=15"><img src="docs/images/pages/06-progression.png" width="160" alt="Progression"></a><br>06 Progression</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=18"><img src="docs/images/pages/07-bass.png" width="160" alt="Bass"></a><br>07 Bass</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=21"><img src="docs/images/pages/08-bass-env.png" width="160" alt="Bass env"></a><br>08 Bass env</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=24"><img src="docs/images/pages/09-bass-lfo.png" width="160" alt="Bass LFO"></a><br>09 Bass LFO</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=27"><img src="docs/images/pages/10-bass-line.png" width="160" alt="Bass line"></a><br>10 Bass line</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=30"><img src="docs/images/pages/11-bass-steps.png" width="160" alt="Bass steps"></a><br>11 Bass steps</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=33"><img src="docs/images/pages/12-bass-answer.png" width="160" alt="Bass answer"></a><br>12 Bass answer</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=36"><img src="docs/images/pages/13-acid.png" width="160" alt="Acid"></a><br>13 Acid</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=39"><img src="docs/images/pages/14-acid-env.png" width="160" alt="Acid env"></a><br>14 Acid env</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=42"><img src="docs/images/pages/15-acid-line.png" width="160" alt="Acid line"></a><br>15 Acid line</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=45"><img src="docs/images/pages/16-acid-answer.png" width="160" alt="Acid answer"></a><br>16 Acid answer</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=48"><img src="docs/images/pages/17-acid-steps.png" width="160" alt="Acid steps"></a><br>17 Acid steps</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=51"><img src="docs/images/pages/18-pluck.png" width="160" alt="Pluck"></a><br>18 Pluck</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=54"><img src="docs/images/pages/19-pluck-2.png" width="160" alt="Pluck 2"></a><br>19 Pluck 2</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=57"><img src="docs/images/pages/20-deja-vu.png" width="160" alt="Deja vu"></a><br>20 Deja vu</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=60"><img src="docs/images/pages/21-pluck-steps.png" width="160" alt="Pluck steps"></a><br>21 Pluck steps</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=63"><img src="docs/images/pages/22-drums.png" width="160" alt="Drums"></a><br>22 Drums</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=66"><img src="docs/images/pages/23-links.png" width="160" alt="Links"></a><br>23 Links</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=69"><img src="docs/images/pages/24-kit.png" width="160" alt="Kit"></a><br>24 Kit</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=72"><img src="docs/images/pages/25-drum-drift.png" width="160" alt="Drum drift"></a><br>25 Drum drift</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=75"><img src="docs/images/pages/26-groove.png" width="160" alt="Groove"></a><br>26 Groove</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=78"><img src="docs/images/pages/27-steps.png" width="160" alt="Steps"></a><br>27 Steps</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=81"><img src="docs/images/pages/28-feel.png" width="160" alt="Feel"></a><br>28 Feel</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=84"><img src="docs/images/pages/29-phrase.png" width="160" alt="Phrase"></a><br>29 Phrase</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=87"><img src="docs/images/pages/30-space.png" width="160" alt="Space"></a><br>30 Space</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=90"><img src="docs/images/pages/31-reverb.png" width="160" alt="Reverb"></a><br>31 Reverb</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=93"><img src="docs/images/pages/32-comp-limit.png" width="160" alt="Comp/Limit"></a><br>32 Comp/Limit</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=96"><img src="docs/images/pages/33-mixer.png" width="160" alt="Mixer"></a><br>33 Mixer</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=99"><img src="docs/images/pages/34-global.png" width="160" alt="Global"></a><br>34 Global</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=102"><img src="docs/images/pages/35-set-list.png" width="160" alt="Set list"></a><br>35 Set list</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=105"><img src="docs/images/pages/36-code.png" width="160" alt="Code"></a><br>36 Code</td>
</tr>
<tr>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=108"><img src="docs/images/pages/37-jam.png" width="160" alt="Jam"></a><br>37 Jam</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=111"><img src="docs/images/pages/38-sequencer.png" width="160" alt="Sequencer"></a><br>38 Sequencer</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=114"><img src="docs/images/pages/39-perform.png" width="160" alt="Perform"></a><br>39 Perform</td>
<td align="center"><a href="https://jvibeschool.org/FM1/PERFMirror/?t=117"><img src="docs/images/pages/40-visual.png" width="160" alt="Visual"></a><br>40 Visual</td>
</tr>
</table>

</details>

<details>
<summary>4 FX banks</summary>

<table>
<tr>
<td align="center"><a href="docs/images/fx-banks/01-fx.png"><img src="docs/images/fx-banks/01-fx.png" width="160" alt="FX"></a><br>01 FX</td>
<td align="center"><a href="docs/images/fx-banks/02-beat-fx.png"><img src="docs/images/fx-banks/02-beat-fx.png" width="160" alt="Beat FX"></a><br>02 Beat FX</td>
<td align="center"><a href="docs/images/fx-banks/03-flex-beat.png"><img src="docs/images/fx-banks/03-flex-beat.png" width="160" alt="Flex Beat"></a><br>03 Flex Beat</td>
<td align="center"><a href="docs/images/fx-banks/04-dj-snips.png"><img src="docs/images/fx-banks/04-dj-snips.png" width="160" alt="DJ Snips"></a><br>04 DJ Snips</td>
</tr>
</table>

</details>

<details>
<summary>41 FX editors and settings pages</summary>

<table>
<tr>
<td align="center"><a href="docs/images/fx-editors/01-gate.png"><img src="docs/images/fx-editors/01-gate.png" width="160" alt="GATE"></a><br>01 GATE</td>
<td align="center"><a href="docs/images/fx-editors/02-phaser.png"><img src="docs/images/fx-editors/02-phaser.png" width="160" alt="PHASER"></a><br>02 PHASER</td>
<td align="center"><a href="docs/images/fx-editors/03-flanger.png"><img src="docs/images/fx-editors/03-flanger.png" width="160" alt="FLANGER"></a><br>03 FLANGER</td>
<td align="center"><a href="docs/images/fx-editors/04-vinyl.png"><img src="docs/images/fx-editors/04-vinyl.png" width="160" alt="VINYL"></a><br>04 VINYL</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/05-tape.png"><img src="docs/images/fx-editors/05-tape.png" width="160" alt="TAPE"></a><br>05 TAPE</td>
<td align="center"><a href="docs/images/fx-editors/06-roll.png"><img src="docs/images/fx-editors/06-roll.png" width="160" alt="ROLL"></a><br>06 ROLL</td>
<td align="center"><a href="docs/images/fx-editors/07-pump.png"><img src="docs/images/fx-editors/07-pump.png" width="160" alt="PUMP"></a><br>07 PUMP</td>
<td align="center"><a href="docs/images/fx-editors/08-riser.png"><img src="docs/images/fx-editors/08-riser.png" width="160" alt="RISER"></a><br>08 RISER</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/09-scatter.png"><img src="docs/images/fx-editors/09-scatter.png" width="160" alt="SCATTER"></a><br>09 SCATTER</td>
<td align="center"><a href="docs/images/fx-editors/10-brake.png"><img src="docs/images/fx-editors/10-brake.png" width="160" alt="BRAKE"></a><br>10 BRAKE</td>
<td align="center"><a href="docs/images/fx-editors/11-halftime.png"><img src="docs/images/fx-editors/11-halftime.png" width="160" alt="HALFTIME"></a><br>11 HALFTIME</td>
<td align="center"><a href="docs/images/fx-editors/12-sweep.png"><img src="docs/images/fx-editors/12-sweep.png" width="160" alt="SWEEP"></a><br>12 SWEEP</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/13-scratch.png"><img src="docs/images/fx-editors/13-scratch.png" width="160" alt="SCRATCH"></a><br>13 SCRATCH</td>
<td align="center"><a href="docs/images/fx-editors/14-freeze.png"><img src="docs/images/fx-editors/14-freeze.png" width="160" alt="FREEZE"></a><br>14 FREEZE</td>
<td align="center"><a href="docs/images/fx-editors/15-rv-swell.png"><img src="docs/images/fx-editors/15-rv-swell.png" width="160" alt="RV SWELL"></a><br>15 RV SWELL</td>
<td align="center"><a href="docs/images/fx-editors/16-ring-mod.png"><img src="docs/images/fx-editors/16-ring-mod.png" width="160" alt="RING MOD"></a><br>16 RING MOD</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/17-auto-dj.png"><img src="docs/images/fx-editors/17-auto-dj.png" width="160" alt="AUTO DJ"></a><br>17 AUTO DJ</td>
<td align="center"><a href="docs/images/fx-editors/18-settings.png"><img src="docs/images/fx-editors/18-settings.png" width="160" alt="SETTINGS"></a><br>18 SETTINGS</td>
<td align="center"><a href="docs/images/fx-editors/19-flex.png"><img src="docs/images/fx-editors/19-flex.png" width="160" alt="FLEX"></a><br>19 FLEX</td>
<td align="center"><a href="docs/images/fx-editors/20-snips.png"><img src="docs/images/fx-editors/20-snips.png" width="160" alt="SNIPS"></a><br>20 SNIPS</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/21-talk.png"><img src="docs/images/fx-editors/21-talk.png" width="160" alt="TALK"></a><br>21 TALK</td>
<td align="center"><a href="docs/images/fx-editors/22-wah.png"><img src="docs/images/fx-editors/22-wah.png" width="160" alt="WAH"></a><br>22 WAH</td>
<td align="center"><a href="docs/images/fx-editors/23-repeat.png"><img src="docs/images/fx-editors/23-repeat.png" width="160" alt="REPEAT"></a><br>23 REPEAT</td>
<td align="center"><a href="docs/images/fx-editors/24-usb-midi.png"><img src="docs/images/fx-editors/24-usb-midi.png" width="160" alt="USB &amp; MIDI"></a><br>24 USB &amp; MIDI</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/25-set.png"><img src="docs/images/fx-editors/25-set.png" width="160" alt="SET"></a><br>25 SET</td>
<td align="center"><a href="docs/images/fx-editors/26-midi-in.png"><img src="docs/images/fx-editors/26-midi-in.png" width="160" alt="MIDI IN"></a><br>26 MIDI IN</td>
<td align="center"><a href="docs/images/fx-editors/27-filters.png"><img src="docs/images/fx-editors/27-filters.png" width="160" alt="FILTERS"></a><br>27 FILTERS</td>
<td align="center"><a href="docs/images/fx-editors/28-filter.png"><img src="docs/images/fx-editors/28-filter.png" width="160" alt="FILTER"></a><br>28 FILTER</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/29-delay.png"><img src="docs/images/fx-editors/29-delay.png" width="160" alt="DELAY"></a><br>29 DELAY</td>
<td align="center"><a href="docs/images/fx-editors/30-phase.png"><img src="docs/images/fx-editors/30-phase.png" width="160" alt="PHASE"></a><br>30 PHASE</td>
<td align="center"><a href="docs/images/fx-editors/31-screen.png"><img src="docs/images/fx-editors/31-screen.png" width="160" alt="SCREEN"></a><br>31 SCREEN</td>
<td align="center"><a href="docs/images/fx-editors/32-sample.png"><img src="docs/images/fx-editors/32-sample.png" width="160" alt="SAMPLE"></a><br>32 SAMPLE</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/33-scream.png"><img src="docs/images/fx-editors/33-scream.png" width="160" alt="SCREAM"></a><br>33 SCREAM</td>
<td align="center"><a href="docs/images/fx-editors/34-auto-fx.png"><img src="docs/images/fx-editors/34-auto-fx.png" width="160" alt="AUTO FX"></a><br>34 AUTO FX</td>
<td align="center"><a href="docs/images/fx-editors/35-sound.png"><img src="docs/images/fx-editors/35-sound.png" width="160" alt="SOUND"></a><br>35 SOUND</td>
<td align="center"><a href="docs/images/fx-editors/36-chorus.png"><img src="docs/images/fx-editors/36-chorus.png" width="160" alt="CHORUS"></a><br>36 CHORUS</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/37-link.png"><img src="docs/images/fx-editors/37-link.png" width="160" alt="LINK"></a><br>37 LINK</td>
<td align="center"><a href="docs/images/fx-editors/38-resonator.png"><img src="docs/images/fx-editors/38-resonator.png" width="160" alt="RESONATOR"></a><br>38 RESONATOR</td>
<td align="center"><a href="docs/images/fx-editors/39-returns.png"><img src="docs/images/fx-editors/39-returns.png" width="160" alt="RETURNS"></a><br>39 RETURNS</td>
<td align="center"><a href="docs/images/fx-editors/40-snip-land.png"><img src="docs/images/fx-editors/40-snip-land.png" width="160" alt="SNIP LAND"></a><br>40 SNIP LAND</td>
</tr>
<tr>
<td align="center"><a href="docs/images/fx-editors/41-jam.png"><img src="docs/images/fx-editors/41-jam.png" width="160" alt="JAM"></a><br>41 JAM</td>
</tr>
</table>

</details>

<details>
<summary>10 visualizers</summary>

<table>
<tr>
<td align="center"><a href="docs/images/visualizers/01-plasma.png"><img src="docs/images/visualizers/01-plasma.png" width="160" alt="PLASMA"></a><br>01 PLASMA</td>
<td align="center"><a href="docs/images/visualizers/02-kaleido.png"><img src="docs/images/visualizers/02-kaleido.png" width="160" alt="KALEIDO"></a><br>02 KALEIDO</td>
<td align="center"><a href="docs/images/visualizers/03-bars.png"><img src="docs/images/visualizers/03-bars.png" width="160" alt="BARS"></a><br>03 BARS</td>
<td align="center"><a href="docs/images/visualizers/04-flux.png"><img src="docs/images/visualizers/04-flux.png" width="160" alt="FLUX"></a><br>04 FLUX</td>
</tr>
<tr>
<td align="center"><a href="docs/images/visualizers/05-disco.png"><img src="docs/images/visualizers/05-disco.png" width="160" alt="DISCO"></a><br>05 DISCO</td>
<td align="center"><a href="docs/images/visualizers/06-life.png"><img src="docs/images/visualizers/06-life.png" width="160" alt="LIFE"></a><br>06 LIFE</td>
<td align="center"><a href="docs/images/visualizers/07-orbit.png"><img src="docs/images/visualizers/07-orbit.png" width="160" alt="ORBIT"></a><br>07 ORBIT</td>
<td align="center"><a href="docs/images/visualizers/08-trip.png"><img src="docs/images/visualizers/08-trip.png" width="160" alt="TRIP"></a><br>08 TRIP</td>
</tr>
<tr>
<td align="center"><a href="docs/images/visualizers/09-theory.png"><img src="docs/images/visualizers/09-theory.png" width="160" alt="THEORY"></a><br>09 THEORY</td>
<td align="center"><a href="docs/images/visualizers/10-auto.png"><img src="docs/images/visualizers/10-auto.png" width="160" alt="AUTO"></a><br>10 AUTO</td>
</tr>
</table>

</details>

<details>
<summary>14 button help screens</summary>

<table>
<tr>
<td align="center"><a href="docs/images/help/01-fx.png"><img src="docs/images/help/01-fx.png" width="160" alt="FX"></a><br>01 FX</td>
<td align="center"><a href="docs/images/help/02-sel.png"><img src="docs/images/help/02-sel.png" width="160" alt="SEL"></a><br>02 SEL</td>
<td align="center"><a href="docs/images/help/03-env.png"><img src="docs/images/help/03-env.png" width="160" alt="ENV"></a><br>03 ENV</td>
<td align="center"><a href="docs/images/help/04-lfo.png"><img src="docs/images/help/04-lfo.png" width="160" alt="LFO"></a><br>04 LFO</td>
</tr>
<tr>
<td align="center"><a href="docs/images/help/05-edit.png"><img src="docs/images/help/05-edit.png" width="160" alt="EDIT"></a><br>05 EDIT</td>
<td align="center"><a href="docs/images/help/06-glo.png"><img src="docs/images/help/06-glo.png" width="160" alt="GLO"></a><br>06 GLO</td>
<td align="center"><a href="docs/images/help/07-home.png"><img src="docs/images/help/07-home.png" width="160" alt="HOME"></a><br>07 HOME</td>
<td align="center"><a href="docs/images/help/08-save.png"><img src="docs/images/help/08-save.png" width="160" alt="SAVE"></a><br>08 SAVE</td>
</tr>
<tr>
<td align="center"><a href="docs/images/help/09-arp.png"><img src="docs/images/help/09-arp.png" width="160" alt="ARP"></a><br>09 ARP</td>
<td align="center"><a href="docs/images/help/10-seq.png"><img src="docs/images/help/10-seq.png" width="160" alt="SEQ"></a><br>10 SEQ</td>
<td align="center"><a href="docs/images/help/11-play.png"><img src="docs/images/help/11-play.png" width="160" alt="PLAY"></a><br>11 PLAY</td>
<td align="center"><a href="docs/images/help/12-rec.png"><img src="docs/images/help/12-rec.png" width="160" alt="REC"></a><br>12 REC</td>
</tr>
<tr>
<td align="center"><a href="docs/images/help/13-oct.png"><img src="docs/images/help/13-oct.png" width="160" alt="OCT-"></a><br>13 OCT-</td>
<td align="center"><a href="docs/images/help/14-oct.png"><img src="docs/images/help/14-oct.png" width="160" alt="OCT+"></a><br>14 OCT+</td>
</tr>
</table>

</details>

<details>
<summary>11 control overlays and startup screens</summary>

<table>
<tr>
<td align="center"><a href="docs/images/panel/01-shift.png"><img src="docs/images/panel/01-shift.png" width="160" alt="Shift"></a><br>01 Shift</td>
<td align="center"><a href="docs/images/panel/02-mix.png"><img src="docs/images/panel/02-mix.png" width="160" alt="Mix"></a><br>02 Mix</td>
<td align="center"><a href="docs/images/panel/03-zoom-k1.png"><img src="docs/images/panel/03-zoom-k1.png" width="160" alt="Zoom K1"></a><br>03 Zoom K1</td>
<td align="center"><a href="docs/images/panel/04-zoom-k2.png"><img src="docs/images/panel/04-zoom-k2.png" width="160" alt="Zoom K2"></a><br>04 Zoom K2</td>
</tr>
<tr>
<td align="center"><a href="docs/images/panel/05-zoom-k3.png"><img src="docs/images/panel/05-zoom-k3.png" width="160" alt="Zoom K3"></a><br>05 Zoom K3</td>
<td align="center"><a href="docs/images/panel/06-zoom-k4.png"><img src="docs/images/panel/06-zoom-k4.png" width="160" alt="Zoom K4"></a><br>06 Zoom K4</td>
<td align="center"><a href="docs/images/panel/07-remote-waiting.png"><img src="docs/images/panel/07-remote-waiting.png" width="160" alt="Remote Waiting"></a><br>07 Remote Waiting</td>
<td align="center"><a href="docs/images/panel/08-remote-connected.png"><img src="docs/images/panel/08-remote-connected.png" width="160" alt="Remote Connected"></a><br>08 Remote Connected</td>
</tr>
<tr>
<td align="center"><a href="docs/images/panel/09-boot-redtailworks.png"><img src="docs/images/panel/09-boot-redtailworks.png" width="160" alt="Boot RedtailWorks"></a><br>09 Boot RedtailWorks</td>
<td align="center"><a href="docs/images/panel/10-boot-perf-1.png"><img src="docs/images/panel/10-boot-perf-1.png" width="160" alt="Boot PERF-1"></a><br>10 Boot PERF-1</td>
<td align="center"><a href="docs/images/panel/11-screensaver.png"><img src="docs/images/panel/11-screensaver.png" width="160" alt="Screensaver"></a><br>11 Screensaver</td>
</tr>
</table>

</details>

## How it works and how data travels

```mermaid
flowchart LR
    F["FM-1 / PERF-1"] -->|"State, notes and clock over USB MIDI"| M["Mac / bridge.py"]
    M -->|"USB serial at 460800 baud"| E["ESP32-S3 / C renderer"]
    E -->|"RGB565 pixels at 2× scale"| D["480×480 LCD"]
```

1. **FM-1 to Mac.** The bridge reads the current page, genre, piece, playback state and 176 parameters from USB MIDI System Exclusive (SysEx) messages. It also receives MIDI notes and clock ticks.
2. **Mac to ESP32.** About every 60 ms, the bridge sends the latest state over USB serial in packets with a CRC-16 checksum. The ESP32 uses the original PERF-1 interface, visualizer code and fonts to draw the 240×240 page. Each source pixel fills a 2×2 block on the LCD.
3. **What the mirror can reproduce.** The FM-1 reports all 40 main page numbers and the main knob values. The mirror estimates part levels and chords from MIDI notes. Temporary FX pop-ups, help screens, cursor positions and the phase of a visualizer animation can differ when the FM-1 does not report them over USB.

In the browser, **audio playback time** drives both displays. A WebAssembly build of the ESP32’s C renderer reads the notes, clock ticks and state captured during the same performance. The browser converts the LCD regions that change into SVG paths shared by both screens. Seek to 1:51, for example, and both displays jump to Sequencer at the corresponding point in the music. [Open at Sequencer](https://jvibeschool.org/FM1/PERFMirror/?t=111) / [Build the web renderer](web-src/README.md)

## Installation

**The web demo runs without installation.** To set up the hardware mirror on macOS, you’ll need an FM-1 running PERF-1 v1.1.0, the GUITION board listed above, a USB data cable for each device, Python 3 and Arduino CLI.

**FM-1 hardware revision.** This project was tested on a newer FM-1 with the **UC25HQ80 flash chip**. The chip type is a hardware specification. If you are installing PERF-1 on the instrument for the first time, check upstream support for your chip. The upload command below targets the **ESP32 board**. [Official PERF-1 installer](https://deamonslinky.github.io/PERF-1/install/)

**1. Set up the repository and Mac bridge**

```sh
git clone https://github.com/jvisualschool/PERFMirror.git
cd PERFMirror
python3 -m venv .build/venv
source .build/venv/bin/activate
python -m pip install -r requirements.txt
```

**2. Install the mirror app on the ESP32**

The tested versions are ESP32 Arduino core 3.3.3 and GFX Library for Arduino 1.6.5. These commands assume the default Arduino CLI data directory on macOS.

```sh
esp_index=https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index --additional-urls "$esp_index"
arduino-cli core install esp32:esp32@3.3.3 --additional-urls "$esp_index"
arduino-cli lib install "GFX Library for Arduino@1.6.5"

export ARDUINO_DATA="$HOME/Library/Arduino15"
./build.sh
arduino-cli board list
```

Find the **ESP32’s serial port** in the board list and set `esp_port` to that address below. If your ESP32 already has the mirror app installed, continue with step 3.

```sh
esp_port=/dev/cu.wchusbserial10
esp_board='esp32:esp32:esp32s3:FlashSize=16M,PartitionScheme=huge_app,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=default'
arduino-cli --config-file .build/arduino-cli.yaml upload \
  --fqbn "$esp_board" --port "$esp_port" \
  --input-dir .build/esp .build/source/ScreenMirror
```

**3. Connect both devices and start mirroring**

Connect each device to the Mac and start PERF-1 on the FM-1. Once the bridge connects, the ESP32 replaces `WAITING FOR PERF-1` with the current page. Turn the FM-1’s SELECT knob one click to check that both displays advance together.

```sh
python -c 'import mido; print(mido.get_input_names())'
python bridge.py --midi "HYP-1 FM-1" --port "$esp_port"
```

<details>
<summary>Verify the renderer and save screen captures</summary>

On the Mac, run `tools/check.sh` to compare the renderer against 120 reference screens. To test the physical board, press `Ctrl+C` in the bridge terminal to free the serial port, then run `python bridge.py --test --port "$esp_port"`. After the test, run the bridge command above to reconnect.

To save a fresh set of 120 PNGs at 480×480, stop the bridge and run the following commands in the virtual environment.

```sh
python -m pip install Pillow
python tools/export_screens.py screens.zip --port "$esp_port"
```

</details>

## Running demo mode

**In the browser.** Open the demo and press **▶ Play**. As HOUSE 04 plays, both displays visit each page for three seconds, from Tempo through Visual, for a total of two minutes. Select the page name to jump to another screen, or drag the playback bar to move the music and both displays together. [▶ Open the demo](https://jvibeschool.org/FM1/PERFMirror/)

[![Mobile demo showing the Sequencer page on both the FM-1 and the ESP32](docs/images/demo-mobile.png)](https://jvibeschool.org/FM1/PERFMirror/?t=112.25)

**On the hardware.** For the initial setup, open **Your MIDI map** on the official installer page, load the included `fm1/PERF-1 Mirror.perfmap` file and select **Send to my FM-1**. If you already have a custom map, save a copy first with **Read it from my FM-1** and **Download .perfmap**. The FM-1 restarts after the transfer. [MIDI map file](fm1/PERF-1%20Mirror.perfmap) / [Official MIDI map installer](https://deamonslinky.github.io/PERF-1/install/#midimap)

Start a piece on the FM-1 and open the Tempo page. Leave the Mac bridge running in one terminal. In a second terminal, run the following command from the repository root.

```sh
.build/venv/bin/python tools/demo_tour.py --midi "HYP-1 FM-1"
```

The script operates SELECT (CC 20), HOME (CC 21) and SEQ (CC 22) on MIDI channel 15. It waits for the FM-1 to confirm each page, holds it for three seconds and returns to Tempo after the final Visual page. To stop early, press `Ctrl+C` in the second terminal.

## Credits

**Jinho Jung** created the ESP32 display mirror, Mac bridge and SVG web demo.

**deamonSLINKY** created the original PERF-1 firmware. Credits and licenses for the upstream code, fonts and underlying projects are included in the repository. [PERF-1](https://github.com/deamonSLINKY/PERF-1) / [Credits and licenses](vendor/perf-1/LICENSING.md)
