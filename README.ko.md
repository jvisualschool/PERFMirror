# PERF-1 Mirror

[English](README.md) | **한국어**

## M-VAVE FM-1은 무엇인가?

**M-VAVE FM-1**은 27개의 실리콘 건반과 스피커를 갖춘 휴대용 디지털 신시사이저입니다. 건반을 누르면 본체가 주파수 변조(FM) 방식으로 소리를 만듭니다. 한 발진기로 다른 발진기의 주파수를 변화시켜 부드러운 전자피아노 소리부터 금속성 종소리까지 낼 수 있습니다. 기본 펌웨어에는 바로 연주할 수 있는 음색 128개가 들어 있습니다. [M-VAVE FM-1 공식 제품 소개](https://www.cuvave.com/product?id=fm-1)

<img src="web/assets/fm-1-1.webp" width="360" alt="실리콘 건반, 컬러 액정, 조작 노브가 보이는 M-VAVE FM-1 정면">

이 프로젝트에서 FM-1은 **PERF-1** 펌웨어를 실행해 음악을 연주합니다. USB 케이블 하나로 스테레오 오디오와 MIDI 데이터를 Mac에 보냅니다. 오디오는 웹 데모의 음원으로 녹음하고, MIDI 데이터는 **PERF-1 Mirror**가 화면을 그리는 데 사용합니다.

M-VAVE FM-1에서 곡을 연주하면 옆에 놓인 ESP32 화면에도 같은 페이지가 나타납니다. 웹 데모에서는 실제 FM-1으로 녹음한 **HOUSE 04**를 들으며 두 액정의 40개 페이지를 3초씩 둘러볼 수 있습니다.

**[▶ 데모 사이트 열기](https://jvibeschool.org/FM1/PERFMirror/)**

[![FM-1 사진의 액정과 ESP32 액정에 같은 Perform 화면이 표시된 웹 데모](docs/images/demo-desktop.png)](https://jvibeschool.org/FM1/PERFMirror/?t=114.9)

## PERF-1은 무엇인가?

**PERF-1**은 deamonSLINKY가 M-VAVE FM-1용으로 만든 라이브 퍼포먼스 펌웨어입니다. 22개 장르에 10개씩, 총 220개의 피스(piece)가 들어 있습니다. 피스 하나를 골라 재생하면 패드, 베이스, 애시드, 플럭, 드럼 다섯 파트가 함께 연주됩니다. 연주하면서 노브로 음색을 바꾸거나, 드럼 스텝을 편집하거나, 믹서에서 파트별 음량을 조절할 수 있습니다. 이 프로젝트의 기준 버전은 **PERF-1 v1.1.0**입니다. [PERF-1 원본 프로젝트](https://github.com/deamonSLINKY/PERF-1/tree/v1.1.0) / [공식 매뉴얼](https://github.com/deamonSLINKY/PERF-1/blob/v1.1.0/docs/MANUAL.md)

## ESP32-S3는 무엇인가?

**ESP32-S3**는 Espressif가 만든 듀얼 코어 마이크로컨트롤러입니다. 작은 보드에서 프로그램을 실행하고 디스플레이 같은 주변 장치를 제어할 수 있습니다. 여기서 사용한 보드는 **GUITION ESP32-4848S040C_I**입니다. FM-1에서 받은 연주 상태를 해석하고 480×480 LCD에 그리는 역할을 맡습니다. [Espressif ESP32-S3 제품 설명](https://www.espressif.com/en/products/socs/esp32-s3)

## PERF-1 Mirror

| 구분 | 실물 미러 | 브라우저 데모 |
| --- | --- | --- |
| 연주 | 연결된 FM-1에서 지금 연주하는 곡 | 실물 FM-1의 HOUSE 04 스테레오 녹음 |
| 화면 | FM-1의 240×240 페이지를 ESP32의 480×480 LCD에 재구성 | FM-1 사진 속 액정과 ESP32 액정을 SVG로 표시 |
| 조작 | FM-1 노브와 버튼, 또는 등록한 MIDI 컨트롤 | 재생, 일시정지, 페이지 선택, 시간 탐색, 음소거 |
| 화면 갱신 | ESP32가 약 33ms마다 그리기 | 오디오 시계와 디스플레이 주사율에 맞춰 최대 120fps |

아래는 패드 엔벌로프, 애시드 필터, 믹서, FX, Perform, 시각화 화면입니다.

![PERF-1의 대표 화면 여섯 개](검증%20화면.png)

### 화면 갤러리

아래 120장은 검증용 상태를 **실제 ESP32 보드**에 보내고 표시된 480×480 LCD 버퍼에서 저장한 이미지입니다. 각각을 공식 호스트 시뮬레이터의 240×240 기준 화면과 2배 배율로 대조했습니다. **기본 페이지의 사진을 누르면 웹 데모가 그 페이지의 재생 위치에서 열립니다.** 나머지 항목은 사진을 눌러 원본 크기로 볼 수 있습니다.

<details>
<summary>기본 페이지 40장</summary>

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
<summary>FX 뱅크 4장</summary>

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
<summary>FX 편집과 설정 41장</summary>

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
<summary>시각화 10장</summary>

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
<summary>버튼 도움말 14장</summary>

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
<summary>조작 패널과 시작 화면 11장</summary>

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

## 동작 원리와 데이터 전송 방법

```mermaid
flowchart LR
    F["FM-1 / PERF-1"] -->|"USB MIDI: 상태, 노트, 클록"| M["Mac / bridge.py"]
    M -->|"USB 시리얼: 460800 baud"| E["ESP32-S3 / C 렌더러"]
    E -->|"RGB565, 가로와 세로 2배 확대"| D["480×480 LCD"]
```

1. **FM-1 → Mac.** 브리지가 USB MIDI의 SysEx 메시지로 현재 페이지 번호, 장르, 피스, 재생 상태와 176개 파라미터를 읽습니다. MIDI 노트와 클록도 함께 받습니다.
2. **Mac → ESP32.** 브리지는 최근 상태를 약 60ms마다 묶어 USB 시리얼로 전달합니다. 패킷에는 CRC-16 검사용 값이 들어 있습니다. ESP32는 공식 PERF-1의 UI, 시각화, 글꼴로 240×240 화면을 그리고, 픽셀 하나를 2×2로 확대합니다.
3. **어디까지 일치하나요?** 기본 40개 페이지와 주요 노브 값은 본체에서 읽습니다. 파트 미터와 코드는 MIDI 노트로 추정하며, USB에 표시되지 않는 임시 FX 팝업, 도움말, 커서 위치, 시각화 위상은 실물과 다를 수 있습니다.

웹에서는 **음악의 재생 시각**이 기준입니다. 브라우저가 같은 연주에서 기록한 노트, 클록, 상태를 읽고 ESP32용 C 렌더러의 WebAssembly 빌드를 실행합니다. 바뀐 LCD 색상 영역을 SVG 경로로 만들고, 양쪽 액정이 그 경로를 공유합니다. 예를 들어 1분 51초로 이동하면 음악과 두 액정이 함께 Sequencer로 이동합니다. [Sequencer에서 열기](https://jvibeschool.org/FM1/PERFMirror/?t=111) / [웹 렌더러 빌드 안내](web-src/README.md)

## 설치 방법

**웹 데모는 설치 없이 재생할 수 있습니다.** 다음은 macOS에서 실물 FM-1과 ESP32를 연결하는 절차입니다. 준비물은 PERF-1 v1.1.0이 설치된 FM-1, 위 GUITION 보드, 두 장비를 Mac에 연결할 USB 데이터 케이블, Python 3, Arduino CLI입니다.

**FM-1 신형 칩 안내.** 실기 검증에는 **UC25HQ80 플래시 칩**을 탑재한 신형 FM-1을 사용했습니다. 칩 종류는 하드웨어 사양입니다. FM-1에 PERF-1을 처음 설치할 때는 원본 프로젝트에서 해당 칩 지원을 확인하세요. 아래 업로드 명령의 대상은 **ESP32 보드**입니다. [PERF-1 공식 설치 안내](https://deamonslinky.github.io/PERF-1/install/)

**1. 저장소와 Mac 브리지 준비**

```sh
git clone https://github.com/jvisualschool/PERFMirror.git
cd PERFMirror
python3 -m venv .build/venv
source .build/venv/bin/activate
python -m pip install -r requirements.txt
```

**2. ESP32에 미러 앱 설치**

검증한 조합은 ESP32 Arduino core 3.3.3과 GFX Library for Arduino 1.6.5입니다. 다음은 Arduino CLI의 macOS 기본 데이터 디렉터리를 사용하는 예입니다.

```sh
esp_index=https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index --additional-urls "$esp_index"
arduino-cli core install esp32:esp32@3.3.3 --additional-urls "$esp_index"
arduino-cli lib install "GFX Library for Arduino@1.6.5"

export ARDUINO_DATA="$HOME/Library/Arduino15"
./build.sh
arduino-cli board list
```

목록에서 **ESP32의 시리얼 포트**를 확인하고 아래 첫 줄에 지정합니다. 이미 미러 앱이 설치된 보드는 3단계부터 진행하면 됩니다.

```sh
esp_port=/dev/cu.wchusbserial10
esp_board='esp32:esp32:esp32s3:FlashSize=16M,PartitionScheme=huge_app,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=default'
arduino-cli --config-file .build/arduino-cli.yaml upload \
  --fqbn "$esp_board" --port "$esp_port" \
  --input-dir .build/esp .build/source/ScreenMirror
```

**3. 두 장비 연결 후 실시간 미러 시작**

FM-1과 ESP32를 각각 Mac에 연결하고 FM-1에서 PERF-1을 실행합니다. 브리지가 연결되면 ESP32의 `WAITING FOR PERF-1`이 연주 화면으로 바뀝니다. FM-1의 SELECT 노브를 한 칸 돌려 두 액정이 함께 다음 페이지로 넘어가는지 확인하세요.

```sh
python -c 'import mido; print(mido.get_input_names())'
python bridge.py --midi "HYP-1 FM-1" --port "$esp_port"
```

<details>
<summary>렌더러 검증과 화면 저장</summary>

Mac에서 `tools/check.sh`를 실행하면 120개 기준 화면과 비교합니다. 실물 보드를 검사할 때는 브리지 터미널에서 `Ctrl+C`로 시리얼 포트를 비운 뒤 `python bridge.py --test --port "$esp_port"`를 실행합니다. 검사 후 위의 브리지 명령으로 다시 연결합니다.

480×480 PNG 120장을 새로 저장하려면 가상 환경에 Pillow를 설치하고 브리지를 멈춘 상태에서 다음을 실행합니다.

```sh
python -m pip install Pillow
python tools/export_screens.py screens.zip --port "$esp_port"
```

</details>

## 데모 모드 실행 방법

**웹에서 보기.** 데모 사이트를 열고 **▶ 재생**을 누르면 됩니다. HOUSE 04가 흐르는 동안 Tempo부터 Visual까지 40개 페이지가 3초씩, 총 2분간 재생됩니다. 페이지 이름을 누르면 원하는 화면을 선택할 수 있고, 아래 재생 막대를 움직이면 두 액정과 음악이 함께 이동합니다. [▶ 데모 시작](https://jvibeschool.org/FM1/PERFMirror/)

[![휴대폰에서 FM-1과 ESP32의 Sequencer 페이지를 동시에 보는 화면](docs/images/demo-mobile.png)](https://jvibeschool.org/FM1/PERFMirror/?t=112.25)

**실물 장비에서 보기.** 처음 한 번, 공식 설치 페이지의 **Your MIDI map**에서 저장소에 포함된 `fm1/PERF-1 Mirror.perfmap` 파일을 불러온 뒤 **Send to my FM-1**을 누릅니다. 기존 사용자 맵이 있으면 먼저 **Read it from my FM-1**과 **Download .perfmap**으로 보관하세요. 전송 후 FM-1이 재시작됩니다. [MIDI 맵 파일](fm1/PERF-1%20Mirror.perfmap) / [공식 MIDI 맵 전송 페이지](https://deamonslinky.github.io/PERF-1/install/#midimap)

FM-1에서 원하는 곡을 재생하고 Tempo 페이지를 엽니다. 한 터미널에서는 Mac 브리지를 실행해 두고, 저장소 루트에서 두 번째 터미널을 열어 아래 명령을 실행하세요.

```sh
.build/venv/bin/python tools/demo_tour.py --midi "HYP-1 FM-1"
```

스크립트는 MIDI 채널 15에서 SELECT(CC 20), HOME(CC 21), SEQ(CC 22)를 조작합니다. 본체가 보내는 페이지 번호를 확인한 뒤 각 화면을 3초간 유지합니다. 마지막 Visual을 보여주고 Tempo로 돌아옵니다. 중간에 멈추려면 두 번째 터미널에서 `Ctrl+C`를 누르세요.

## 제작자

**Jinho Jung** — PERF-1 Mirror의 ESP32 화면 미러, Mac 브리지, SVG 웹 데모 제작.

원본 PERF-1 펌웨어 제작자는 **deamonSLINKY**입니다. 원본 코드, 글꼴, 기반 프로젝트의 저작자와 라이선스는 저장소에 함께 수록했습니다. [PERF-1](https://github.com/deamonSLINKY/PERF-1) / [저작권 및 라이선스 안내](vendor/perf-1/LICENSING.md)
