#ifndef HTML_PAGES_H
#define HTML_PAGES_H

// Source for the Spark app. compress_html.py bakes SHARED_CSS into each page
// (%CSS%), gzips it and writes html_pages_gz.h, which the firmware serves.

static const char SHARED_CSS[] PROGMEM = R"rawliteral(
:root{--night:#0c1018;--night-2:#121826;--line:#222b3d;--ink:#eef2f8;--ink-2:#a3adbf;--glow:#ffb35c;
--l0:#2bf08c;--l1:#a8f03a;--l2:#ffd21f;--l3:#ff7a1a;--l4:#ff2d55;
--sans:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,system-ui,sans-serif;--mono:ui-monospace,"SF Mono",Menlo,Consolas,monospace;color-scheme:dark}
*{box-sizing:border-box}
body{margin:0;background:var(--night);color:var(--ink);font:15px/1.5 var(--sans);-webkit-tap-highlight-color:transparent}
main{max-width:460px;margin:0 auto;padding:max(20px,env(safe-area-inset-top)) max(16px,env(safe-area-inset-right)) 40px max(16px,env(safe-area-inset-left));display:grid;gap:16px}
h1,h2{margin:0;letter-spacing:-.02em}
.eyebrow{font:600 11px var(--mono);letter-spacing:.14em;text-transform:uppercase;color:var(--ink-2)}
.card{background:var(--night-2);border:1px solid var(--line);border-radius:18px;padding:16px;display:grid;gap:12px}
.glow{color:var(--glow);text-shadow:0 0 24px color-mix(in srgb,var(--glow) 50%,transparent);transition:color .6s,text-shadow .6s}
button,input,select{font:inherit;color:inherit}
:focus-visible{outline:2px solid var(--ink);outline-offset:2px}
@media (prefers-reduced-motion:reduce){*{transition:none!important}}
)rawliteral";

static const char APP_PAGE[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0c1018">
<title>Spark</title>
<style>%CSS%
.top{display:flex;justify-content:space-between;align-items:center}
.brand{display:flex;gap:8px;align-items:center;font-weight:800;font-size:20px}
.brand svg{width:14px;height:20px}
.where{font:12px var(--mono);color:var(--ink-2);text-align:right}
.hero{display:grid;grid-template-columns:auto 1fr;gap:22px;align-items:center;padding:4px 0}
.bolt{display:block;width:108px;height:auto;overflow:visible}
.now{display:grid;gap:2px}
.now .pill{margin-top:12px}
.big{font-size:76px;font-weight:800;line-height:1;letter-spacing:-.04em;font-variant-numeric:tabular-nums}
.unit{font:12px var(--mono);color:var(--ink-2)}
.pill{justify-self:start;font:700 12px var(--mono);letter-spacing:.06em;text-transform:uppercase;padding:5px 11px;border-radius:999px;color:var(--night);background:var(--glow);transition:background .6s}
.msg{font-size:14px;color:var(--ink-2)}
.msg.warn{color:var(--l3)}
.label{display:flex;justify-content:space-between;font-size:12px;color:var(--ink-2)}
svg.chart{display:block;width:100%;height:auto}
.window{font-size:15px}
.window b{font-family:var(--mono)}
.seg{display:grid;grid-template-columns:repeat(3,1fr);background:var(--night);border-radius:12px;padding:3px}
.seg.four{grid-template-columns:repeat(4,1fr)}
.seg button{border:0;background:none;padding:9px 0;border-radius:9px;color:var(--ink-2);cursor:pointer}
.seg button[aria-pressed=true]{background:var(--line);color:var(--ink)}
.row{display:flex;justify-content:space-between;align-items:center;gap:12px;min-height:32px}
.row output,.row .val{font:13px var(--mono);color:var(--ink-2)}
input[type=range]{width:100%;accent-color:var(--glow)}
input[type=color]{width:44px;height:32px;border:1px solid var(--line);border-radius:8px;background:none;padding:2px}
input[type=time],input[type=text]{background:var(--night);border:1px solid var(--line);border-radius:10px;padding:8px 10px;min-width:0}
input[type=text]{width:7.5em;text-transform:uppercase}
.switch{appearance:none;width:44px;height:26px;border-radius:13px;background:var(--line);position:relative;cursor:pointer;transition:background .3s;flex:none}
.switch::after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:var(--ink);transition:transform .3s}
.switch:checked{background:var(--glow)}
.switch:checked::after{transform:translateX(18px)}
.btn{border:1px solid var(--line);background:var(--night);border-radius:10px;padding:8px 14px;cursor:pointer}
.times{display:flex;gap:8px;align-items:center}
.foot{display:flex;justify-content:space-between;gap:12px;font:12px var(--mono);color:var(--ink-2)}
[hidden]{display:none!important}
</style></head><body>
<main>
  <div class="top">
    <div class="brand"><svg viewBox="0 0 18 26" aria-hidden="true"><path d="M11 1 2 15h6l-2 10 10-15h-6l1-9z" fill="none" stroke="var(--glow)" stroke-width="2.4" stroke-linejoin="round"/></svg>Spark</div>
    <div class="where"><div id="region">Great Britain</div><div id="clock">--:--</div></div>
  </div>

  <section class="hero">
    <svg class="bolt" id="bolt" viewBox="-48 -210 108 264" role="img" aria-label="Live view of the light"></svg>
    <div class="now" aria-live="polite">
      <span class="eyebrow">Right now</span>
      <span class="big glow" id="g">--</span>
      <span class="unit">gCO&#8322;/kWh</span>
      <span class="pill" id="pill">Waiting for data</span>
    </div>
  </section>
  <p class="msg" id="msg" hidden></p>

  <div class="card">
    <div class="label"><span>Next 24 hours</span><span id="updated"></span></div>
    <svg class="chart" id="chart" viewBox="0 0 320 130" role="img" aria-label="Carbon intensity forecast for the next 24 hours"></svg>
    <p class="window" id="window">Looking for the next green window&hellip;</p>
  </div>

  <div class="card">
    <span class="eyebrow">The light</span>
    <div class="seg" role="group" aria-label="Mode">
      <button type="button" id="mode-grid" data-mode="grid">Grid</button>
      <button type="button" id="mode-fixed" data-mode="fixed">Fixed</button>
      <button type="button" id="mode-off" data-mode="off">Off</button>
    </div>
    <div class="seg four" role="group" aria-label="Pattern">
      <button type="button" id="pattern-steady" data-pattern="steady">Steady</button>
      <button type="button" id="pattern-breathe" data-pattern="breathe">Breathe</button>
      <button type="button" id="pattern-flow" data-pattern="flow">Flow</button>
      <button type="button" id="pattern-flicker" data-pattern="flicker">Flicker</button>
    </div>
    <div class="row" id="colour-row" hidden><label for="colour">Colour</label><input type="color" id="colour" value="#ffbe00"></div>
    <div class="row"><label for="brightness">Brightness</label><output id="brightness-val">70%</output></div>
    <input type="range" id="brightness" min="5" max="100" step="5" value="70">
    <div class="row"><label for="spark">Spark on each new reading</label><input type="checkbox" class="switch" id="spark"></div>
  </div>

  <div class="card">
    <div class="row"><label for="quiet" class="eyebrow">Quiet hours</label><input type="checkbox" class="switch" id="quiet"></div>
    <div id="quiet-body" hidden>
      <div class="row"><span>From</span><span class="times"><input type="time" id="quiet-start" value="22:00" aria-label="Quiet hours start"><span>to</span><input type="time" id="quiet-end" value="07:00" aria-label="Quiet hours end"></span></div>
      <div class="row"><label for="quiet-level">Brightness then</label><output id="quiet-level-val">15%</output></div>
      <input type="range" id="quiet-level" min="0" max="100" step="5" value="15">
    </div>
  </div>

  <div class="card">
    <span class="eyebrow">Your region</span>
    <div class="row"><label for="postcode">Postcode</label><span class="times"><input type="text" id="postcode" placeholder="RG10" autocomplete="postal-code" maxlength="8"><button type="button" class="btn" id="postcode-save">Save</button></span></div>
    <p class="msg">Leave it empty to follow the whole of Great Britain. Only the first half is used.</p>
  </div>

  <div class="foot"><span id="fw">Spark</span><button type="button" class="btn" id="refresh">Refresh now</button></div>
</main>
<script>
(function () {
  var NAMES = ["Very low", "Low", "Moderate", "High", "Very high"];
  var css = getComputedStyle(document.documentElement);
  var COLOURS = [0, 1, 2, 3, 4].map(function (i) { return css.getPropertyValue("--l" + i).trim(); });
  var $ = function (id) { return document.getElementById(id); };
  var state = null, saveTimer = null, pending = {};

  function fmt(epoch) {
    return new Date(epoch * 1000).toLocaleTimeString("en-GB", { hour: "2-digit", minute: "2-digit", timeZone: "Europe/London" });
  }

  function render(s) {
    state = s;
    var cur = s.current, st = s.settings;
    var colour = cur ? COLOURS[cur.level] : "#ffb35c";
    document.documentElement.style.setProperty("--glow", st.mode === "fixed" ? st.colour : colour);
    $("region").textContent = s.region;
    $("clock").textContent = fmt(s.now);
    $("g").textContent = cur ? cur.g : "--";
    $("pill").textContent = cur ? NAMES[cur.level] : "Waiting for data";
    $("pill").style.background = colour;

    var msg = "";
    if (s.error) msg = "Last update failed: " + s.error + ".";
    else if (s.stale && s.fetchedAt) msg = "No fresh data for a while, so the light is breathing. It keeps trying.";
    else if (!s.fetchedAt) msg = "Fetching the first forecast&hellip;";
    $("msg").hidden = !msg;
    $("msg").innerHTML = msg;
    $("msg").className = "msg" + (s.error ? " warn" : "");
    $("updated").textContent = s.fetchedAt ? "updated " + fmt(s.fetchedAt) : "";
    $("fw").textContent = "Spark " + s.fw + " · " + s.rssi + " dBm";

    if (s.light) bolt.set(s.light);
    drawChart(s);
    greenWindow(s);
    if (!Object.keys(pending).length) showSettings(st);
  }

  function drawChart(s) {
    var svg = $("chart"), ns = "http://www.w3.org/2000/svg";
    while (svg.firstChild) svg.removeChild(svg.firstChild);
    var slots = s.slots || [];
    if (!slots.length) return;
    var W = 320, top = 8, base = 108, max = Math.max(300, Math.ceil(Math.max.apply(null, slots.map(function (x) { return x[1]; })) / 100) * 100);
    var bw = W / 48;
    function el(name, attrs, text) {
      var e = document.createElementNS(ns, name);
      for (var k in attrs) e.setAttribute(k, attrs[k]);
      if (text) e.textContent = text;
      svg.appendChild(e);
    }
    for (var v = 100; v < max; v += 100) {
      var y = base - (v / max) * (base - top);
      el("line", { x1: 0, x2: W, y1: y, y2: y, stroke: "#222b3d", "stroke-width": 1 });
      el("text", { x: W, y: y - 3, fill: "#a3adbf", "font-size": 9, "text-anchor": "end", "font-family": "monospace" }, v);
    }
    slots.forEach(function (x, i) {
      var h = Math.max(2, (x[1] / max) * (base - top));
      var isNow = s.current && x[0] === s.current.from;
      el("rect", { x: (i * bw + 0.8).toFixed(1), y: (base - h).toFixed(1), width: (bw - 1.6).toFixed(1), height: h.toFixed(1), rx: 1.5,
                   fill: COLOURS[x[2]], opacity: isNow ? 1 : 0.78, stroke: isNow ? "#eef2f8" : "none", "stroke-width": isNow ? 1.2 : 0 });
    });
    [0, 12, 24, 36].forEach(function (i) {
      if (slots[i]) el("text", { x: (i * bw + 1).toFixed(1), y: 124, fill: "#a3adbf", "font-size": 10, "font-family": "monospace" }, fmt(slots[i][0]));
    });
  }

  function greenWindow(s) {
    var slots = s.slots || [], start = -1, end = -1;
    var from = s.current ? slots.findIndex(function (x) { return x[0] === s.current.from; }) : 0;
    for (var i = Math.max(0, from); i < slots.length; i++) {
      if (slots[i][2] <= 1) { if (start < 0) start = i; end = i; }
      else if (start >= 0) break;
    }
    var w = $("window");
    if (!slots.length) w.innerHTML = "Looking for the next green window&hellip;";
    else if (start < 0) w.textContent = "No green window in the next 24 hours.";
    else if (start === from) w.innerHTML = "Green now, until <b>" + fmt(slots[end][0] + 1800) + "</b>";
    else w.innerHTML = "Next green window <b>" + fmt(slots[start][0]) + " &ndash; " + fmt(slots[end][0] + 1800) + "</b>";
  }

  function showSettings(st) {
    ["grid", "fixed", "off"].forEach(function (m) { $("mode-" + m).setAttribute("aria-pressed", st.mode === m); });
    ["steady", "breathe", "flow", "flicker"].forEach(function (p) { $("pattern-" + p).setAttribute("aria-pressed", st.pattern === p); });
    $("colour-row").hidden = st.mode !== "fixed";
    $("colour").value = st.colour;
    $("brightness").value = st.brightness;
    $("brightness-val").textContent = st.brightness + "%";
    $("spark").checked = st.sparkOnUpdate;
    $("quiet").checked = st.quietOn;
    $("quiet-body").hidden = !st.quietOn;
    $("quiet-start").value = st.quietStart;
    $("quiet-end").value = st.quietEnd;
    $("quiet-level").value = st.quietLevel;
    $("quiet-level-val").textContent = st.quietLevel + "%";
    if (document.activeElement !== $("postcode")) $("postcode").value = st.postcode;
  }

  function save(change, now) {
    Object.assign(pending, change);
    if (state) showSettings(Object.assign({}, state.settings, pending));
    clearTimeout(saveTimer);
    saveTimer = setTimeout(send, now ? 0 : 350);
  }

  function send() {
    var body = JSON.stringify(pending);
    fetch("/api/settings", { method: "POST", headers: { "Content-Type": "application/json" }, body: body })
      .then(function (r) { return r.json().then(function (j) { return { ok: r.ok, j: j }; }); })
      .then(function (res) {
        pending = {};
        if (res.ok) render(res.j);
        else { $("msg").hidden = false; $("msg").className = "msg warn"; $("msg").textContent = res.j.error; if (state) showSettings(state.settings); }
      })
      .catch(function () { pending = {}; $("msg").hidden = false; $("msg").className = "msg warn"; $("msg").textContent = "Couldn't reach the light. Is it on the same Wi-Fi?"; });
  }

  function load() {
    fetch("/api/state").then(function (r) { return r.json(); }).then(render).catch(function () {
      $("msg").hidden = false; $("msg").className = "msg warn"; $("msg").textContent = "Couldn't reach the light. Is it on the same Wi-Fi?";
    });
  }

  document.querySelectorAll(".seg button").forEach(function (b) {
    b.addEventListener("click", function () {
      save(b.dataset.mode ? { mode: b.dataset.mode } : { pattern: b.dataset.pattern }, true);
    });
  });
  $("colour").addEventListener("input", function (e) { save({ colour: e.target.value }); });
  $("brightness").addEventListener("input", function (e) { $("brightness-val").textContent = e.target.value + "%"; save({ brightness: +e.target.value }); });
  $("spark").addEventListener("change", function (e) { save({ sparkOnUpdate: e.target.checked }, true); });
  $("quiet").addEventListener("change", function (e) { save({ quietOn: e.target.checked }, true); });
  $("quiet-start").addEventListener("change", function (e) { save({ quietStart: e.target.value }, true); });
  $("quiet-end").addEventListener("change", function (e) { save({ quietEnd: e.target.value }, true); });
  $("quiet-level").addEventListener("input", function (e) { $("quiet-level-val").textContent = e.target.value + "%"; save({ quietLevel: +e.target.value }); });
  $("postcode-save").addEventListener("click", function () { save({ postcode: $("postcode").value }, true); });
  $("postcode").addEventListener("keydown", function (e) { if (e.key === "Enter") save({ postcode: e.target.value }, true); });
  $("refresh").addEventListener("click", function () {
    fetch("/api/refresh", { method: "POST" }).then(function () { setTimeout(load, 4000); });
  });

  // ─── The live bolt ───────────────────────────────────────────────────────
  // The same outline as the printed bolt (spark_desk_light.py), and the same
  // fades, breathing and spark as the firmware's renderer (neon.cpp), so the
  // page shows what the light is doing. The strip starts at the bottom point.
  var bolt = (function () {
    var ns = "http://www.w3.org/2000/svg", svg = $("bolt");
    var CORNERS = [[-26, -40], [-4, 84], [-34, 84], [-4, 196], [40, 196], [16, 122], [46, 122]];
    var GAP = 12, COLOUR_FADE = 2500, LEVEL_FADE = 1500, SPARK_MS = 1400, STRIKE_MS = 900;
    var still = matchMedia("(prefers-reduced-motion: reduce)").matches;
    var pts = CORNERS.map(function (c) { return [c[0], -c[1]]; });
    function el(name, attrs) {
      var e = document.createElementNS(ns, name);
      for (var k in attrs) e.setAttribute(k, attrs[k]);
      return svg.appendChild(e);
    }
    var loop = pts.map(function (p) { return p.join(","); }).join(" ");
    el("defs", {}).innerHTML = '<filter id="bloom" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="7"/></filter>';
    var halo = el("polygon", { points: loop, fill: "none", "stroke-width": 16, "stroke-linejoin": "round", filter: "url(#bloom)", opacity: 0 });
    el("polygon", { points: loop, fill: "none", stroke: "#1a2030", "stroke-width": 14, "stroke-linejoin": "round" });
    var tube = el("polygon", { points: loop, fill: "none", "stroke-width": 14, "stroke-linejoin": "round", opacity: 0 });

    // LEDs evenly along the loop from just after the bottom point, round to just before it
    var segs = [], total = 0;
    for (var i = 0; i < pts.length; i++) {
      var a = pts[i], b = pts[(i + 1) % pts.length], len = Math.hypot(b[0] - a[0], b[1] - a[1]);
      segs.push([a, b, total, len]);
      total += len;
    }
    // the light says how many LEDs it drives, so the dots always match the strip
    var dots = [];
    function build(N) {
      dots.forEach(function (c) { svg.removeChild(c); });
      dots = [];
      for (var n = 0; n < N; n++) {
        var d = GAP / 2 + (n + 0.5) * (total - GAP) / N, sg = segs[0];
        for (var j = 0; j < segs.length; j++) if (d >= segs[j][2]) sg = segs[j];
        var t = (d - sg[2]) / sg[3];
        var x = sg[0][0] + (sg[1][0] - sg[0][0]) * t, y = sg[0][1] + (sg[1][1] - sg[0][1]) * t;
        dots.push(el("circle", { cx: x.toFixed(1), cy: y.toFixed(1), r: 2.4, fill: "#262d3d" }));
      }
    }

    function ease(t) { return t < 0.5 ? 2 * t * t : 1 - Math.pow(-2 * t + 2, 2) / 2; }
    function hex(h) { return [1, 3, 5].map(function (k) { return parseInt(h.substr(k, 2), 16); }); }
    var col = { from: [255, 150, 90], to: [255, 150, 90], at: 0 };
    var lvl = { from: 0, to: 0, at: 0 };
    var breathing = false, pattern = "steady", flickerAt = 0, glintAt = 0, amb = [], sparks = null, sparkAt = 0, strikeAt = performance.now();
    function now(o, ms, t) { var k = ease(Math.min(1, (t - o.at) / ms)); return o.from + (o.to - o.from) * k; }
    function colourAt(t) {
      var k = ease(Math.min(1, (t - col.at) / COLOUR_FADE));
      return col.from.map(function (v, i) { return v + (col.to[i] - v) * k; });
    }
    // ambience under every pattern, as in neon.cpp: a slow drift per LED and a passing glint
    function ambience(i, t, glint) {
      if (!amb[i]) amb[i] = [Math.random() * 6.283, Math.random() * 6.283, 2 * Math.PI / (6000 + Math.random() * 5000), 2 * Math.PI / (3500 + Math.random() * 3000)];
      var p = amb[i], a = 1 + 0.15 * (0.6 * Math.sin(t * p[2] + p[0]) + 0.4 * Math.sin(t * p[3] + p[1]));
      var N = dots.length;
      if (glint !== null) { var d = Math.abs(i - glint); d = Math.min(d, N - d); a += 0.14 * Math.exp(-d * d / 18); }
      // the dark gap: 7 LEDs off with a 3-LED gradient each side, a lap every 6s from LED 0 upwards
      var gd = Math.abs(i - (t % 6000) / 6000 * N); gd = Math.min(gd, N - gd);
      if (gd <= 3.5) return 0;
      if (gd < 6.5) { var x = (gd - 3.5) / 3; a *= x * x * (3 - 2 * x); }
      return a;
    }
    function glintPosition(t) {
      if (!glintAt) glintAt = t + 6000 + Math.random() * 8000;
      if (t < glintAt) return null;
      var p = (t - glintAt) / 4200;
      if (p >= 1) { glintAt = t + 10000 + Math.random() * 10000; return null; }
      return Math.sin(Math.PI * p) > 0.05 ? p * dots.length : null;
    }
    function flickerGain(t) {
      if (!flickerAt) flickerAt = t + 2500 + Math.random() * 6000;
      if (t < flickerAt) return 1;
      var dt = t - flickerAt;
      if (dt >= 260) { flickerAt = t + 2500 + Math.random() * 6000; return 1; }
      return dt < 40 || (dt >= 110 && dt < 150) ? 0.35 : 1;
    }
    function strikeGain(dt) {
      var edges = [0, 60, 180, 230, 300, 420, 470, 560, STRIKE_MS], on = true;
      for (var i = 1; i < edges.length; i++) { if (dt < edges[i]) return on ? 1 : 0.08; on = !on; }
      return 1;
    }

    function frame(t) {
      var N = dots.length, c = colourAt(t), gain = now(lvl, LEVEL_FADE, t);
      if (breathing && !still) gain *= 0.45 + 0.55 * (0.5 + 0.5 * Math.cos(t * 2 * Math.PI / 6000));
      else if (still) {}
      else if (pattern === "breathe") gain *= 0.6 + 0.4 * (0.5 + 0.5 * Math.cos(t * 2 * Math.PI / 8000));
      else if (pattern === "flicker") gain *= flickerGain(t);
      var flow = !breathing && !still && pattern === "flow";
      var glint = still || sparkAt ? null : glintPosition(t);
      if (strikeAt && !still) { if (t - strikeAt >= STRIKE_MS) strikeAt = 0; else gain *= strikeGain(t - strikeAt); }
      var head = null;
      if (sparkAt) {
        var p = (t - sparkAt) / SPARK_MS;
        if (p >= 1 || gain <= 0.01) sparkAt = 0; else head = ease(p) * (N + 4) - 2;
      }
      for (var i = 0; i < N; i++) {
        var pos = Math.min(i, N - 1 - i) / (N / 2);
        var g = (flow ? gain * (0.7 + 0.3 * Math.sin(2 * Math.PI * (pos * 1.2 - t / 4000))) : gain) * (still ? 1 : ambience(i, t, glint));
        var px = c.map(function (v) { return v * g; });
        if (head !== null) {
          var d = head - i;
          if (d >= -1 && d <= 5) {
            var k = d < 0 ? 1 + d : 1 - d / 5;
            px = px.map(function (v, ch) { return v + (255 * 0.85 + c[ch] * 0.15 - v) * k; });
          }
        }
        var lit = Math.max(px[0], px[1], px[2]) > 6;
        dots[i].setAttribute("fill", lit ? "rgb(" + px.map(Math.round).join(",") + ")" : "#262d3d");
      }
      var rgb = "rgb(" + c.map(Math.round).join(",") + ")";
      tube.setAttribute("stroke", rgb); tube.setAttribute("opacity", (gain * 0.28).toFixed(3));
      halo.setAttribute("stroke", rgb); halo.setAttribute("opacity", (gain * 0.75).toFixed(3));
      requestAnimationFrame(frame);
    }
    requestAnimationFrame(frame);

    return {
      set: function (l) {
        if (l.leds && l.leds !== dots.length) build(l.leds);
        var t = performance.now(), target = hex(l.rgb);
        if (target.join() !== col.to.join()) { col.from = colourAt(t); col.to = target; col.at = t; }
        if (Math.abs(l.level - lvl.to) > 0.001) { lvl.from = now(lvl, LEVEL_FADE, t); lvl.to = l.level; lvl.at = t; }
        breathing = l.breathing;
        pattern = l.pattern || "steady";
        if (sparks !== null && l.sparks > sparks && !still) sparkAt = t;
        sparks = l.sparks;
      }
    };
  })();

  function pollLight() {
    if (document.hidden) return;
    fetch("/api/light").then(function (r) { return r.json(); }).then(bolt.set).catch(function () {});
  }

  load();
  setInterval(load, 30000);
  setInterval(pollLight, 2000);
})();
</script>
</body></html>
)rawliteral";

#endif // HTML_PAGES_H
