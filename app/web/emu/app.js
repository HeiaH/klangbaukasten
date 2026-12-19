// SPDX-License-Identifier: MPL-2.0
// LOOM-8's own part of fm1-base's emulator page (base/web/emu/index.html; fm1-base's build loads it as app_own.js
// beside the emulator's parts, when the emulator is switched on). It works through the page's own names (KEYMAP,
// holdDown, turn, knobs, buttons, shortcuts, controls, node): the projects saved by the earlier page, what each
// control does on hover, and LOOM-8's computer keys: Space PLAY, Enter REC, / SEQ, as everywhere on the page, not
// only on the panel. A control reached with Tab keeps Space and Enter for itself (it presses that control); one
// clicked with the mouse or a finger does not, so Space stays PLAY after playing the panel with the mouse.

// the projects the page kept before it was fm1-base's (its own key), moved to fm1-base's page's key once
const OLD_STORE = "xy-emu-store", STORE = "loom-emu-store";
function moveStore() {
  try {
    const old = localStorage.getItem(OLD_STORE);
    if (old === null) return;
    if (localStorage.getItem(STORE) === null) localStorage.setItem(STORE, old);
    localStorage.removeItem(OLD_STORE);
  } catch { /* private window: nothing kept */ }
}

// what each control does, on hover and for a screen reader (the Buttons list below the panel says the same)
const TIP = { FX: "Sends and effects", SEL: "The page's list: copy, paste, weave, presets", ENV: "Envelope and filter",
  LFO: "LFO", EDIT: "The sound", GLO: "Mix, master and setup", HOME: "Arrange, hold for shortcuts, release at Release HOME to pin", SAVE: "Save",
  ARP: "Players: arp, strum, hold", SEQ: "Steps, hold to switch PLAY and WRITE, double tap for LIVE", PLAY: "Start / stop",
  REC: "Held: record; stopped, a tap: step record", "OCT-": "An octave down", "OCT+": "An octave up", SELECT: "Page",
  ALGORITHM: "Track", PRESETS: "Next sound", MASTER: "Volume" };
function tips() {
  for (const [n, b] of Object.entries(buttons)) if (TIP[n]) { b.hit.title = TIP[n]; b.hit.setAttribute("aria-description", TIP[n]); }
  for (const [n, k] of Object.entries(knobs)) {
    if (!TIP[n] || n === "MASTER") continue;
    const how = k.hit.getAttribute("aria-description");
    k.hit.title = TIP[n];
    k.hit.setAttribute("aria-description", how ? `${TIP[n]}. ${how}` : TIP[n]);
  }
}

// the computer's keys: fm1-base's map (white keys Q-I, A-K; black keys 1-0, -; Esc HOME; Z / X octave) and LOOM-8's
const KNOB_KEYS = new Set(["ArrowUp", "ArrowDown", "ArrowLeft", "ArrowRight", "PageUp", "PageDown", "Home", "End"]);
function keyboard() {
  const map = { ...KEYMAP, Space: { btn: BTN.PLAY }, Enter: { btn: BTN.REC }, Slash: { btn: BTN.SEQ } };
  let clicked = null;                    // the control the mouse or a finger last gave the focus to
  controls.addEventListener("pointerdown", (e) => { clicked = e.target.closest(".hit"); }, true);
  addEventListener("keydown", (e) => { if (e.key === "Tab") clicked = null; }, true);
  addEventListener("keydown", (e) => {
    if (!node || !shortcuts.checked || e.metaKey || e.ctrlKey || e.altKey) return;
    const t = e.target;
    if (t !== document.body && t !== document.documentElement && !controls.contains(t)) return;   // the page's fields
    const hit = t.closest ? t.closest(".hit") : null;
    if (hit && hit.classList.contains("knob") && KNOB_KEYS.has(e.key)) return;   // a knob turns with its keys
    if (hit && !hit.classList.contains("knob") && hit !== clicked && (e.key === " " || e.key === "Enter")) return;   // reached with Tab: presses it
    if (e.code === "ArrowUp" || e.code === "ArrowDown") {
      turn(knobs.SELECT, e.code === "ArrowUp" ? 1 : -1);
      e.preventDefault(); e.stopPropagation();
      return;
    }
    const m = map[e.code];
    if (!m) return;
    e.preventDefault(); e.stopPropagation();
    if (!e.repeat) holdDown("k" + e.code, m.key !== undefined ? "key" : "btn", m.key !== undefined ? m.key : m.btn);
  }, true);
}

// Original line drawings in kit order. The labels describe the default kit slots,
// just like the names on the device, even when a project substitutes a sample.
const kitMarks = [
  ["Kick", "M13 3a11 11 0 1 0 .01 0M13 6a8 8 0 1 0 .01 0M6 22l-3 4m17-4 3 4M14 15l7 10h5M15 14a2 2 0 1 0 .01 0"],
  ["Snare", "M2 2l16 10M26 2L10 12M2 13q12-5 24 0v9q-12 5-24 0zM2 13q12 5 24 0M2 19q12 5 24 0M6 15v7m8-6v8m8-9v7"],
  ["Closed hi-hat", "M14 2v22M3 10l9-3h4l9 3zM3 12h22M7 26l7-6 7 6M10 26h8"],
  ["Open hi-hat", "M14 1v23M3 6l9-3h4l9 3zM3 14h22l-9 2h-4zM7 26l7-6 7 6"],
  ["Clap", "M14 1v4M5 3l3 4M23 3l-3 4M11 25l-8-7q-2-2 0-3l5 3-4-7q0-3 3-1l6 8M17 25l8-7q2-2 0-3l-5 3 4-7q0-3-3-1l-6 8M9 13l1-4q1-2 2 0l2 8 2-8q1-2 2 0l1 4M11 25l3-6 3 6"],
  ["Low tom", "M3 6q11-6 22 0v13q-11 5-22 0zM3 6q11 6 22 0M7 9v9m14-9v9M4 20l-1 6m21-6 1 6M14 22v4"],
  ["High tom", "M4 8l17-5 3 10-17 5zM5 11l17-5M9 10l1 4M18 7l1 4M15 16v9M9 26l6-4 6 4"],
  ["Conga", "M6 5q8-5 16 0c3 7-2 11-3 20H9C8 16 3 12 6 5zM6 5q8 5 16 0M6 9q8 5 16 0M10 8v6m8-6v6"],
  ["Shaker", "M11 15C6 9 15 0 22 4s0 18-8 13L6 26l-3-3zM12 6l10 8M14 4l10 8M6 5l-3-2M23 20l3 2M21 23l1 3"],
  ["String", "M15 11q-5-3-6 3-10 2-5 9 7 6 10-4 6-1 3-6L26 4l-2-2zM13 15l-6 6M14 15a2 2 0 1 0 .01 0M21 3l4 4"],
  ["FM", "M1 14Q6-7 11 14T21 14L27 14M2 22v3m5-5v5m5-3v3m5-2v2m5-5v5m5-3v3"]
];

function drawKitMarks() {
  BLACK_K.forEach((key, i) => {
    const group = keys[key].g;
    const face = group.querySelector(".keyface");
    const cx = Number(face.getAttribute("x")) + Number(face.getAttribute("width")) / 2;
    const mark = panel.el("text", { x: cx, y: 332, class: "home-mark",
      "text-anchor": "middle", "pointer-events": "none", "aria-hidden": "true" }, group);
    mark.textContent = i < 8 ? "T" + (i + 1) : ["COPY", "PASTE", "DUP"][i - 8];
    const [name, d] = kitMarks[i];
    panel.el("path", { d, class: "kit-mark", transform: `translate(${cx-14} 309)`,
      "aria-label": name, stroke: "#dce9ec", "stroke-width": 1.8, fill: "none",
      "stroke-linecap": "round", "stroke-linejoin": "round", "pointer-events": "none" }, group);
  });
}

export function homeLights(m) {
  $("panel").classList.toggle("overview", !!m.homeMap);
  for (const k of BLACK_K) keys[k].g.classList.toggle("medium", !!(m.midKeys & (1 << k)));
}

export function attach() {
  drawKitMarks();
  moveStore();
  tips();
  keyboard();
}
