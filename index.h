&lt;!DOCTYPE html&gt;
&lt;html lang="en"&gt;
&lt;head&gt;
  &lt;meta charset="UTF-8" /&gt;
  &lt;meta name="viewport" content="width=device-width, initial-scale=1.0" /&gt;
  &lt;title&gt;AuroraOS Web Desktop&lt;/title&gt;
  &lt;style&gt;
    :root {
      --bg-gradient: radial-gradient(circle at 20% 20%, #1d3557, #0b132b 55%, #070b19 100%);
      --glass-bg: rgba(20, 28, 48, 0.72);
      --glass-border: rgba(255, 255, 255, 0.16);
      --accent: #38bdf8;
      --accent-soft: rgba(56, 189, 248, 0.22);
      --text-primary: #f8fafc;
      --text-secondary: #94a3b8;
      --danger: #fb7185;
      --warning: #fbbf24;
      --success: #34d399;
      --shadow: 0 18px 42px rgba(0, 0, 0, 0.45);
      --radius: 14px;
    }

    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      user-select: none;
    }

    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
      background: var(--bg-gradient);
      color: var(--text-primary);
      height: 100dvh;
      overflow: hidden;
      display: flex;
      flex-direction: column;
    }

    /* Animated Aurora Glow */
    .aurora-orb {
      position: fixed;
      border-radius: 50%;
      filter: blur(80px);
      opacity: 0.45;
      pointer-events: none;
      z-index: 0;
      animation: floatOrb 14s ease-in-out infinite alternate;
    }
    .orb-1 {
      width: 420px;
      height: 420px;
      background: #0ea5e9;
      top: -90px;
      left: -80px;
    }
    .orb-2 {
      width: 380px;
      height: 380px;
      background: #8b5cf6;
      bottom: 40px;
      right: -60px;
      animation-delay: -5s;
    }
    @keyframes floatOrb {
      from { transform: translate(0, 0) scale(1); }
      to { transform: translate(35px, 25px) scale(1.08); }
    }

    /* Top Status Bar */
    .topbar {
      position: relative;
      z-index: 20;
      height: 34px;
      padding: 0 16px;
      background: rgba(10, 15, 30, 0.65);
      backdrop-filter: blur(14px);
      border-bottom: 1px solid var(--glass-border);
      display: flex;
      align-items: center;
      justify-content: space-between;
      font-size: 13px;
    }
    .topbar-left, .topbar-right {
      display: flex;
      align-items: center;
      gap: 14px;
    }
    .brand {
      font-weight: 700;
      letter-spacing: 0.4px;
      color: var(--accent);
    }
    .status-pill {
      background: rgba(255, 255, 255, 0.08);
      padding: 2px 9px;
      border-radius: 999px;
      font-size: 12px;
      color: var(--text-secondary);
    }

    /* Desktop Workspace */
    .desktop {
      position: relative;
      flex: 1;
      z-index: 1;
      padding: 18px;
      overflow: hidden;
    }

    .desktop-icons {
      display: grid;
      grid-template-columns: repeat(auto-fill, 84px);
      gap: 14px;
      align-content: start;
    }

    .desktop-icon {
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 6px;
      padding: 10px 6px;
      border-radius: 12px;
      cursor: pointer;
      transition: background 0.18s ease, transform 0.15s ease;
      text-align: center;
    }
    .desktop-icon:hover {
      background: rgba(255, 255, 255, 0.1);
      transform: translateY(-2px);
    }
    .icon-badge {
      width: 46px;
      height: 46px;
      border-radius: 12px;
      background: linear-gradient(135deg, rgba(56, 189, 248, 0.25), rgba(139, 92, 246, 0.28));
      border: 1px solid var(--glass-border);
      display: grid;
      place-items: center;
      font-size: 22px;
    }
    .desktop-icon span {
      font-size: 12px;
      text-shadow: 0 1px 4px rgba(0, 0, 0, 0.7);
    }

    /* Floating Application Windows */
    .window {
      position: absolute;
      width: min(520px, calc(100vw - 24px));
      min-height: 300px;
      background: var(--glass-bg);
      backdrop-filter: blur(22px);
      border: 1px solid var(--glass-border);
      border-radius: var(--radius);
      box-shadow: var(--shadow);
      display: flex;
      flex-direction: column;
      overflow: hidden;
      transition: opacity 0.18s ease, transform 0.18s ease;
    }
    .window.hidden {
      display: none;
    }
    .window.maximized {
      top: 8px !important;
      left: 8px !important;
      width: calc(100vw - 16px) !important;
      height: calc(100dvh - 108px) !important;
    }

    .window-header {
      height: 38px;
      padding: 0 12px;
      background: rgba(255, 255, 255, 0.05);
      border-bottom: 1px solid var(--glass-border);
      display: flex;
      align-items: center;
      justify-content: space-between;
      cursor: grab;
    }
    .window-header:active {
      cursor: grabbing;
    }
    .window-controls {
      display: flex;
      gap: 7px;
    }
    .win-btn {
      width: 12px;
      height: 12px;
      border-radius: 50%;
      border: none;
      cursor: pointer;
    }
    .win-close { background: var(--danger); }
    .win-min { background: var(--warning); }
    .win-max { background: var(--success); }

    .window-title {
      font-size: 13px;
      font-weight: 600;
      color: var(--text-primary);
    }

    .window-body {
      flex: 1;
      padding: 14px;
      overflow-y: auto;
      user-select: text;
      font-size: 14px;
      line-height: 1.5;
    }

    /* App Specific Styles */
    .terminal-output {
      font-family: ui-monospace, SFMono-Regular, Menlo, monospace;
      font-size: 13px;
      color: #a5f3fc;
      white-space: pre-wrap;
      margin-bottom: 10px;
    }
    .terminal-input-row {
      display: flex;
      gap: 8px;
      align-items: center;
      font-family: ui-monospace, SFMono-Regular, Menlo, monospace;
    }
    .terminal-input {
      flex: 1;
      background: transparent;
      border: none;
      outline: none;
      color: #f8fafc;
      font-family: inherit;
      font-size: 13px;
    }

    .notes-area {
      width: 100%;
      height: 210px;
      background: rgba(15, 23, 42, 0.55);
      border: 1px solid var(--glass-border);
      border-radius: 10px;
      padding: 10px;
      color: var(--text-primary);
      resize: none;
      outline: none;
      font-family: inherit;
    }

    .file-grid {
      display: grid;
      grid-template-columns: repeat(auto-fill, minmax(110px, 1fr));
      gap: 10px;
    }
    .file-card {
      background: rgba(255, 255, 255, 0.06);
      border: 1px solid var(--glass-border);
      border-radius: 10px;
      padding: 12px;
      text-align: center;
      font-size: 12px;
    }

    /* Start Menu Launcher */
    .launcher {
      position: fixed;
      bottom: 74px;
      left: 50%;
      transform: translateX(-50%);
      width: min(360px, calc(100vw - 24px));
      background: rgba(15, 23, 42, 0.88);
      backdrop-filter: blur(24px);
      border: 1px solid var(--glass-border);
      border-radius: 16px;
      padding: 16px;
      box-shadow: var(--shadow);
      z-index: 30;
      display: none;
    }
    .launcher.open {
      display: block;
    }
    .launcher input {
      width: 100%;
      padding: 9px 12px;
      border-radius: 10px;
      border: 1px solid var(--glass-border);
      background: rgba(255, 255, 255, 0.07);
      color: var(--text-primary);
      margin-bottom: 12px;
      outline: none;
    }
    .launcher-grid {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 10px;
    }

    /* Bottom Glass Dock */
    .dock-wrapper {
      position: relative;
      z-index: 25;
      display: flex;
      justify-content: center;
      padding: 8px 12px 12px;
    }
    .dock {
      display: flex;
      align-items: center;
      gap: 10px;
      padding: 8px 14px;
      background: rgba(15, 23, 42, 0.72);
      backdrop-filter: blur(20px);
      border: 1px solid var(--glass-border);
      border-radius: 20px;
      box-shadow: var(--shadow);
      max-width: 100%;
      overflow-x: auto;
    }
    .dock-item {
      position: relative;
      width: 44px;
      height: 44px;
      border-radius: 12px;
      border: 1px solid var(--glass-border);
      background: rgba(255, 255, 255, 0.08);
      color: var(--text-primary);
      font-size: 20px;
      display: grid;
      place-items: center;
      cursor: pointer;
      transition: transform 0.16s ease, background 0.16s ease;
      flex-shrink: 0;
    }
    .dock-item:hover {
      transform: translateY(-4px) scale(1.06);
      background: var(--accent-soft);
    }
    .dock-item.active::after {
      content: "";
      position: absolute;
      bottom: -5px;
      width: 6px;
      height: 6px;
      border-radius: 50%;
      background: var(--accent);
    }

    @media (max-width: 640px) {
      .desktop { padding: 12px; }
      .window {
        left: 12px !important;
        width: calc(100vw - 24px) !important;
      }
      .status-pill.hide-mobile { display: none; }
    }
  &lt;/style&gt;
&lt;/head&gt;
&lt;body&gt;
  &lt;div class="aurora-orb orb-1"&gt;&lt;/div&gt;
  &lt;div class="aurora-orb orb-2"&gt;&lt;/div&gt;

  &lt;header class="topbar"&gt;
    &lt;div class="topbar-left"&gt;
      &lt;span class="brand"&gt;✦ AuroraOS&lt;/span&gt;
      &lt;span class="status-pill hide-mobile"&gt;Workspace 1&lt;/span&gt;
    &lt;/div&gt;
    &lt;div class="topbar-right"&gt;
      &lt;span class="status-pill hide-mobile"&gt;Wi-Fi • 100%&lt;/span&gt;
      &lt;span id="clock" class="status-pill"&gt;12:00 PM&lt;/span&gt;
    &lt;/div&gt;
  &lt;/header&gt;

  &lt;main class="desktop" id="desktop"&gt;
    &lt;div class="desktop-icons"&gt;
      &lt;div class="desktop-icon" data-open="files"&gt;
        &lt;div class="icon-badge"&gt;📁&lt;/div&gt;
        &lt;span&gt;Files&lt;/span&gt;
      &lt;/div&gt;
      &lt;div class="desktop-icon" data-open="terminal"&gt;
        &lt;div class="icon-badge"&gt;⌨️&lt;/div&gt;
        &lt;span&gt;Terminal&lt;/span&gt;
      &lt;/div&gt;
      &lt;div class="desktop-icon" data-open="notes"&gt;
        &lt;div class="icon-badge"&gt;📝&lt;/div&gt;
        &lt;span&gt;Notes&lt;/span&gt;
      &lt;/div&gt;
      &lt;div class="desktop-icon" data-open="settings"&gt;
        &lt;div class="icon-badge"&gt;⚙️&lt;/div&gt;
        &lt;span&gt;Settings&lt;/span&gt;
      &lt;/div&gt;
    &lt;/div&gt;

    &lt;!-- Files Window --&gt;
    &lt;section class="window hidden" id="win-files" style="top: 42px; left: 130px;"&gt;
      &lt;div class="window-header"&gt;
        &lt;div class="window-controls"&gt;
          &lt;button class="win-btn win-close" data-close="files"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-min" data-min="files"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-max" data-max="files"&gt;&lt;/button&gt;
        &lt;/div&gt;
        &lt;div class="window-title"&gt;Files — /home/aurora&lt;/div&gt;
        &lt;div style="width: 36px;"&gt;&lt;/div&gt;
      &lt;/div&gt;
      &lt;div class="window-body"&gt;
        &lt;div class="file-grid"&gt;
          &lt;div class="file-card"&gt;📄&lt;br /&gt;Roadmap.md&lt;/div&gt;
          &lt;div class="file-card"&gt;🎨&lt;br /&gt;Wallpapers&lt;/div&gt;
          &lt;div class="file-card"&gt;📦&lt;br /&gt;Projects&lt;/div&gt;
          &lt;div class="file-card"&gt;🎵&lt;br /&gt;Ambient.flac&lt;/div&gt;
        &lt;/div&gt;
      &lt;/div&gt;
    &lt;/section&gt;

    &lt;!-- Terminal Window --&gt;
    &lt;section class="window hidden" id="win-terminal" style="top: 78px; left: 190px;"&gt;
      &lt;div class="window-header"&gt;
        &lt;div class="window-controls"&gt;
          &lt;button class="win-btn win-close" data-close="terminal"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-min" data-min="terminal"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-max" data-max="terminal"&gt;&lt;/button&gt;
        &lt;/div&gt;
        &lt;div class="window-title"&gt;Aurora Shell&lt;/div&gt;
        &lt;div style="width: 36px;"&gt;&lt;/div&gt;
      &lt;/div&gt;
      &lt;div class="window-body"&gt;
        &lt;div class="terminal-output" id="term-out"&gt;AuroraOS v2.4 [Web Desktop Environment]
Type "help" for available commands.&lt;/div&gt;
        &lt;div class="terminal-input-row"&gt;
          &lt;span style="color:#38bdf8;"&gt;aurora@os:~$&lt;/span&gt;
          &lt;input class="terminal-input" id="term-in" type="text" autocomplete="off" /&gt;
        &lt;/div&gt;
      &lt;/div&gt;
    &lt;/section&gt;

    &lt;!-- Notes Window --&gt;
    &lt;section class="window hidden" id="win-notes" style="top: 110px; left: 240px;"&gt;
      &lt;div class="window-header"&gt;
        &lt;div class="window-controls"&gt;
          &lt;button class="win-btn win-close" data-close="notes"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-min" data-min="notes"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-max" data-max="notes"&gt;&lt;/button&gt;
        &lt;/div&gt;
        &lt;div class="window-title"&gt;Quick Notes (Auto-Saved)&lt;/div&gt;
        &lt;div style="width: 36px;"&gt;&lt;/div&gt;
      &lt;/div&gt;
      &lt;div class="window-body"&gt;
        &lt;textarea class="notes-area" id="notes-area" placeholder="Write notes here..."&gt;&lt;/textarea&gt;
      &lt;/div&gt;
    &lt;/section&gt;

    &lt;!-- Settings Window --&gt;
    &lt;section class="window hidden" id="win-settings" style="top: 64px; left: 280px;"&gt;
      &lt;div class="window-header"&gt;
        &lt;div class="window-controls"&gt;
          &lt;button class="win-btn win-close" data-close="settings"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-min" data-min="settings"&gt;&lt;/button&gt;
          &lt;button class="win-btn win-max" data-max="settings"&gt;&lt;/button&gt;
        &lt;/div&gt;
        &lt;div class="window-title"&gt;System Preferences&lt;/div&gt;
        &lt;div style="width: 36px;"&gt;&lt;/div&gt;
      &lt;/div&gt;
      &lt;div class="window-body"&gt;
        &lt;p style="margin-bottom:10px;color:var(--text-secondary);"&gt;Choose Accent Theme:&lt;/p&gt;
        &lt;div style="display:flex;gap:10px;flex-wrap:wrap;"&gt;
          &lt;button class="status-pill" style="cursor:pointer;" data-accent="#38bdf8"&gt;Sky Aurora&lt;/button&gt;
          &lt;button class="status-pill" style="cursor:pointer;" data-accent="#a78bfa"&gt;Nebula Violet&lt;/button&gt;
          &lt;button class="status-pill" style="cursor:pointer;" data-accent="#34d399"&gt;Emerald Borealis&lt;/button&gt;
        &lt;/div&gt;
      &lt;/div&gt;
    &lt;/section&gt;
  &lt;/main&gt;

  &lt;!-- App Launcher --&gt;
  &lt;div class="launcher" id="launcher"&gt;
    &lt;input type="text" id="launcher-search" placeholder="Search AuroraOS apps..." /&gt;
    &lt;div class="launcher-grid" id="launcher-grid"&gt;
      &lt;div class="desktop-icon" data-open="files"&gt;&lt;div class="icon-badge"&gt;📁&lt;/div&gt;&lt;span&gt;Files&lt;/span&gt;&lt;/div&gt;
      &lt;div class="desktop-icon" data-open="terminal"&gt;&lt;div class="icon-badge"&gt;⌨️&lt;/div&gt;&lt;span&gt;Terminal&lt;/span&gt;&lt;/div&gt;
      &lt;div class="desktop-icon" data-open="notes"&gt;&lt;div class="icon-badge"&gt;📝&lt;/div&gt;&lt;span&gt;Notes&lt;/span&gt;&lt;/div&gt;
      &lt;div class="desktop-icon" data-open="settings"&gt;&lt;div class="icon-badge"&gt;⚙️&lt;/div&gt;&lt;span&gt;Settings&lt;/span&gt;&lt;/div&gt;
    &lt;/div&gt;
  &lt;/div&gt;

  &lt;!-- Bottom Dock --&gt;
  &lt;footer class="dock-wrapper"&gt;
    &lt;nav class="dock"&gt;
      &lt;button class="dock-item" id="btn-launcher" title="Applications"&gt;🚀&lt;/button&gt;
      &lt;button class="dock-item" data-open="files" data-dock="files" title="Files"&gt;📁&lt;/button&gt;
      &lt;button class="dock-item" data-open="terminal" data-dock="terminal" title="Terminal"&gt;⌨️&lt;/button&gt;
      &lt;button class="dock-item" data-open="notes" data-dock="notes" title="Notes"&gt;📝&lt;/button&gt;
      &lt;button class="dock-item" data-open="settings" data-dock="settings" title="Settings"&gt;⚙️&lt;/button&gt;
    &lt;/nav&gt;
  &lt;/footer&gt;

  &lt;script&gt;
    let topZ = 10;
    const launcher = document.getElementById("launcher");
    const clockEl = document.getElementById("clock");

    function updateClock() {
      const now = new Date();
      clockEl.textContent = now.toLocaleTimeString([], { hour: "2-digit", minute: "2-digit" });
    }
    updateClock();
    setInterval(updateClock, 1000);

    function focusWindow(win) {
      topZ += 1;
      win.style.zIndex = topZ;
    }

    function openApp(appId) {
      const win = document.getElementById("win-" + appId);
      const dockBtn = document.querySelector(`[data-dock="${appId}"]`);
      if (!win) return;
      win.classList.remove("hidden");
      focusWindow(win);
      if (dockBtn) dockBtn.classList.add("active");
      launcher.classList.remove("open");
      if (appId === "terminal") document.getElementById("term-in").focus();
    }

    document.querySelectorAll("[data-open]").forEach((el) =&gt; {
      el.addEventListener("click", () =&gt; openApp(el.dataset.open));
    });

    document.querySelectorAll("[data-close]").forEach((btn) =&gt; {
      btn.addEventListener("click", (e) =&gt; {
        e.stopPropagation();
        const id = btn.dataset.close;
        document.getElementById("win-" + id).classList.add("hidden");
        const dockBtn = document.querySelector(`[data-dock="${id}"]`);
        if (dockBtn) dockBtn.classList.remove("active");
      });
    });

    document.querySelectorAll("[data-min]").forEach((btn) =&gt; {
      btn.addEventListener("click", (e) =&gt; {
        e.stopPropagation();
        document.getElementById("win-" + btn.dataset.min).classList.add("hidden");
      });
    });

    document.querySelectorAll("[data-max]").forEach((btn) =&gt; {
      btn.addEventListener("click", (e) =&gt; {
        e.stopPropagation();
        const win = document.getElementById("win-" + btn.dataset.max);
        win.classList.toggle("maximized");
        focusWindow(win);
      });
    });

    // Window Dragging (Pointer Events for Mouse &amp; Touch)
    document.querySelectorAll(".window").forEach((win) =&gt; {
      win.addEventListener("pointerdown", () =&gt; focusWindow(win));
      const header = win.querySelector(".window-header");
      let dragging = false, offsetX = 0, offsetY = 0;

      header.addEventListener("pointerdown", (e) =&gt; {
        if (e.target.closest("button") || win.classList.contains("maximized")) return;
        dragging = true;
        offsetX = e.clientX - win.offsetLeft;
        offsetY = e.clientY - win.offsetTop;
        header.setPointerCapture(e.pointerId);
      });

      header.addEventListener("pointermove", (e) =&gt; {
        if (!dragging) return;
        const maxLeft = Math.max(0, window.innerWidth - win.offsetWidth);
        const maxTop = Math.max(0, window.innerHeight - 110);
        const nextLeft = Math.min(Math.max(0, e.clientX - offsetX), maxLeft);
        const nextTop = Math.min(Math.max(0, e.clientY - offsetY), maxTop);
        win.style.left = nextLeft + "px";
        win.style.top = nextTop + "px";
      });

      header.addEventListener("pointerup", () =&gt; { dragging = false; });
    });

    // Launcher Toggle &amp; Filter
    document.getElementById("btn-launcher").addEventListener("click", (e) =&gt; {
      e.stopPropagation();
      launcher.classList.toggle("open");
    });

    document.addEventListener("click", (e) =&gt; {
      if (!launcher.contains(e.target) &amp;&amp; e.target.id !== "btn-launcher") {
        launcher.classList.remove("open");
      }
    });

    document.getElementById("launcher-search").addEventListener("input", (e) =&gt; {
      const q = e.target.value.toLowerCase();
      document.querySelectorAll("#launcher-grid .desktop-icon").forEach((item) =&gt; {
        item.style.display = item.textContent.toLowerCase().includes(q) ? "flex" : "none";
      });
    });

    // Interactive Terminal
    const termIn = document.getElementById("term-in");
    const termOut = document.getElementById("term-out");
    termIn.addEventListener("keydown", (e) =&gt; {
   
