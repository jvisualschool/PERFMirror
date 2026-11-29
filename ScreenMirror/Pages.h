#pragma once
// Generated from PERF-1 v1.1.0 via tools/generate_pages.py.
struct Parameter { const char *const *names; uint8_t count; int16_t low, high; };
struct Knob { const char *label; int16_t parameter; };
struct Page { const char *name; Knob knobs[4]; };
constexpr const char *Values10[] = {"Rhodes", "Voices", "Strings", "Glass", "Organ", "Warm", "Stabs", "Dark", "Dub", "Trance", "Poly", "Hollow", "Pings", "Hits", "Rave", "Sine", "Ooh", "Wurli", "Mallet", "Brass", "Fat", "Pluck", "Chapel", "Air"};
constexpr const char *Values16[] = {"1/4", "1/2", "1 bar", "2 bars", "4 bars", "8 bars", "16 bars", "32 bars", "1/8", "1/8T", "1/16", "1/16T", "1/4T", "1/8.", "1/4.", "1/2."};
constexpr const char *Values18[] = {"Sine", "Triangle", "Saw", "Square", "S&H", "Drift"};
constexpr const char *Values19[] = {"Filter", "Level", "Pan", "Pitch", "Acid cut", "Acid reso", "Echo time", "Punch cut"};
constexpr const char *Values20[] = {"Mint", "Clean", "Light", "Used", "Worn", "Scratched", "Dusty", "Trashed"};
constexpr const char *Values21[] = {"2nd", "3rd", "4th", "5th", "6th", "7th", "8th", "Drift"};
constexpr const char *Values23[] = {"-3", "-2", "-1", "0", "+1", "+2", "+3"};
constexpr const char *Values26[] = {"Chord", "1 bar", "2 bars", "4 bars", "8 bars", "Off"};
constexpr const char *Values30[] = {"1/4", "1/2", "1 bar", "2 bars", "4 bars", "8 bars", "16 bars", "32 bars", "1/8", "1/8T", "1/16", "1/16T", "1/4T", "1/8.", "1/4.", "1/2."};
constexpr const char *Values32[] = {"Sine", "Triangle", "Saw", "Square", "S&H", "Drift"};
constexpr const char *Values33[] = {"Cutoff", "Pitch", "Level", "Drive", "Reso", "Acid cut", "Acid reso", "Echo time"};
constexpr const char *Values40[] = {"Saw", "Square", "Driven", "Sync", "Pluck", "PWM", "Chip", "Sub", "Trance", "Bleep", "Fifth", "Bell", "Organ", "Laser", "Fold", "Soft", "Marimba", "E.Piano", "Kalimba", "Brass", "Gong", "Clav", "Vibes", "Digital", "Super", "CZ", "Mini", "Hyper", "CZ Pulse", "CZ Bell", "Lead"};
constexpr const char *Values43[] = {"1 oct", "2 oct", "3 oct"};
constexpr const char *Values45[] = {"-3", "-2", "-1", "0", "+1", "+2", "+3"};
constexpr const char *Values48[] = {"1", "2", "3", "4", "5", "6"};
constexpr const char *Values68[] = {"1/8", "3/16", "1/4", "1/4.", "1/2", "1 bar"};
constexpr const char *Values71[] = {"C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"};
constexpr const char *Values72[] = {"Ionian", "Dorian", "Phrygian", "Lydian", "Mixolyd.", "Aeolian", "Pent maj", "Pent min", "Locrian", "Harm.min", "Mel.min", "Phr.dom", "Hung.min", "Dbl.harm"};
constexpr const char *Values74[] = {"Off", "On"};
constexpr const char *Values75[] = {"Console", "Imp", "Synth", "Acid", "Ice", "Ember", "Phosphor"};
constexpr const char *Values76[] = {"Bar", "Loop"};
constexpr const char *Values77[] = {"Off", "On"};
constexpr const char *Values81[] = {"Off", "Clock"};
constexpr const char *Values82[] = {"-3", "-2", "-1", "0", "+1", "+2", "+3"};
constexpr const char *Values83[] = {"-3", "-2", "-1", "0", "+1", "+2", "+3"};
constexpr const char *Values84[] = {"Saws", "Warm", "Grit", "Dirty", "Reese", "Pulse", "FM", "Organ", "Rumble", "Sub", "Square", "Hoover", "Fifths", "Metal", "Sync", "Bright", "Wub", "Bite", "Solid", "Growl", "Gnarl", "Wide", "Power", "Air"};
constexpr const char *Values85[] = {"Hypno", "House", "Techno", "Acid", "Break", "Minimal", "Hard", "808", "Dusty", "Heavy", "909", "Electro", "DnB", "Trap", "Boom", "Ride", "Snap", "606", "Gabber", "Linn", "Shaker", "Machine", "Boombap", "Empty 1", "Empty 2", "Empty 3"};
constexpr const char *Values86[] = {"Hypno", "House", "Techno", "Acid", "Break", "Minimal", "Hard", "808", "Dusty", "Heavy", "909", "Electro", "DnB", "Trap", "Boom", "Ride", "Snap", "606", "Gabber", "Linn", "Shaker", "Machine", "Boombap", "Empty 1", "Empty 2", "Empty 3"};
constexpr const char *Values87[] = {"Hypno", "House", "Techno", "Acid", "Break", "Minimal", "Hard", "808", "Dusty", "Heavy", "909", "Electro", "DnB", "Trap", "Boom", "Ride", "Snap", "606", "Gabber", "Linn", "Shaker", "Machine", "Boombap", "Empty 1", "Empty 2", "Empty 3"};
constexpr const char *Values88[] = {"Hypno", "House", "Techno", "Acid", "Break", "Minimal", "Hard", "808", "Dusty", "Heavy", "909", "Electro", "DnB", "Trap", "Boom", "Ride", "Snap", "606", "Gabber", "Linn", "Shaker", "Machine", "Boombap", "Empty 1", "Empty 2", "Empty 3"};
constexpr const char *Values92[] = {"Auto", "Triads", "7ths", "9ths", "Sus", "Dub", "Fourths", "11ths"};
constexpr const char *Values93[] = {"Close", "Open"};
constexpr const char *Values94[] = {"Off", "Next", "Random"};
constexpr const char *Values95[] = {"Chord", "4 bars", "8 bars", "16 bars", "32 bars", "64 bars"};
constexpr const char *Values96[] = {"1-2", "1-3", "1-4", "1-5", "1-6"};
constexpr const char *Values97[] = {"Off", "Shift", "Morph"};
constexpr const char *Values99[] = {"Pluck", "Marimba", "E.Piano", "Kalimba", "Bell", "Vibes", "Gong", "Clav", "Digital", "Brass", "Bleep", "Glass", "MF EPRHOD1", "WINEGLASS", "SMOOTHBASS", "FULL-BRASS", "EASY DXPAD", "FLUTEMRMBA", "DRAWBARS", "GITARA AKU", "ROLAND BRS", "SOLID BASS", "TEMPLEBELL", "DX MARIMBA", "CLAVINET", "SOFTSTRNGS", "SHIMMERPAD", "SKY SYNC", "HARFA LSR", "DX KALIMBA", "FLUTE BLOW", "STEEL PANS", "MOOGBASS", "TUBUL-BELL", "PEDALSTEEL", "CHOR.STRAT", "GUITARDAMP", "AXE", "SLAPS", "MFSYNBRASS", "SAXOPHONE", "SOLO TRPT", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "(empty)", "WURLITZER", "TF-RHODES", "REAL GRAND", "ARCTICKEYS", "HARPSICHORD", "MAGICM1ORG", "ACCORDION", "Farfisa1", "PROPHET", "JUNO 106 7", "OBOE", "Saw3Op", "SquarePWM", "Techno2", "TSQR DECAY", "CS 80", "ANALOG 1", "PAN PIPE", "ANGEL VOX", "Fairlt.Vox", "WD SQ BASS", "KOTO", "CIMBALOM", "Femalevibe", "BANJO", "DOUG22PICK", "SITAR VIII", "NEUTRNPLUK", "ETH. STAB", "SHORTHORNS"};
constexpr const char *Values103[] = {"Up", "Down", "Up-down", "Random", "Skip", "Thirds"};
constexpr const char *Values104[] = {"1/4", "3/16", "1/8", "1/16"};
constexpr const char *Values123[] = {"Plate", "Shimmer", "Gated"};
constexpr const char *Values128[] = {"Off", "1.5:1", "2:1", "3:1", "4:1", "6:1", "10:1"};
constexpr const char *Values144[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values145[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values146[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values147[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values148[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values149[] = {"Follow", "Pat 1", "Pat 2", "Pat 3", "Pat 4", "Pat 5", "Pat 6"};
constexpr const char *Values150[] = {"Off", "2", "4", "8", "2 ~", "4 ~", "8 ~"};
constexpr const char *Values151[] = {"Off", "Off", "Off", "Off", "Off", "Oct -2", "Oct -", "Oct =", "Oct +", "Oct +2", "5th -2", "5th -", "5th =", "5th +", "5th +2", "3rd -2", "3rd -", "3rd =", "3rd +", "3rd +2", "Mirr -2", "Mirr -", "Mirr =", "Mirr +", "Mirr +2", "Rev -2", "Rev -", "Rev =", "Rev +", "Rev +2", "Rot -2", "Rot -", "Rot =", "Rot +", "Rot +2", "Spar -2", "Spar -", "Spar =", "Spar +", "Spar +2", "Acc -2", "Acc -", "Acc =", "Acc +", "Acc +2"};
constexpr const char *Values152[] = {"Hold", "Root", "Kick", "Eighths", "Off-beat", "Walk", "Riff", "Octaves", "Two-step", "One-drop", "Log drum", "Skippy", "Funk", "Big beat", "Dub", "Gallop", "Steps", "Rolling", "Tresillo", "Push", "Bounce"};
constexpr const char *Values157[] = {"4", "8", "16", "32"};
constexpr const char *Values159[] = {"All", "Notes", "Rhythm", "Accents"};
constexpr const char *Values160[] = {"Auto", "Hold", "Off-beat", "On-beat", "3-3-2", "Charlesto", "Syncop", "Sparse", "Eighths"};
constexpr const char *Values164[] = {"Off", "12", "1112", "1123", "1134", "1213", "1234", "1232", "1115", "123456"};
constexpr const char *Values165[] = {"Off", "Halves", "Stutter", "Reverse", "Delay", "Beats", "Mirror", "Double", "Swap", "Auto"};
constexpr const char *Values166[] = {"Normal", "Half", "Double"};
constexpr const char *Values167[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values168[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values169[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values170[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values171[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values172[] = {"Always", "1:2", "2:2", "1:4", "4:4", "1:8", "Fill", "No fill"};
constexpr const char *Values173[] = {"Free", "Frozen"};
constexpr const char *Values175[] = {"Free", "Frozen"};
constexpr Parameter Parameters[] = {
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 70, 190},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values10, 24, 0, 23},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values16, 16, 0, 15},
  {nullptr, 0, 0, 100},
  {Values18, 6, 0, 5},
  {Values19, 8, 0, 7},
  {Values20, 8, 0, 7},
  {Values21, 8, 0, 7},
  {nullptr, 0, 0, 100},
  {Values23, 7, -3, 3},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values26, 6, 0, 5},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values30, 16, 0, 15},
  {nullptr, 0, 0, 100},
  {Values32, 6, 0, 5},
  {Values33, 8, 0, 7},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values40, 31, 0, 30},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 1, 16},
  {Values43, 3, 1, 3},
  {nullptr, 0, 0, 100},
  {Values45, 7, -3, 3},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values48, 6, 0, 5},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 150},
  {nullptr, 0, -50, 50},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values68, 6, 0, 5},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values71, 12, 0, 11},
  {Values72, 14, 0, 13},
  {nullptr, 0, -50, 50},
  {Values74, 2, 0, 1},
  {Values75, 7, 0, 6},
  {Values76, 2, 0, 1},
  {Values77, 2, 0, 1},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values81, 2, 0, 1},
  {Values82, 7, -3, 3},
  {Values83, 7, -3, 3},
  {Values84, 24, 0, 23},
  {Values85, 26, 0, 25},
  {Values86, 26, 0, 25},
  {Values87, 26, 0, 25},
  {Values88, 26, 0, 25},
  {nullptr, 0, 0, 1},
  {nullptr, 0, 0, 1},
  {nullptr, 0, 0, 1},
  {Values92, 8, 0, 7},
  {Values93, 2, 0, 1},
  {Values94, 3, 0, 2},
  {Values95, 6, 0, 5},
  {Values96, 5, 2, 6},
  {Values97, 3, 0, 2},
  {nullptr, 0, 0, 100},
  {Values99, 88, 0, 87},
  {nullptr, 0, 0, 100},
  {nullptr, 0, -2, 2},
  {nullptr, 0, 0, 100},
  {Values103, 6, 0, 5},
  {Values104, 4, 0, 3},
  {nullptr, 0, 1, 3},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 1},
  {Values123, 3, 0, 2},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values128, 7, 0, 6},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 1, 16},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values144, 7, 0, 6},
  {Values145, 7, 0, 6},
  {Values146, 7, 0, 6},
  {Values147, 7, 0, 6},
  {Values148, 7, 0, 6},
  {Values149, 7, 0, 6},
  {Values150, 7, 0, 6},
  {Values151, 45, 0, 44},
  {Values152, 21, 0, 20},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values157, 4, 0, 3},
  {nullptr, 0, 0, 100},
  {Values159, 4, 0, 3},
  {Values160, 9, 0, 8},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {nullptr, 0, 0, 100},
  {Values164, 10, 0, 9},
  {Values165, 10, 0, 9},
  {Values166, 3, 0, 2},
  {Values167, 8, 0, 7},
  {Values168, 8, 0, 7},
  {Values169, 8, 0, 7},
  {Values170, 8, 0, 7},
  {Values171, 8, 0, 7},
  {Values172, 8, 0, 7},
  {Values173, 2, 0, 1},
  {nullptr, 0, 0, 100},
  {Values175, 2, 0, 1},
};
constexpr Page Pages[] = {
  {"Tempo", {{"Tempo", 5}, {"Evolve", 6}, {"Motion", 7}, {"Drift", 8}}},
  {"Pad", {{"Level", 0}, {"Bright", 9}, {"Sound", 10}, {"Detune", 11}}},
  {"Pad env", {{"Attack", 12}, {"Hold", 13}, {"Release", 14}, {"Rest", 15}}},
  {"Pad LFO", {{"Rate", 16}, {"Depth", 17}, {"Shape", 18}, {"Target", 19}}},
  {"Chords", {{"Chord", 92}, {"Voicing", 93}, {"Comp", 160}, {"Loop", 150}}},
  {"Progression", {{"Chord", -1}, {"Type", -1}, {"Bars", -1}, {"Play", -1}}},
  {"Bass", {{"Level", 2}, {"Sound", 84}, {"Cutoff", 24}, {"Reso", 25}}},
  {"Bass env", {{"Trigger", 26}, {"Attack", 27}, {"Decay", 28}, {"Amount", 29}}},
  {"Bass LFO", {{"Rate", 30}, {"Depth", 31}, {"Shape", 32}, {"Target", 33}}},
  {"Bass line", {{"Mode", 152}, {"Length", 153}, {"Move", 154}, {"Glide", 155}}},
  {"Bass steps", {{"Step", -1}, {"Note", -1}, {"Octave", -1}, {"Mode", 152}}},
  {"Bass answer", {{"Answer", -1}, {"Every", -1}, {"Acid ans", -1}, {"Mode", 152}}},
  {"Acid", {{"Level", 1}, {"Cutoff", 34}, {"Reso", 35}, {"Env mod", 36}}},
  {"Acid env", {{"Decay", 37}, {"Accent", 38}, {"Slide", 39}, {"Sound", 40}}},
  {"Acid line", {{"Density", 41}, {"Length", 42}, {"Range", 43}, {"Mutate", 44}}},
  {"Acid answer", {{"Answer", -1}, {"Every", -1}, {"Direction", -1}, {"Level", -1}}},
  {"Acid steps", {{"Step", -1}, {"Note", -1}, {"Octave", -1}, {"Frozen", 173}}},
  {"Pluck", {{"Level", 98}, {"Sound", 99}, {"Density", 100}, {"Octave", 101}}},
  {"Pluck 2", {{"Decay", 102}, {"Style", 103}, {"Rate", 104}, {"Range", 105}}},
  {"Deja vu", {{"Pluck vu", 156}, {"Loop", 157}, {"Leaps", 158}, {"Motif", 174}}},
  {"Pluck steps", {{"Step", -1}, {"Note", -1}, {"Octave", 101}, {"Frozen", 175}}},
  {"Drums", {{"Level", 3}, {"Drive", 46}, {"Swing", 47}, {"Pattern", 48}}},
  {"Links", {{"K>Bass", 78}, {"S>Pad", 79}, {"H>Acid", 80}, {"", -1}}},
  {"Kit", {{"Kick", 85}, {"Snare", 86}, {"Hats", 87}, {"Perc", 88}}},
  {"Drum drift", {{"Change", 94}, {"Every", 95}, {"Pool", 96}, {"Mutate", 97}}},
  {"Groove", {{"Lane", -1}, {"Density", -1}, {"Source", -1}, {"All dens", -1}}},
  {"Steps", {{"Lane", -1}, {"Ratchet", -1}, {"Push", -1}, {"Level", -1}}},
  {"Feel", {{"Ghosts", 161}, {"Accents", 162}, {"", -1}, {"Humanize", 163}}},
  {"Phrase", {{"Chain", 164}, {"Slice", 165}, {"Time", 166}, {"Cond", -1}}},
  {"Space", {{"Echo", 67}, {"Echo time", 68}, {"Reverb", 69}, {"Size", 70}}},
  {"Reverb", {{"Type", 123}, {"Damping", 124}, {"Predelay", 125}, {"Amount", 126}}},
  {"Comp/Limit", {{"Ratio", 128}, {"Thresh", 129}, {"Make-up", 130}, {"Ceiling", 131}}},
  {"Mixer", {{"Track", -1}, {"Level", -1}, {"Pan", -1}, {"Send", -1}}},
  {"Global", {{"Root", 71}, {"Theme", 75}, {"Tune", 73}, {"Genre", -2}}},
  {"Set list", {{"Slot", -1}, {"Piece", -1}, {"Bars", -1}, {"Play", -1}}},
  {"Code", {{"Place", -1}, {"Letter", -1}, {"Roll", -1}, {"", -1}}},
  {"Jam", {{"Voice", -1}, {"Keys", -1}, {"Octave", -1}, {"Sound", -1}}},
  {"Sequencer", {{"Level", -1}, {"Tune", -1}, {"Decay", -1}, {"Pattern", 48}}},
  {"Perform", {{"Filter", -1}, {"Crush", -1}, {"Throw", -1}, {"Wash", -1}}},
  {"Visual", {{"Filter", -1}, {"Crush", -1}, {"Throw", -1}, {"Wash", -1}}},
};
constexpr int ParameterCount = 176, PageCount = 40;
enum PerfParameter {
  PAD = 0,
  BASS = 2,
  ACID = 1,
  CM_LVL = 98,
  PULSE = 3,
  TEMPO = 5,
  ROOT = 71,
  MODE = 72,
  TUNE = 73,
  PL_SHAPE = 18,
  DL_SHAPE = 32,
  PL_DEPTH = 17,
  DL_DEPTH = 31,
  PE_ATK = 12,
  PE_HOLD = 13,
  PE_REL = 14,
  DE_ATK = 27,
  DE_DEC = 28,
  AC_CUT = 34,
  AC_RES = 35,
  DR_CUT = 24,
  DR_RES = 25,
  SWING = 47,
  THEME = 75,
  BRIGHT = 9,
  PATTERN = 48,
  ECHO = 67,
  REVERB = 69,
  MC_THR = 129,
  ML_CEIL = 131,
};
