// Browser control page served by the ESP32 at "/"
#pragma once

const char* INDEX_HTML = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <title>MEAM510 Car Control</title>
  <style>
    body { font-family: Arial, sans-serif; margin: 10px; }
    h1 { margin-top: 0.2em; }
    h2 { margin: 0.2em 0 0.4em 0; }
    .row { margin: 4px 0; }
    label { display:inline-block; width:110px; }
    input { width:80px; }
    .card {
      border:1px solid #ccc;
      padding:8px;
      margin-bottom:8px;
      border-radius:4px;
    }
    pre { font-size:12px; }
    button { margin-left:4px; }
    .grid2 { display:grid; grid-template-columns:1fr 1fr; gap:4px 16px; }
    .mode-btn {
      margin:2px;
      padding:4px 8px;
      border-radius:4px;
      border:1px solid #888;
      cursor:pointer;
    }
    .mode-btn.active {
      background:#0078ff;
      color:#fff;
      border-color:#0050aa;
    }
    .pill {
      display:inline-block;
      padding:2px 8px;
      border-radius:999px;
      font-size:11px;
      border:1px solid #ccc;
      margin-left:4px;
    }
    .pill.green { background:#d4f5d4; border-color:#6abf69; }
    .pill.red   { background:#ffd6d6; border-color:#ff6b6b; }
    #joy { width:160px; height:160px; border-radius:50%; border:2px solid #888; position:relative; touch-action:none; margin-top:6px; }
    #knob { width:50px; height:50px; border-radius:50%; background:#0078ff; position:absolute; left:55px; top:55px; pointer-events:none; }
    .kbd {
      display:inline-block;
      padding:2px 5px;
      border-radius:3px;
      border:1px solid #aaa;
      font-size:11px;
      margin-right:2px;
      background:#f8f8f8;
    }
  </style>
</head>
<body>
  <h1>MEAM510 Car Web Control</h1>

  <!-- Mode & Navigation Control -->
  <div class="card">
    <h2>Mode & Navigation</h2>
    <div class="row">
      <span>Mode:</span>
      <button id="btnModeWeb"  class="mode-btn" onclick="setMode(0)">WEB</button>
      <button id="btnModeNav"  class="mode-btn" onclick="setMode(1)">NAV (Vive)</button>
      <button id="btnModeWall" class="mode-btn" onclick="setMode(2)">WALL</button>
      <button id="btnModeStop" class="mode-btn" onclick="setMode(3)">STOP</button>
      <span id="modeText" class="pill">-</span>
    </div>
    <div class="row">
      <label>Target X (us):</label>
      <input id="navX" type="number" value="4000" step="10">
    </div>
    <div class="row">
      <label>Target Y (us):</label>
      <input id="navY" type="number" value="2000" step="10">
      <button onclick="applyNav()">Set Target</button>
    </div>
    <div class="row">
      <button onclick="doAttack()">ATTACK</button>
    </div>
    <div class = "row">
      <button onclick="goPoint(1)">Blue Base</button>
      <button onclick="goPoint(2)">Low Tower Red Button</button>
      <button onclick="goPoint(3)">Red Base</button>
      <button onclick="goPoint(4)">High Tower Red Button From Blue Base</button>
      <button onclick="goPoint(5)">High Tower Red Button From Red Base</button>
      <button onclick="goPoint(6)">Red Base Attack Multiple Times</button>
    </div>
    <div class = "row">
      <button onclick="updateStatus()">Refresh Status</button>
    </div>
  </div>

  <!-- Speed & PID + Keyboard Note -->
  <div class="card">
    <h2>Manual Control & PID (WEB Mode + Keyboard)</h2>
    <div class="row">
      <label>Target Speed:</label>
      <input id="speed" type="number" value="300" step="10">
      <span>counts/s</span>
    </div>
    <div class="row">
      <label></label>
      <button onclick="adjustSpeed(50)">Speed +50</button>
      <button onclick="adjustSpeed(-50)">Speed -50</button>
    </div>
    <div class="row">
      <label>Turn:</label>
      <input id="turn" type="number" value="0" step="10">
      <span>+Turn right / -Turn left</span>
    </div>
    <div class="row">
      <label></label>
      <button onclick="adjustTurn(50)">Turn +50</button>
      <button onclick="adjustTurn(-50)">Turn -50</button>
    </div>

    <div class="grid2" style="margin-top:6px;">
      <div>
        <strong>FL</strong><br>
        <label>kp_FL:</label><input id="kpFL" type="number" value="0.8" step="0.01"><br>
        <label>ki_FL:</label><input id="kiFL" type="number" value="0.005" step="0.001">
      </div>
      <div>
        <strong>FR</strong><br>
        <label>kp_FR:</label><input id="kpFR" type="number" value="1.0" step="0.01"><br>
        <label>ki_FR:</label><input id="kiFR" type="number" value="0.005" step="0.001">
      </div>
      <div>
        <strong>BL</strong><br>
        <label>kp_BL:</label><input id="kpBL" type="number" value="1.0" step="0.01"><br>
        <label>ki_BL:</label><input id="kiBL" type="number" value="0.005" step="0.001">
      </div>
      <div>
        <strong>BR</strong><br>
        <label>kp_BR:</label><input id="kpBR" type="number" value="1.0" step="0.01"><br>
        <label>ki_BR:</label><input id="kiBR" type="number" value="0.005" step="0.001">
      </div>
    </div>
    <div class="row" style="margin-top:6px;">
      <button onclick="apply()">Apply</button>
      <button onclick="stopCar()">STOP (Speed=0)</button>
    </div>
    <div class="row" style="font-size:12px; margin-top:4px;">
      <strong>Keyboard(Need Mode=WEB and focus on this page):</strong><br>
      <span class="kbd">W</span>/<span class="kbd">↑</span> Speed +50,
      <span class="kbd">S</span>/<span class="kbd">↓</span> Speed -50,
      <span class="kbd">A</span>/<span class="kbd">←</span> Turn -50,
      <span class="kbd">D</span>/<span class="kbd">→</span> Turn +50,
      <span class="kbd">Space</span> Speed=0
    </div>
    <!-- [FIX 7] -->
    <div id="joy"><div id="knob"></div></div>
  </div>

  <!-- Sensor & Vive Status -->
  <div class="card">
    <h2>Sensors & Vive</h2>
    <div class="row">Front TOF: <span id="distFront">-</span> mm</div>
    <div class="row">Left TOF:  <span id="distLeft">-</span> mm</div>
    <div class="row">
      Vive Pos: X=<span id="viveX">-</span> us,
      Y=<span id="viveY">-</span> us,
      Yaw=<span id="viveYaw">-</span>°
      <span id="viveValid" class="pill">No Vive</span>
    </div>
    <div class="row">
      Nav Target: X=<span id="navXLabel">-</span> us,
      Y=<span id="navYLabel">-</span> us
    </div>
  </div>

  <!-- Motor -->
  <div class="card">
    <h2>Motors</h2>
    <pre id="motors">Loading...</pre>
  </div>

  <script>
    let currentMode = -1;

    function setModeButtons(mode) {
      currentMode = mode;
      const ids = ["btnModeWeb","btnModeNav","btnModeWall","btnModeStop"];
      for (let i=0;i<ids.length;i++){
        const btn = document.getElementById(ids[i]);
        if (!btn) continue;
        if (i === mode) btn.classList.add("active");
        else btn.classList.remove("active");
      }
      const modeText = document.getElementById("modeText");
      const labels = ["WEB","NAV","WALL","STOP"];
      if (mode >=0 && mode < labels.length) {
        modeText.textContent = labels[mode];
      } else {
        modeText.textContent = "-";
      }
    }

    function goPoint(id) {
      fetch("/navPoint?id=" + id)
        .then(r => r.text())
        .then(txt => console.log("navPoint:", txt));
    }

    function apply() {
      const params = new URLSearchParams();
      params.append("speed", document.getElementById("speed").value);
      params.append("turn",  document.getElementById("turn").value);

      params.append("kpFL", document.getElementById("kpFL").value);
      params.append("kiFL", document.getElementById("kiFL").value);
      params.append("kpFR", document.getElementById("kpFR").value);
      params.append("kiFR", document.getElementById("kiFR").value);
      params.append("kpBL", document.getElementById("kpBL").value);
      params.append("kiBL", document.getElementById("kiBL").value);
      params.append("kpBR", document.getElementById("kpBR").value);
      params.append("kiBR", document.getElementById("kiBR").value);

      fetch("/set?" + params.toString()).then(r => r.text()).then(console.log);
    }

    function sendSpeedTurnOnly() {
      const params = new URLSearchParams();
      params.append("speed", document.getElementById("speed").value);
      params.append("turn",  document.getElementById("turn").value);
      fetch("/set?" + params.toString()).then(r => r.text()).then(console.log);
    }

    function adjustSpeed(delta) {
      const speedInput = document.getElementById("speed");
      let val = parseInt(speedInput.value) || 0;
      val += delta;
      speedInput.value = val;
      sendSpeedTurnOnly();
    }

    function adjustTurn(delta) {
      const turnInput = document.getElementById("turn");
      let val = parseInt(turnInput.value) || 0;
      val += delta;
      turnInput.value = val;
      sendSpeedTurnOnly();
    }

    function stopCar() {
      document.getElementById("speed").value = 0;
      document.getElementById("turn").value  = 0;
      sendSpeedTurnOnly();
    }

    function setMode(mode) {
      const params = new URLSearchParams();
      params.append("mode", mode);
      fetch("/set?" + params.toString())
        .then(r => r.text())
        .then(_ => setModeButtons(mode));
    }

    function applyNav() {
      const nx = document.getElementById("navX").value;
      const ny = document.getElementById("navY").value;
      const params = new URLSearchParams();
      params.append("navX", nx);
      params.append("navY", ny);
      params.append("mode", 1); // Switch to NAV Mode
      fetch("/set?" + params.toString())
        .then(r => r.text())
        .then(_ => {
          setModeButtons(1);
        });
    }

    function doAttack() {
      fetch("/attack")
        .then(r => r.text())
        .then(txt => console.log("attack:", txt));
    }

    function updateStatus() {
      fetch("/status")
        .then(r => r.json())
        .then(data => {
          const speedInput = document.getElementById("speed");
          const turnInput  = document.getElementById("turn");
          const kpFlInput  = document.getElementById("kpFL");
          const kiFLInput  = document.getElementById("kiFL");
          const kpFRInput  = document.getElementById("kpFR");
          const kiFRInput  = document.getElementById("kiFR");
          const kpBLInput  = document.getElementById("kpBL");
          const kiBLInput  = document.getElementById("kiBL");
          const kpBRInput  = document.getElementById("kpBR");
          const kiBRInput  = document.getElementById("kiBR");

          document.getElementById("distFront").innerText = data.distFront;
          document.getElementById("distLeft").innerText  = data.distLeft;

          if (document.activeElement != kpFlInput)  kpFlInput.value  = data.kpFL.toFixed(3);
          if (document.activeElement != kiFLInput) kiFLInput.value  = data.kiFL.toFixed(4);
          if (document.activeElement != kpFRInput)  kpFRInput.value  = data.kpFR.toFixed(3);
          if (document.activeElement != kiFRInput) kiFRInput.value  = data.kiFR.toFixed(4);
          if (document.activeElement != kpBLInput)  kpBLInput.value  = data.kpBL.toFixed(3);
          if (document.activeElement != kiBLInput) kiBLInput.value  = data.kiBL.toFixed(4);
          if (document.activeElement != kpBRInput)  kpBRInput.value  = data.kpBR.toFixed(3);
          if (document.activeElement != kiBRInput) kiBRInput.value  = data.kiBR.toFixed(4);

          const txt =
            `Enc (counts): FL=${data.encFL * -1}, FR=${data.encFR}, BL=${data.encBL * -1}, BR=${data.encBR}\n` +
            `Speed (c/s):  FL=${data.speedFL * -1}, FR=${data.speedFR}, BL=${data.speedBL * -1}, BR=${data.speedBR}\n` +
            `TARGET_SPEED=${data.TARGET_SPEED}, Turn=${data.turn}`;
          document.getElementById("motors").innerText = txt;

          document.getElementById("viveX").innerText = data.viveX;
          document.getElementById("viveY").innerText = data.viveY;
          document.getElementById("viveYaw").innerText = data.viveYaw.toFixed(1);

          const vv = document.getElementById("viveValid");
          if (data.viveValid) {
            vv.textContent = "Vive OK";
            vv.classList.remove("red");
            vv.classList.add("green");
          } else {
            vv.textContent = "No Vive";
            vv.classList.remove("green");
            vv.classList.add("red");
          }

          document.getElementById("navXLabel").innerText = data.navX;
          document.getElementById("navYLabel").innerText = data.navY;

          if (typeof data.mode !== "undefined") {
            setModeButtons(data.mode);
          }
        })
        .catch(err => console.log(err));
    }

    // Keyboard Control:
    window.addEventListener("keydown", function(e) {
      if (["ArrowUp","ArrowDown","ArrowLeft","ArrowRight"," "].includes(e.key)) {
        e.preventDefault();
      }
      if (e.repeat || currentMode !== 0) return;   // [FIX 7]

      switch (e.key) {
        case "w":
        case "W":
        case "ArrowUp":
          adjustSpeed(50);
          break;
        case "s":
        case "S":
        case "ArrowDown":
          adjustSpeed(-50);
          break;
        case "a":
        case "A":
        case "ArrowLeft":
          adjustTurn(-50);
          break;
        case "d":
        case "D":
        case "ArrowRight":
          adjustTurn(50);
          break;
        case " ":
          stopCar();
          break;
      }
    });

    // [FIX 7]
    const joy = document.getElementById("joy"), knob = document.getElementById("knob");
    let joyOn = false, want = [0, 0], sent = [0, 0], busy = false;
    function joySend(v) {
      busy = true; sent = v;
      document.getElementById("speed").value = v[0];
      document.getElementById("turn").value = v[1];
      fetch("/set?speed=" + v[0] + "&turn=" + v[1]).finally(() => busy = false);
    }
    function joyMove(e) {
      const r = joy.getBoundingClientRect();
      let x = (e.clientX - r.left) / 80 - 1, y = (e.clientY - r.top) / 80 - 1;
      const m = Math.max(1, Math.hypot(x, y)); x /= m; y /= m;
      knob.style.left = 55 + x * 55 + "px"; knob.style.top = 55 + y * 55 + "px";
      want = [Math.round(-y * 60) * 10, Math.round(x * 30) * 10];
    }
    joy.onpointerdown = e => { if (currentMode === 0) { joyOn = true; joy.setPointerCapture(e.pointerId); joyMove(e); } };
    joy.onpointermove = e => { if (joyOn) joyMove(e); };
    joy.onpointerup = joy.onpointercancel = () => {
      if (!joyOn) return;
      joyOn = false; knob.style.left = knob.style.top = "55px";
      joySend([0, 0]);
    };
    setInterval(() => { if (joyOn && !busy && (want[0] !== sent[0] || want[1] !== sent[1])) joySend(want); }, 200);

    // setInterval(updateStatus, 200);
    // updateStatus();
  </script>
</body>
</html>
)rawliteral";
