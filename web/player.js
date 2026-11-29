import { LcdEngine, Performance } from "./lcd-engine.mjs";
import { VectorLcd } from "./vector-lcd.mjs";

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
let engine, display, animation = 0, lastFrame = -1;
names.forEach((name, i) => pages.add(new Option(name, String(i))));
const pageAt = t => Math.min(names.length - 1, Math.floor(t / 3));
const timeText = t => Math.floor(t / 60) + ":" + String(Math.floor(t % 60)).padStart(2, "0");

let pageShown = -1, secondShown = -1, sliderTime = -1;
function status(t) {
  const i = pageAt(t);
  if (i !== pageShown) {
    pageShown = i;
    pages.value = String(i);
    byId("counter").textContent = String(i + 1).padStart(2, "0") + " / 40";
    byId("prev").disabled = i === 0;
    byId("next").disabled = i === names.length - 1;
  }
  if (Math.floor(t) !== secondShown) {
    secondShown = Math.floor(t);
    byId("elapsed").textContent = timeText(t);
    seek.setAttribute("aria-valuetext", timeText(t));
  }
  if (media.paused || Math.abs(t - sliderTime) >= 0.05) {
    seek.value = t;
    sliderTime = t;
  }
}
function paint() {
  if (!engine) return;
  const t = Math.min(120, media.currentTime);
  const frame = Math.min(engine.take.length - 1, Math.floor(t * engine.take.rate));
  if (frame === lastFrame) return;
  engine.seekFrame(frame);
  display.draw();
  byId("lcd").dataset.frame = frame;
  lastFrame = frame;
  status(t);
}
function animate() {
  animation = 0;
  paint();
  if (!media.paused && !media.ended) animation = requestAnimationFrame(animate);
}
function wake() {
  if (!animation) animation = requestAnimationFrame(animate);
}
async function asset(name) {
  const res = await fetch(new URL("assets/" + name, import.meta.url));
  if (!res.ok) throw Error(name);
  return res;
}
async function init() {
  const [wasm, buffer] = await Promise.all([
    asset("lcd.wasm").then(r => r.arrayBuffer()).then(b => WebAssembly.compile(b)),
    asset("house-04.perf").then(r => r.arrayBuffer())
  ]);
  engine = new LcdEngine(wasm, new Performance(buffer));
  display = new VectorLcd(byId("lcd-paths"), engine.pixels);
  if ("DecompressionStream" in window) {
    try {
      const response = await asset("pages.gz");
      let bytes = await response.arrayBuffer();
      if (new Uint8Array(bytes)[0] === 0x1f && new Uint8Array(bytes)[1] === 0x8b) {
        bytes = await new Response(new Blob([bytes]).stream().pipeThrough(new DecompressionStream("gzip"))).arrayBuffer();
      }
      engine.loadCheckpoints(bytes);
    } catch { /* The same renderer can replay from the start for seeking. */ }
  }
  paint();
  play.disabled = false;
  const search = new URLSearchParams(location.search);
  if (search.has("t") && Number.isFinite(Number(search.get("t")))) {
    const seekTest = () => seekTo(Number(search.get("t")));
    if (Number.isFinite(media.duration)) seekTest();
    else media.addEventListener("loadedmetadata", seekTest, {once:true});
  }
}
function seekTo(seconds) {
  if (!Number.isFinite(media.duration)) return;
  const t = Math.min(120, media.duration, Math.max(0, seconds));
  media.currentTime = t;
  paint();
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
for (const event of ["loadeddata","seeked"]) media.addEventListener(event, paint);
media.addEventListener("playing", wake);
media.addEventListener("seeking", paint);
media.addEventListener("pause", paint);
media.addEventListener("ended", () => { paint(); status(120); });
document.addEventListener("visibilitychange", () => { if (!document.hidden) wake(); });
media.addEventListener("error", () => fail("데모 파일을 불러올 수 없습니다. 페이지를 새로 고쳐 주세요."));
status(0);
updatePlay();

init().catch(() => fail("액정 렌더러를 불러올 수 없습니다. 페이지를 새로 고쳐 주세요."));
