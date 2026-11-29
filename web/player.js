const names = [
  "Tempo", "Pad", "Pad env", "Pad LFO", "Chords", "Progression", "Bass", "Bass env",
  "Bass LFO", "Bass line", "Bass steps", "Bass answer", "Acid", "Acid env", "Acid line",
  "Acid answer", "Acid steps", "Pluck", "Pluck 2", "Deja vu", "Pluck steps", "Drums",
  "Links", "Kit", "Drum drift", "Groove", "Steps", "Feel", "Phrase", "Space", "Reverb",
  "Comp/Limit", "Mixer", "Global", "Set list", "Code", "Jam", "Sequencer", "Perform", "Visual"
];
const byId = id => document.getElementById(id);
const media = byId("media");
const pages = byId("pages");
const play = byId("play");
const seek = byId("seek");
const mute = byId("mute");
const surface = byId("lcd").getContext("2d");
const panel = byId("panel").getContext("2d");
surface.imageSmoothingEnabled = false;
panel.imageSmoothingEnabled = false;
names.forEach((name, i) => pages.add(new Option(name, String(i))));
const pageAt = t => Math.min(names.length - 1, Math.floor(t / 3));
const timeText = t => Math.floor(t / 60) + ":" + String(Math.floor(t % 60)).padStart(2, "0");

function status(t) {
  const i = pageAt(t);
  pages.value = String(i);
  byId("counter").textContent = String(i + 1).padStart(2, "0") + " / 40";
  byId("elapsed").textContent = timeText(t);
  seek.value = t;
  seek.setAttribute("aria-valuetext", timeText(t));
  byId("prev").disabled = i === 0;
  byId("next").disabled = i === names.length - 1;
}
function paint(t) {
  if (media.readyState >= HTMLMediaElement.HAVE_CURRENT_DATA && !media.seeking) {
    if (media.paused && Math.abs(media.currentTime - t) > 1 / 30 + 0.001) return;
    surface.drawImage(media, 0, 0, 240, 240);
    panel.drawImage(byId("lcd"), 0, 0, 480, 480);
    status(t);
  }
}
function frame(_now, meta) {
  paint(meta.mediaTime);
  media.requestVideoFrameCallback(frame);
}
if ("requestVideoFrameCallback" in media) {
  media.requestVideoFrameCallback(frame);
} else {
  function tick() {
    if (!media.paused) paint(media.currentTime);
    requestAnimationFrame(tick);
  }
  requestAnimationFrame(tick);
}
function seekTo(seconds) {
  if (!Number.isFinite(media.duration)) return;
  const t = Math.min(media.duration, Math.max(0, seconds));
  media.currentTime = t;
  status(t);
}
function updatePlay() {
  const paused = media.paused || media.ended;
  const label = media.ended ? "다시 재생" : paused ? "재생" : "일시정지";
  play.setAttribute("aria-label", label);
  play.title = label;
  byId("playIcon").setAttribute("d", paused ? "M7 4v16l13-8z" : "M6 4h4v16H6zm8 0h4v16h-4z");
}
function fail(text) {
  byId("error").hidden = false;
  byId("error").textContent = text;
}
play.onclick = async () => {
  if (!media.paused && !media.ended) { media.pause(); return; }
  if (media.ended) seekTo(0);
  try {
    await media.play();
    byId("error").hidden = true;
  } catch (err) {
    if (err.name !== "AbortError") fail("음악을 재생할 수 없습니다. 다시 눌러 주세요.");
  }
};
mute.onclick = () => { media.muted = !media.muted; };
media.addEventListener("volumechange", () => {
  const label = media.muted ? "음소거 해제" : "음소거";
  mute.setAttribute("aria-pressed", String(media.muted));
  mute.setAttribute("aria-label", label);
  mute.title = label;
});
pages.onchange = () => seekTo(Number(pages.value) * 3);
byId("prev").onclick = () => seekTo((pageAt(media.currentTime) - 1) * 3);
byId("next").onclick = () => seekTo((pageAt(media.currentTime) + 1) * 3);
seek.oninput = () => seekTo(Number(seek.value));
for (const event of ["play", "pause", "ended"]) media.addEventListener(event, updatePlay);
for (const event of ["loadeddata","seeked"]) media.addEventListener(event, () => paint(media.currentTime));
media.addEventListener("ended", () => status(media.duration));
media.addEventListener("error", () => fail("데모 파일을 불러올 수 없습니다. 페이지를 새로 고쳐 주세요."));
status(0);
updatePlay();
