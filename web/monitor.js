// monitor.js
// The surgical monitor on the right of the operating room.
// For every step it draws a zoomed-in, pixel-art view of the body part being operated on,
// and marks where each of the 3 choices (A, B, C) would happen.
// Pointing at a choice in Dr. Mei's box lights up its spot here, and the other way round.
// This file only draws. The game rules stay in the C++ engine.

const Monitor = (function () {
  const W = 198, H = 150, S = 2;   // the picture is 198 x 150 pixels, shown at 2x
  const KEYS = ['A', 'B', 'C'];

  // colors (Toca Boca palette plus body colors)
  const P = {
    bg: '#0B1622', grid: '#12243A', ink: '#1F2A3A',
    skin: '#F2C9A0', skinLt: '#F9DDBD', skinDk: '#DDA77C', skinLine: '#B97C55',
    fat: '#F3DC97', fatDk: '#E2C277',
    apo: '#F1ECE2', apoDk: '#D8CFC0', apoLine: '#C7BCA9',
    muscle: '#C9545E', muscleDk: '#A63F4B', muscleLt: '#DD7A80',
    floor: '#E6A08C', floorDk: '#D58873', floorLt: '#F0B8A6',
    art: '#D8413E', artLt: '#F07A6E', artDk: '#8E2027',
    vein: '#4B78C8', veinLt: '#7FA6E6', veinDk: '#2A4C8E',
    nerve: '#F6C543', nerveLt: '#FCE38A', nerveDk: '#A87A12',
    bowel: '#F08A9B', bowelLt: '#F9B9C4', bowelDk: '#B4475C',
    sac: '#E6DDEA', sacLt: '#F8F3FA', sacDk: '#A996B4',
    cord: '#E7BFA2', cordLt: '#F3D6C0', cordDk: '#A9725A',
    blood: '#A3152A', bloodLt: '#D6283E', bloodDk: '#5E0A16',
    heart: '#B8434A', heartLt: '#D7656A', heartDk: '#6E2229',
    xray: '#2C3E47', xrayLt: '#3A525D', xrayDk: '#24343C',
    contrast: '#A9C3CC', contrastLt: '#DDEBF0', contrastDk: '#6F8A95',
    coro: '#F1E2B8', coroLt: '#FFF6DC', coroDk: '#7E2A33',
    metal: '#C9D3DC', metalLt: '#EEF3F7', metalDk: '#6D7B88',
    mesh: '#BFE3F2', meshDk: '#5E9AB5',
    lit: '#FFE36E', litLt: '#FFF6C2', good: '#5FD3A8', bad: '#FF5A6B'
  };

  // ---------- pixel drawing helpers (all on the 198 x 150 grid) ----------
  let ctx = null;

  function rect(x, y, w, h, c) {
    ctx.fillStyle = c;
    ctx.fillRect(Math.round(x), Math.round(y), Math.max(1, Math.round(w)), Math.max(1, Math.round(h)));
  }
  function px(x, y, c) { rect(x, y, 1, 1, c); }

  function disc(cx, cy, r, c) {
    cx = Math.round(cx); cy = Math.round(cy);
    const R = Math.ceil(r);
    for (let dy = -R; dy <= R; dy++) {
      const v = r * r - dy * dy;
      if (v < 0) continue;
      const h = Math.round(Math.sqrt(v));
      rect(cx - h, cy + dy, 2 * h + 1, 1, c);
    }
  }

  function ellipse(cx, cy, rx, ry, c) {
    cx = Math.round(cx); cy = Math.round(cy);
    for (let dy = -ry; dy <= ry; dy++) {
      const h = Math.round(rx * Math.sqrt(Math.max(0, 1 - (dy * dy) / (ry * ry))));
      rect(cx - h, cy + dy, 2 * h + 1, 1, c);
    }
  }

  const inEllipse = (x, y, cx, cy, rx, ry) => ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1;

  // paint every pixel of a box where test(x, y) is true
  function fill(x0, y0, w, h, c, test) {
    for (let y = Math.round(y0); y < y0 + h; y++) {
      for (let x = Math.round(x0); x < x0 + w; x++) if (test(x, y)) px(x, y, c);
    }
  }

  // a thin ring around an ellipse (t pixels thick)
  function ring(cx, cy, rx, ry, c, t = 1) {
    fill(cx - rx - 1, cy - ry - 1, 2 * rx + 3, 2 * ry + 3, c, (x, y) => {
      const d = Math.hypot((x - cx) / rx, (y - cy) / ry);
      return d <= 1 && d > 1 - t / Math.min(rx, ry);
    });
  }

  // diagonal or flat stripes (fibers): slope = rise per pixel, period = gap
  function stripes(x0, y0, w, h, slope, period, c, test) {
    fill(x0, y0, w, h, c, (x, y) => {
      const v = (((y - slope * x) % period) + period) % period;
      return v < 1 && (!test || test(x, y));
    });
  }

  function rng(seed) {
    return function () {
      seed = (seed + 0x6D2B79F5) | 0;
      let t = Math.imul(seed ^ (seed >>> 15), 1 | seed);
      t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
      return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
    };
  }

  // random single pixels (texture)
  function speckle(x0, y0, w, h, c, density, seed, test) {
    const r = rng(seed);
    for (let y = y0; y < y0 + h; y++) {
      for (let x = x0; x < x0 + w; x++) if (r() < density && (!test || test(x, y))) px(x, y, c);
    }
  }

  // points 1 pixel apart along a path of corners
  function sample(path) {
    const out = [];
    for (let i = 0; i < path.length - 1; i++) {
      const [ax, ay] = path[i], [bx, by] = path[i + 1];
      const n = Math.max(1, Math.ceil(Math.hypot(bx - ax, by - ay)));
      for (let k = 0; k < n; k++) out.push([ax + (bx - ax) * k / n, ay + (by - ay) * k / n]);
    }
    out.push(path[path.length - 1]);
    return out;
  }

  // curves as short straight pieces
  function quad(p0, p1, p2, n = 40) {
    const out = [];
    for (let i = 0; i <= n; i++) {
      const t = i / n, a = (1 - t) ** 2, b = 2 * (1 - t) * t, c = t * t;
      out.push([a * p0[0] + b * p1[0] + c * p2[0], a * p0[1] + b * p1[1] + c * p2[1]]);
    }
    return out;
  }
  function cubic(p0, p1, p2, p3, n = 50) {
    const out = [];
    for (let i = 0; i <= n; i++) {
      const t = i / n, a = (1 - t) ** 3, b = 3 * (1 - t) ** 2 * t, c = 3 * (1 - t) * t * t, d = t ** 3;
      out.push([a * p0[0] + b * p1[0] + c * p2[0] + d * p3[0], a * p0[1] + b * p1[1] + c * p2[1] + d * p3[1]]);
    }
    return out;
  }
  const pointAt = (path, f) => { const pts = sample(path); return pts[Math.min(pts.length - 1, Math.round(f * (pts.length - 1)))]; };

  // a solid line (w pixels wide) along a path
  function linePath(path, c, w = 1) {
    const o = (w - 1) >> 1;
    sample(path).forEach((p) => rect(Math.round(p[0]) - o, Math.round(p[1]) - o, w, w, c));
  }
  function dashPath(path, c, on = 3, off = 2, w = 1) {
    const o = (w - 1) >> 1;
    sample(path).forEach((p, i) => { if (i % (on + off) < on) rect(Math.round(p[0]) - o, Math.round(p[1]) - o, w, w, c); });
  }

  // a round tube (vessel, nerve, bowel...) with a dark outline and a light shine on its upper side
  function tube(path, r, base, lt, dk) {
    const pts = sample(path);
    pts.forEach((p) => disc(p[0], p[1], r + 1, dk));
    pts.forEach((p) => disc(p[0], p[1], r, base));
    if (lt && r >= 1.5) {
      pts.forEach((p, i) => {
        const q = pts[Math.min(pts.length - 1, i + 1)], o = pts[Math.max(0, i - 1)];
        const dx = q[0] - o[0], dy = q[1] - o[1], L = Math.hypot(dx, dy) || 1;
        let nx = -dy / L, ny = dx / L;
        if (ny > 0 || (ny === 0 && nx > 0)) { nx = -nx; ny = -ny; }
        disc(p[0] + nx * r * 0.45, p[1] + ny * r * 0.45, Math.max(0.5, r * 0.3), lt);
      });
    }
  }

  // a faint vessel seen through the skin (every other pixel)
  function ghost(path, r, c) {
    const R = Math.ceil(r);
    sample(path).forEach((p) => {
      const cx = Math.round(p[0]), cy = Math.round(p[1]);
      for (let dy = -R; dy <= R; dy++) {
        for (let dx = -R; dx <= R; dx++) {
          if (dx * dx + dy * dy <= r * r && (cx + dx + cy + dy) % 2 === 0) px(cx + dx, cy + dy, c);
        }
      }
    });
  }

  function poly(pts, c) {
    const ys = pts.map((p) => p[1]);
    for (let y = Math.floor(Math.min(...ys)); y <= Math.ceil(Math.max(...ys)); y++) {
      const yy = y + 0.5, xs = [];
      for (let i = 0; i < pts.length; i++) {
        const a = pts[i], b = pts[(i + 1) % pts.length];
        if ((a[1] <= yy && b[1] > yy) || (b[1] <= yy && a[1] > yy)) xs.push(a[0] + (yy - a[1]) * (b[0] - a[0]) / (b[1] - a[1]));
      }
      xs.sort((m, n) => m - n);
      for (let i = 0; i + 1 < xs.length; i += 2) rect(Math.round(xs[i]), y, Math.round(xs[i + 1]) - Math.round(xs[i]) + 1, 1, c);
    }
  }
  function polyOutline(pts, fillC, lineC) {
    poly(pts, fillC);
    linePath(pts.concat([pts[0]]), lineC);
  }

  // blood drops around a spot
  function splash(cx, cy, n = 26, seed = 7) {
    const r = rng(seed);
    for (let i = 0; i < n; i++) {
      const a = r() * Math.PI * 2, d = 2 + r() * 7;
      px(cx + Math.cos(a) * d, cy + Math.sin(a) * d, r() < 0.5 ? P.blood : P.bloodLt);
    }
    disc(cx, cy, 2, P.blood);
  }

  // a bony bump under the skin with a dark dot on top (a landmark you can feel)
  function bump(x, y) {
    ellipse(x + 1, y + 1, 5, 4, P.skinDk);
    ellipse(x, y, 5, 4, P.skinLt);
    rect(x - 1, y - 1, 2, 2, P.ink);
  }

  // the skin edges of the opened wound (top and bottom of the picture)
  function skinEdges(topY, botY) {
    for (let x = 0; x < W; x++) {
      if (topY) {
        const e = topY + Math.round(2 * Math.sin(x / 9));
        rect(x, 0, 1, e, P.skin);
        rect(x, e, 1, 2, P.fat);
        px(x, e + 2, '#C8374A');
      }
      if (botY) {
        const e = botY + Math.round(2 * Math.sin(x / 11 + 1));
        rect(x, e, 1, H - e, P.skin);
        rect(x, e - 2, 1, 2, P.fat);
        px(x, e - 3, '#C8374A');
      }
    }
    if (topY) speckle(0, 0, W, topY, P.skinLt, 0.06, 3);
    if (botY) speckle(0, botY + 2, W, H - botY, P.skinLt, 0.06, 4);
  }

  // a small arrow head pointing from (x0,y0) toward (x1,y1)
  function arrow(x0, y0, x1, y1, c) {
    linePath([[x0, y0], [x1, y1]], P.ink, 3);
    linePath([[x0, y0], [x1, y1]], c, 1);
    const a = Math.atan2(y1 - y0, x1 - x0);
    for (let k = 1; k <= 3; k++) {
      px(x1 - Math.cos(a - 0.6) * k, y1 - Math.sin(a - 0.6) * k, c);
      px(x1 - Math.cos(a + 0.6) * k, y1 - Math.sin(a + 0.6) * k, c);
    }
  }

  // what happens to choice i in the drawing: '' / 'lit' (pointed at) / 'good' / 'bad' (picked)
  function look(st, i) {
    if (st.picked === i) return st.kind === 'good' ? 'good' : 'bad';
    if (st.hi === i) return 'lit';
    return '';
  }

  // a planned cut: dashed when idle, yellow when pointed at, a red cut once made
  function cut(st, i, path, idle) {
    const k = look(st, i);
    if (k === 'lit') { linePath(path, P.ink, 4); linePath(path, P.lit, 2); }
    else if (k === 'good' || k === 'bad') {
      linePath(path, P.bloodDk, 3); linePath(path, P.art, 1);
      if (k === 'bad') { const m = pointAt(path, 0.5); splash(m[0], m[1]); }
    } else dashPath(path, idle, 3, 2, 1);
  }

  // ---------- the scenes: one per step, plus the bleeding emergency ----------
  // targets: where markers A, B, C sit; labels: name tags with a line to what they name

  const SCENES = {
    // Hernia 1: where to cut the skin (right groin seen from the front)
    H1: {
      border: '#E07B39',
      targets: [[99, 62], [102, 110], [172, 98]],
      labels: [
        { a: [40, 34], at: [40, 15], en: 'ASIS', zh: '髂前上棘' },
        { a: [78, 62], at: [38, 84], en: 'Inguinal ligament', zh: '腹股溝韌帶' },
        { a: [150, 108], at: [150, 127], en: 'Pubic tubercle', zh: '恥骨結節' },
        { a: [100, 136], at: [52, 137], en: 'Femoral A. & V.', zh: '股動脈與股靜脈' },
        { a: [176, 40], at: [160, 16], en: 'Midline', zh: '中線' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.skin);
        fill(0, 0, W, H, P.skinDk, (x, y) => (x + y) % 2 === 0 && (y > 136 || x < 10));
        speckle(0, 0, W, H, P.skinLt, 0.04, 11);
        speckle(0, 0, W, H, P.skinDk, 0.02, 12);
        // the femoral artery and vein under the skin, below the ligament
        ghost([[97, 80], [95, 150]], 3, P.art);
        ghost([[106, 82], [105, 150]], 3.5, P.vein);
        dashPath([[176, 0], [176, 150]], P.skinLine, 3, 3);                  // midline
        linePath([[41, 36], [151, 110]], P.skinDk, 1);                        // ligament (shadow)
        dashPath([[40, 34], [150, 108]], '#FFF6EA', 4, 2, 2);                 // ligament
        bump(40, 34); bump(150, 108);
        cut(st, 0, [[70, 44], [128, 84]], '#8A5A44');
        cut(st, 1, [[102, 92], [102, 128]], '#8A5A44');
        cut(st, 2, [[158, 98], [190, 98]], '#8A5A44');
      }
    },

    // Hernia 2: the white aponeurosis with the thin nerve on it, the hernia bulging under it
    H2: {
      border: '#E07B39',
      targets: [[53, 47], [72, 86], [150, 94]],
      labels: [
        { a: [44, 112], at: [58, 136], en: 'External oblique aponeurosis', zh: '外斜肌腱膜' },
        { a: [112, 44], at: [150, 26], en: 'Ilioinguinal nerve', zh: '髂腹股溝神經' },
        { a: [164, 106], at: [168, 121], en: 'Hernia bulge', zh: '疝氣突出' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.apo);
        stripes(0, 0, W, H, 0.45, 7, P.apoLine);
        // the bulge pushing the aponeurosis forward
        const inB = (x, y) => inEllipse(x, y, 138, 98, 30, 17);
        ellipse(141, 102, 32, 19, '#B9AC97');
        ellipse(138, 98, 30, 17, P.apo);
        ring(138, 98, 30, 17, P.apoLine, 1);
        stripes(106, 79, 66, 38, 0.45, 7, P.apoDk, inB);
        fill(106, 79, 66, 38, '#C9BDA9', (x, y) => inB(x, y) && !inEllipse(x, y, 133, 93, 30, 17));
        fill(106, 79, 66, 38, P.apoDk, (x, y) => inB(x, y) && !inEllipse(x, y, 131, 91, 30, 17) && (x + y) % 2 === 0);
        ellipse(128, 90, 13, 5, '#FFFFFF');
        ellipse(126, 89, 6, 2, '#FFFFFF');
        const c = look(st, 2);
        if (c === 'lit') ring(138, 98, 31, 18, P.lit, 2);
        if (c === 'bad') ring(138, 98, 31, 18, P.bad, 2);
        skinEdges(16, 130);
        cut(st, 1, [[36, 70], [150, 121]], '#8E8270');
        // the nerve; a small hook lifts it out of the way when cutting along the fibers
        const nerve = quad([14, 58], [90, 30], [186, 56]);
        const a = look(st, 0);
        if (a === 'bad') {
          tube(nerve.slice(0, 12), 1.5, P.nerve, P.nerveLt, P.nerveDk);
          tube(nerve.slice(15), 1.5, P.nerve, P.nerveLt, P.nerveDk);
          splash(53, 47, 10);
        } else if (a === 'lit') {
          tube(nerve, 2, P.lit, P.litLt, P.ink);
        } else {
          tube(nerve, 1.5, P.nerve, P.nerveLt, P.nerveDk);
        }
        const b = look(st, 1);
        if (b === 'lit' || b === 'good') {
          linePath([[92, 30], [92, 22], [98, 18]], P.metalDk, 2);
          linePath([[92, 30], [92, 22], [98, 18]], P.metal, 1);
        }
        if (c === 'lit' || c === 'bad') {
          arrow(186, 88, 172, 93, c === 'lit' ? P.lit : P.bad);
          arrow(150, 124, 146, 116, c === 'lit' ? P.lit : P.bad);
        }
      }
    },

    // Hernia 3: inside the canal, the spermatic cord with the hernia sac on top of it
    H3: {
      border: '#E07B39',
      targets: [[40, 115], [112, 82], [98, 44]],
      labels: [
        { a: [150, 79], at: [166, 104], en: 'Spermatic cord', zh: '精索' },
        { a: [61, 107], at: [60, 137], en: 'Vas deferens', zh: '輸精管' },
        { a: [126, 50], at: [152, 24], en: 'Hernia sac', zh: '疝囊' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.floor);
        stripes(0, 0, W, H, -0.1, 5, P.floorDk);
        speckle(0, 0, W, H, P.floorLt, 0.05, 21);
        // the opened aponeurosis folded back at the top and bottom
        for (let x = 0; x < W; x++) {
          const t = 14 + Math.round(2 * Math.sin(x / 10)), b = 134 + Math.round(2 * Math.sin(x / 12 + 2));
          rect(x, 0, 1, t, P.apo); px(x, t, P.apoLine);
          rect(x, b, 1, H - b, P.apo); px(x, b, P.apoLine);
        }
        stripes(0, 0, W, 14, 0.45, 6, P.apoDk);
        // the sac: its neck goes up to the deep ring
        tube([[124, 46], [180, 24]], 8, P.sac, P.sacLt, P.sacDk);
        const c = look(st, 2);
        ellipse(105, 57, 35, 23, P.sacDk);
        ellipse(104, 56, 34, 22, P.sac);
        fill(70, 34, 70, 46, P.sacDk, (x, y) => inEllipse(x, y, 104, 56, 34, 22) && !inEllipse(x, y, 100, 52, 34, 22) && (x + y) % 2 === 0);
        ellipse(94, 48, 15, 6, P.sacLt);
        if (c === 'lit') ring(104, 56, 35, 23, P.lit, 2);
        if (c === 'bad') {
          linePath([[92, 40], [100, 46], [106, 42]], P.bloodDk, 2);
          ellipse(100, 47, 5, 2, P.bowel);
          splash(100, 46, 18);
        }
        // thin strands joining the sac to the cord
        for (let x = 80; x <= 132; x += 6) linePath([[x, 78], [x + 2, 86]], P.sacDk);
        // the cord and what runs inside it
        const cordPath = quad([8, 122], [96, 104], [190, 62]);
        const a = look(st, 0);
        tube(cordPath, 10, P.cord, P.cordLt, P.cordDk);
        sample(quad([8, 115], [96, 97], [190, 55])).forEach((p, i) => px(p[0], p[1] + Math.round(Math.sin(i / 3)), P.vein));
        sample(quad([8, 129], [96, 111], [190, 69])).forEach((p, i) => px(p[0], p[1] + Math.round(Math.sin(i / 3 + 1)), P.vein));
        tube(quad([8, 121], [96, 103], [190, 61]), 1.5, '#FFFFFF', '#FFFFFF', '#BDB3A6');
        tube(quad([8, 126], [96, 108], [190, 66]), 1, P.art, P.artLt, P.artDk);
        if (a === 'lit') { linePath([[35, 101], [45, 129]], P.ink, 4); linePath([[35, 101], [45, 129]], P.lit, 2); }
        if (a === 'bad') { linePath([[35, 101], [45, 129]], P.bloodDk, 3); splash(40, 115, 22); }
        // the plane between sac and cord
        const plane = quad([72, 80], [110, 88], [146, 72]);
        const b = look(st, 1);
        if (b === 'lit') dashPath(plane, P.lit, 3, 2, 2);
        else if (b === 'good') linePath(plane, '#FFFFFF', 2);
        else dashPath(plane, P.sacDk, 2, 3, 1);
      }
    },

    // Hernia 4: the opened sac with healthy pink small bowel
    H4: {
      border: '#E07B39',
      targets: [[164, 30], [111, 104], [150, 134]],
      labels: [
        { a: [74, 46], at: [36, 18], en: 'Healthy small bowel', zh: '健康的小腸' },
        { a: [164, 40], at: [160, 57], en: 'Abdominal cavity', zh: '腹腔' },
        { a: [60, 132], at: [32, 122], en: 'Skin edge', zh: '皮膚切口' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.floor);
        stripes(0, 0, W, H, -0.1, 5, P.floorDk);
        speckle(0, 0, W, H, P.floorLt, 0.05, 31);
        // the deep ring: the way back into the abdomen
        const a = look(st, 0);
        ellipse(164, 30, 17, 11, P.sacDk);
        ellipse(164, 30, 14, 8, '#3A1E2A');
        ellipse(160, 27, 6, 2, '#5A3040');
        if (a === 'lit') ring(164, 30, 18, 12, P.lit, 2);
        // the opened sac
        ellipse(96, 76, 58, 40, P.sacDk);
        ellipse(96, 76, 55, 37, '#8E4A5C');
        speckle(40, 38, 112, 76, '#A35A6C', 0.08, 32, (x, y) => inEllipse(x, y, 96, 76, 55, 37));
        // loops of bowel, back to front
        const L0 = cubic([44, 80], [40, 104], [60, 112], [84, 88]);
        const L1 = cubic([44, 80], [46, 48], [92, 40], [96, 66]);
        const L2 = cubic([84, 88], [90, 112], [132, 110], [136, 80]);
        const L3 = cubic([96, 66], [112, 50], [146, 56], [136, 80]);
        const b = look(st, 1);
        [L2, L0, L3, L1].forEach((loop) => {
          const lit = loop === L2 && b === 'lit';
          tube(loop, 7, lit ? P.lit : P.bowel, lit ? P.litLt : P.bowelLt, lit ? P.ink : P.bowelDk);
          sample(loop).forEach((p, i) => { if (i % 9 === 4) { px(p[0] + 2, p[1] + 3, P.bowelDk); px(p[0] + 3, p[1] + 3, P.bowelDk); } });
        });
        if (b === 'lit' || b === 'bad') {
          [0.3, 0.7].forEach((f) => {
            const p = pointAt(L2, f);
            rect(p[0] - 1, p[1] - 10, 3, 20, P.metalDk);
            rect(p[0], p[1] - 10, 1, 20, P.metal);
          });
          if (b === 'bad') { const m = pointAt(L2, 0.5); disc(m[0], m[1], 6, P.bloodDk); splash(m[0], m[1], 20); }
        }
        if (a === 'lit' || a === 'good') arrow(128, 64, 154, 38, a === 'lit' ? P.lit : P.good);
        // the skin at the bottom
        skinEdges(0, 128);
        const c = look(st, 2);
        if (c) {
          const col = c === 'lit' ? P.lit : P.ink;
          for (let x = 24; x < 190; x += 14) { linePath([[x, 124], [x + 5, 133]], col, 2); linePath([[x + 5, 124], [x, 133]], col, 2); }
        }
      }
    },

    // Hernia 5: the mesh over the floor, the ligament below, the femoral vessels deep under it
    H5: {
      border: '#E07B39',
      targets: [[106, 128], [140, 100], [46, 62]],
      labels: [
        { a: [150, 40], at: [160, 13], en: 'Mesh', zh: '人工網膜' },
        { a: [60, 110], at: [36, 128], en: 'Inguinal ligament', zh: '腹股溝韌帶' },
        { a: [113, 140], at: [158, 138], en: 'Femoral vessels (deep)', zh: '股血管（深層）' },
        { a: [16, 34], at: [46, 13], en: 'Spermatic cord', zh: '精索' }
      ],
      draw(st) {
        rect(0, 0, W, H, '#E39A86');
        stripes(0, 0, W, H, 0.15, 6, '#D5826F');
        speckle(0, 0, W, H, P.floorLt, 0.04, 41);
        // the deep space under the ligament, with the femoral vessels in it
        const lig = quad([0, 104], [96, 118], [198, 96]);
        const ligY = (x) => { let best = 104; sample(lig).forEach((p) => { if (Math.abs(p[0] - x) < 0.6) best = p[1]; }); return best; };
        for (let x = 0; x < W; x++) { const yl = Math.round(ligY(x)) + 3; rect(x, yl, 1, H - yl, '#6E3236'); }
        const a = look(st, 0);
        tube([[100, 112], [98, 150]], 4, a === 'lit' ? P.lit : '#B0444A', '#C76A6E', '#4E1A1F');
        tube([[113, 112], [112, 150]], 5, a === 'lit' ? P.lit : '#4F6FA8', '#7A95C4', '#22365E');
        if (a !== 'lit') fill(0, 100, W, 50, '#6E3236', (x, y) => (x + y) % 2 === 0 && y > ligY(x) + 3);
        tube(lig, 4, P.apo, '#FFFFFF', P.apoLine);
        // the mesh with a slit for the cord
        const inMesh = (x, y) => x >= 22 && x <= 176 && y >= 22 && y <= 100;
        fill(22, 22, 155, 79, P.mesh, (x, y) => inMesh(x, y) && (x + y) % 2 === 0);
        fill(22, 22, 155, 79, P.meshDk, (x, y) => inMesh(x, y) && (x % 5 === 0 || y % 5 === 0));
        linePath([[22, 22], [176, 22], [176, 100], [22, 100], [22, 22]], P.meshDk, 1);
        // the cord coming out through the slit
        const c = look(st, 2);
        tube(quad([0, 26], [26, 40], [46, 62]), 6, c === 'bad' ? '#9E7AA8' : P.cord, P.cordLt, P.cordDk);
        if (c === 'lit' || c === 'bad') ring(46, 62, 9, 9, c === 'lit' ? P.lit : P.bad, 2);
        // stitches along the ligament edge
        const b = look(st, 1);
        if (b) {
          const col = b === 'lit' ? P.lit : '#3B6FD8';
          for (let x = 34; x <= 170; x += 12) { const y = ligY(x); linePath([[x, 96], [x + 2, y + 1]], P.ink, 3); linePath([[x, 96], [x + 2, y + 1]], col, 1); }
        }
        if (a === 'lit' || a === 'bad') {
          const arc = quad([94, 98], [88, 126], [110, 130]);
          linePath(arc, P.ink, 3); linePath(arc, a === 'lit' ? P.lit : P.metal, 1);
          if (a === 'bad') splash(106, 128, 30);
        }
      }
    },

    // PCI 1: the right groin in cross-section: Nerve, Artery, Vein from outside to inside
    P1: {
      border: '#E07B39',
      targets: [[52, 70], [100, 72], [148, 74]],
      labels: [
        { a: null, at: [99, 21], en: 'Right groin, cross-section', zh: '右側腹股溝橫切面' },
        { a: [52, 80], at: [44, 97], en: 'Femoral nerve', zh: '股神經' },
        { a: [100, 85], at: [100, 107], en: 'Femoral artery', zh: '股動脈' },
        { a: [150, 86], at: [152, 97], en: 'Femoral vein', zh: '股靜脈' },
        { a: null, at: [30, 139], en: '◀ Lateral', zh: '◀ 外側' },
        { a: null, at: [168, 139], en: 'Medial ▶', zh: '內側 ▶' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.fat);
        speckle(0, 0, W, H, P.fatDk, 0.12, 51);
        speckle(0, 0, W, H, '#FAEBC0', 0.05, 52);
        rect(0, 0, W, 12, P.skin); rect(0, 12, W, 2, P.skinDk);
        speckle(0, 0, W, 12, P.skinLt, 0.08, 53);
        // muscles at the bottom
        ellipse(52, 134, 58, 20, P.muscleDk); ellipse(52, 134, 56, 18, P.muscle);
        ellipse(154, 138, 48, 18, P.muscleDk); ellipse(154, 138, 46, 16, P.muscle);
        stripes(0, 114, W, 36, 0.3, 4, P.muscleDk, (x, y) => inEllipse(x, y, 52, 134, 56, 18) || inEllipse(x, y, 154, 138, 46, 16));
        // the femoral sheath around artery and vein
        dashPath([[82, 54], [172, 54], [172, 94], [82, 94], [82, 54]], '#9C8A6A', 2, 2, 1);
        const k = [look(st, 0), look(st, 1), look(st, 2)];
        // nerve: a bundle of small yellow fibers
        ellipse(52, 70, 13, 10, P.nerveDk); ellipse(52, 70, 12, 9, '#F7E3A0');
        [[-5, -3], [1, -4], [6, -1], [-3, 3], [4, 4], [-7, 2], [0, 0]].forEach(([dx, dy]) => { disc(52 + dx, 70 + dy, 2.2, P.nerveDk); disc(52 + dx, 70 + dy, 1.5, P.nerve); });
        // artery: thick round wall
        disc(100, 72, 13, P.artDk); disc(100, 72, 11, P.art); disc(100, 72, 8, '#E2505A'); disc(97, 69, 3, P.artLt);
        // vein: bigger, thin wall
        ellipse(148, 74, 16, 12, P.veinDk); ellipse(148, 74, 15, 11, P.vein); ellipse(143, 70, 5, 3, P.veinLt);
        const rings = [[52, 70, 15, 12], [100, 72, 15, 15], [148, 74, 18, 14]];
        k.forEach((kind, i) => { if (kind === 'lit') ring(rings[i][0], rings[i][1], rings[i][2], rings[i][3], P.lit, 2); });
        // the needle, aimed at the choice being looked at
        const i = st.picked >= 0 ? st.picked : st.hi;
        if (i >= 0) {
          const [tx, ty] = [[52, 70], [100, 72], [148, 74]][i];
          const path = [[tx + 30, 2], [tx + 2, ty - 2]];
          linePath(path, P.ink, 4); linePath(path, P.metal, 2); px(tx + 2, ty - 2, P.metalLt);
          if (k[i] === 'bad') splash(tx, ty, 16);
          if (k[i] === 'good') disc(tx + 30, 4, 2, P.bloodLt);
        }
      }
    },

    // PCI 2: X-ray (fluoroscopy) view of the aorta, with the catheter coming up from the groin
    P2: {
      border: '#2F4A63',
      targets: [[112, 36], [74, 58], [166, 19]],
      labels: [
        { a: [120, 84], at: [152, 92], en: 'Aorta', zh: '主動脈' },
        { a: [80, 58], at: [42, 40], en: 'Side branch (renal a.)', zh: '小分支（腎動脈）' },
        { a: [142, 138], at: [168, 124], en: 'Iliac artery', zh: '髂動脈' },
        { a: [92, 128], at: [46, 118], en: 'Catheter', zh: '導管' },
        { a: [166, 28], at: [166, 42], en: 'Fluoroscopy', zh: '透視影像' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.xray);
        speckle(0, 0, W, H, P.xrayLt, 0.18, 61);
        speckle(0, 0, W, H, P.xrayDk, 0.12, 62);
        // spine
        for (let y = 4; y < H; y += 15) {
          ellipse(84, y + 6, 3, 4, '#43575F'); ellipse(112, y + 6, 3, 4, '#43575F');
          rect(86, y, 24, 12, '#4C626C'); rect(86, y, 24, 2, '#5E7782'); rect(86, y + 11, 24, 1, '#3B4E57');
        }
        const k = [look(st, 0), look(st, 1), look(st, 2)];
        const V = (path, r, lit) => tube(path, r, lit ? P.lit : P.contrast, lit ? P.litLt : P.contrastLt, P.contrastDk);
        V([[112, 0], [112, 112]], 8, false);
        V(quad([112, 108], [96, 124], [78, 150]), 5, false);
        V(quad([112, 108], [128, 124], [146, 150]), 5, false);
        V([[112, 64], [70, 57]], k[1] === 'bad' ? 1.5 : 2.5, k[1] === 'lit');
        V([[112, 62], [154, 55]], 2.5, false);
        // the catheter
        const cath = [[78, 150], [96, 124], [110, 112], [112, 96]];
        const up = k[0] === 'good' ? [[112, 96], [112, 16]] : null;
        [cath, up].forEach((path) => { if (path) { linePath(path, P.ink, 3); linePath(path, '#FFFFFF', 1); } });
        if (k[0] === 'lit') { dashPath([[112, 92], [112, 14]], P.lit, 3, 2, 2); arrow(112, 24, 112, 12, P.lit); }
        if (k[1] === 'lit' || k[1] === 'bad') {
          const bend = [[112, 96], [110, 74], [96, 60], [76, 58]];
          linePath(bend, P.ink, 3); linePath(bend, k[1] === 'lit' ? P.lit : P.bad, 1);
        }
        // imaging off: the screen goes dark
        if (k[2] === 'lit' || k[2] === 'bad') fill(0, 0, W, H, '#05090D', (x, y) => (x + y) % 2 === 0);
        // the fluoroscopy screen icon
        rect(154, 9, 25, 18, P.ink); rect(156, 11, 21, 13, k[2] ? '#2A3640' : '#7FB8CC');
        if (!k[2]) linePath([[160, 22], [166, 16], [172, 19]], '#DDEBF0');
        rect(163, 27, 7, 3, P.ink);
        if (k[2]) {
          const col = k[2] === 'lit' ? P.lit : P.bad;
          linePath([[157, 12], [176, 23]], col, 2); linePath([[176, 12], [157, 23]], col, 2);
        }
      }
    },

    // PCI 3: the aortic arch, the branches to the head, and the coronary opening above the heart
    P3: {
      border: '#2F4A63',
      targets: [[116, 8], [98, 98], [106, 128]],
      labels: [
        { a: [136, 22], at: [172, 32], en: 'Aortic arch', zh: '主動脈弓' },
        { a: [116, 12], at: [64, 9], en: 'Carotid artery', zh: '頸動脈' },
        { a: [94, 98], at: [38, 86], en: 'Coronary ostium', zh: '冠狀動脈開口' },
        { a: [86, 107], at: [36, 108], en: 'Aortic valve', zh: '主動脈瓣' },
        { a: [118, 134], at: [164, 134], en: 'Left ventricle', zh: '左心室' }
      ],
      draw(st) {
        rect(0, 0, W, H, '#13202E');
        speckle(0, 0, W, H, '#1A2C3E', 0.2, 71);
        const k = [look(st, 0), look(st, 1), look(st, 2)];
        // heart and its left ventricle
        ellipse(92, 128, 50, 28, P.heartDk);
        ellipse(92, 127, 48, 26, P.heart);
        fill(40, 100, 60, 30, P.heartLt, (x, y) => inEllipse(x, y, 74, 116, 24, 10) && (x + y) % 2 === 0);
        ellipse(106, 130, 20, 12, k[2] === 'lit' ? '#E0A23C' : '#9A3440');
        ring(106, 130, 20, 12, k[2] === 'lit' ? P.lit : P.heartDk, 2);
        // branches of the arch
        tube([[100, 26], [88, 0]], 4, P.art, P.artLt, P.artDk);
        tube([[116, 20], [116, 0]], 3, k[0] === 'lit' ? P.lit : P.art, k[0] === 'lit' ? P.litLt : P.artLt, P.artDk);
        tube([[132, 22], [152, 0]], 3, P.art, P.artLt, P.artDk);
        // the aorta: up from the heart, over the arch, down the back
        const aorta = [].concat(quad([88, 108], [78, 62], [104, 28]), quad([104, 28], [130, 12], [148, 42]), quad([148, 42], [152, 96], [150, 152]));
        tube(aorta, 8, P.art, P.artLt, P.artDk);
        // the aortic valve and the two coronary arteries
        [82, 87, 92].forEach((x) => { linePath([[x - 2, 108], [x, 105], [x + 2, 108]], '#F4EBDD'); });
        tube(quad([96, 100], [114, 104], [132, 126]), 1.5, k[1] === 'lit' ? P.lit : '#E86A6A', '#F4A0A0', P.artDk);
        tube(quad([80, 102], [62, 110], [52, 128]), 1.5, '#E86A6A', '#F4A0A0', P.artDk);
        if (k[1] === 'lit') ring(98, 98, 5, 5, P.lit, 2);
        // the catheter, up from the groin and over the arch
        const pts = sample(aorta);
        const from = pts.findIndex((p) => p[1] <= 84);
        const cath = pts.slice(from);
        const tip = k[1] === 'good' ? [[cath[0][0], cath[0][1]], [97, 98]] : null;
        linePath(cath, P.ink, 3); linePath(cath, '#FFFFFF', 1);
        if (tip) { linePath(tip, P.ink, 3); linePath(tip, '#FFFFFF', 1); }
        const start = cath[0];
        if (k[0] === 'lit' || k[0] === 'bad') dashPath([[104, 30], [116, 4]], k[0] === 'lit' ? P.lit : P.bad, 3, 2, 2);
        if (k[1] === 'lit') dashPath([start, [97, 98]], P.lit, 3, 2, 2);
        if (k[2] === 'lit' || k[2] === 'bad') dashPath([start, [86, 104], [94, 116], [104, 126]], k[2] === 'lit' ? P.lit : P.bad, 3, 2, 2);
      }
    },

    // PCI 4: the heart seen from the front with dye in the coronary arteries; the LAD is blocked
    P4: {
      border: '#2F4A63',
      targets: [[121, 57], [46, 70], [30, 128]],
      labels: [
        { a: [124, 108], at: [160, 118], en: 'LAD', zh: '左前降支 LAD' },
        { a: [48, 96], at: [22, 98], en: 'RCA', zh: '右冠狀動脈 RCA' },
        { a: [162, 76], at: [178, 62], en: 'LCX', zh: '左迴旋支 LCX' },
        { a: [125, 57], at: [152, 46], en: 'Blockage', zh: '阻塞處' },
        { a: [169, 27], at: [169, 34], en: 'ECG: ST ↑', zh: '心電圖 ST 段上升' },
        { a: [30, 133], at: [64, 142], en: 'Stent without angiography', zh: '不做造影直接放支架' }
      ],
      draw(st) {
        rect(0, 0, W, H, '#13202E');
        speckle(0, 0, W, H, '#1A2C3E', 0.2, 81);
        const k = [look(st, 0), look(st, 1), look(st, 2)];
        tube([[100, 26], [100, 0]], 7, P.art, P.artLt, P.artDk);
        const heart = [[96, 20], [128, 22], [160, 44], [170, 80], [150, 118], [120, 142], [96, 140], [62, 120], [40, 90], [44, 54], [66, 30]];
        polyOutline(heart, P.heart, P.heartDk);
        fill(40, 20, 80, 60, P.heartLt, (x, y) => inEllipse(x, y, 76, 54, 26, 16) && (x + y) % 2 === 0);
        speckle(40, 20, 130, 122, '#A93A41', 0.06, 82, (x, y) => (x + y) % 3 === 0);
        const C = (path, r, lit, faint) => tube(path, r, lit ? P.lit : (faint ? '#9C7F6A' : P.coro), lit ? P.litLt : (faint ? '#B49A84' : P.coroLt), P.coroDk);
        // left main, LAD (blocked), LCX, a diagonal branch, RCA
        C([[106, 26], [116, 36]], 2, false, false);
        const lad = cubic([116, 36], [124, 64], [118, 100], [126, 138]);
        const n = lad.length;
        C(lad.slice(0, Math.round(n * 0.18)), 2, k[0] === 'lit', false);
        C(lad.slice(Math.round(n * 0.24)), 1.5, k[0] === 'lit', true);
        C(quad([116, 36], [152, 40], [164, 84]), 1.5, false, false);
        C(quad([120, 82], [136, 86], [148, 102]), 1, false, true);
        C(cubic([90, 28], [60, 32], [40, 72], [64, 120]), 2, k[1] === 'lit', false);
        C(quad([46, 80], [56, 92], [70, 94]), 1, k[1] === 'lit', false);
        // the blockage
        disc(121, 57, 3, '#B8944A'); disc(121, 57, 2, '#E8C77A');
        if (k[0] === 'lit') ring(121, 57, 6, 6, P.lit, 2);
        if (k[0] === 'good') ring(121, 57, 6, 6, P.good, 2);
        // a small ECG strip: the ST segment is raised
        rect(147, 5, 44, 23, '#1F3A2A'); rect(148, 6, 42, 21, '#06140C');
        linePath([[150, 20], [156, 20], [158, 18], [160, 20], [162, 20], [163, 22], [165, 9], [167, 24], [169, 15], [176, 14], [179, 12], [182, 15], [188, 18]], '#5BE38C');
        // a stent put in without looking first
        const sc = k[2] === 'lit' ? P.lit : (k[2] === 'bad' ? P.bad : P.metal);
        rect(16, 124, 28, 10, P.ink);
        for (let x = 18; x < 42; x += 4) { linePath([[x, 125], [x + 2, 132]], sc); linePath([[x + 2, 132], [x + 4, 125]], sc); }
      }
    },

    // PCI 5: the blocked LAD zoomed in, the balloon stent inside it, and the pressure gauge
    P5: {
      border: '#2F4A63',
      targets: [[100, 108], [126, 123], [74, 123]],
      labels: [
        { a: [24, 24], at: [40, 9], en: 'LAD (zoomed in)', zh: 'LAD（放大）' },
        { a: [96, 36], at: [56, 87], en: 'Plaque', zh: '斑塊' },
        { a: [136, 47], at: [164, 87], en: 'Balloon + stent', zh: '氣球與支架' },
        { a: [130, 136], at: [166, 140], en: 'Pressure gauge', zh: '壓力表' }
      ],
      draw(st) {
        rect(0, 0, W, H, '#13202E');
        const mode = st.picked >= 0 ? st.picked : st.hi;   // 0 nominal, 1 maximum, 2 too low
        const r = { 0: 15, 1: 24, 2: 7 }[mode] || 3;
        // the artery wall and the blood inside
        rect(0, 18, W, 10, '#B8474F'); rect(0, 18, W, 2, '#D66A70');
        rect(0, 28, W, 38, '#6E1A24');
        speckle(0, 28, W, 38, '#86222E', 0.2, 91);
        rect(0, 66, W, 10, '#B8474F'); rect(0, 74, W, 2, '#8E2E36');
        // plaque, squashed flat when the stent opens at the right pressure
        const ph = mode === 0 ? 3 : 11;
        fill(66, 28, 70, 14, '#E8C77A', (x, y) => inEllipse(x, y, 100, 28, 32, ph) && y >= 28);
        fill(68, 54, 66, 12, '#E8C77A', (x, y) => inEllipse(x, y, 100, 66, 30, ph - 1) && y < 66);
        speckle(66, 28, 70, 38, '#B8944A', 0.25, 92, (x, y) => (inEllipse(x, y, 100, 28, 32, ph) && y >= 28) || (inEllipse(x, y, 100, 66, 30, ph - 1) && y < 66));
        // too much pressure tears the wall
        if (mode === 1) {
          fill(56, 8, 88, 80, P.bloodLt, (x, y) => (y < 20 || y > 74) && inEllipse(x, y, 100, 47, 42, 34) && (x + y) % 2 === 0);
          linePath([[88, 18], [92, 12], [90, 6]], P.bad, 1); linePath([[112, 76], [108, 82], [112, 88]], P.bad, 1);
        }
        // the wire, the balloon and the stent struts
        rect(0, 47, W, 1, P.metal);
        ellipse(100, 47, 34, r, '#7DC7DA');
        if (r > 4) ellipse(96, Math.round(47 - r * 0.5), 24, Math.max(1, Math.round(r * 0.22)), '#BDEAF3');
        for (let x = 70; x <= 128; x += 6) {
          const h = Math.round(r * Math.sqrt(Math.max(0, 1 - ((x - 100) / 34) ** 2)));
          linePath([[x, 47 - h], [x + 3, 47 + h]], '#DDE6EE'); linePath([[x + 3, 47 + h], [x + 6, 47 - h]], '#DDE6EE');
        }
        if (mode === 2) dashPath([[70, 47 - r - 3], [130, 47 - r - 3]], P.lit, 2, 2, 1);   // gap: stent not touching the wall
        // the pressure gauge: grey = too low, green = nominal, red = maximum
        const cx = 100, cy = 138;
        fill(cx - 34, cy - 34, 69, 35, '#1A2633', (x, y) => Math.hypot(x - cx, y - cy) <= 26 && y <= cy);
        fill(cx - 37, cy - 37, 75, 38, '#000', (x, y) => {
          const d = Math.hypot(x - cx, y - cy);
          if (d < 27 || d > 34 || y > cy) return false;
          const ang = Math.atan2(cy - y, x - cx) * 180 / Math.PI;
          const zone = ang >= 120 ? 2 : (ang >= 60 ? 0 : 1);
          const col = [P.good, P.bad, '#8A96A3'][zone];
          const lit = st.hi === zone && st.picked < 0;
          px(x, y, lit && d > 31 ? P.lit : col);
          return false;
        });
        for (let a = 0; a <= 180; a += 15) {
          const rad = a * Math.PI / 180;
          linePath([[cx + Math.cos(rad) * 23, cy - Math.sin(rad) * 23], [cx + Math.cos(rad) * 26, cy - Math.sin(rad) * 26]], '#F4EBDD');
        }
        const needle = { 0: 90, 1: 18, 2: 152 }[mode] ?? 172;
        const nr = needle * Math.PI / 180;
        linePath([[cx, cy], [cx + Math.cos(nr) * 22, cy - Math.sin(nr) * 22]], P.ink, 3);
        linePath([[cx, cy], [cx + Math.cos(nr) * 22, cy - Math.sin(nr) * 22]], P.metalLt, 1);
        disc(cx, cy, 3, P.metal);
        rect(cx - 38, cy + 1, 77, 8, '#2B3644');
      }
    },

    // Bleeding: a torn vessel in the wound, blood pooling below it
    BLEED: {
      border: '#C8374A',
      targets: [[100, 70], [74, 110], [158, 108]],
      labels: [
        { a: [50, 62], at: [40, 36], en: 'Bleeding vessel', zh: '出血血管' },
        { a: [96, 118], at: [100, 139], en: 'Blood pool', zh: '積血' },
        { a: [160, 96], at: [166, 134], en: 'Surrounding tissue', zh: '周圍組織' }
      ],
      draw(st) {
        rect(0, 0, W, H, P.muscle);
        stripes(0, 0, W, H, 0.25, 5, P.muscleDk);
        speckle(0, 0, W, H, P.muscleLt, 0.05, 101);
        ellipse(30, 124, 16, 8, P.fatDk); ellipse(30, 123, 14, 7, P.fat);
        ellipse(172, 28, 14, 8, P.fatDk); ellipse(172, 27, 12, 7, P.fat);
        const k = [look(st, 0), look(st, 1), look(st, 2)];
        // the blood pool (bigger if the bleeding is ignored)
        const big = k[1] === 'lit' || k[1] === 'bad';
        const r = rng(103), pool = [];
        for (let i = 0; i < 18; i++) {
          const a = i / 18 * Math.PI * 2, d = (big ? 34 : 22) + r() * 6;
          pool.push([88 + Math.cos(a) * d * 1.3, 106 + Math.sin(a) * d * 0.6]);
        }
        poly(pool, P.blood);
        speckle(40, 80, 100, 50, P.bloodLt, 0.08, 104, (x, y) => inEllipse(x, y, 88, 106, big ? 46 : 30, big ? 22 : 14));
        if (k[1] === 'lit') ring(88, 106, big ? 50 : 34, big ? 24 : 16, P.lit, 2);
        // the vessel with its tear
        const vessel = quad([0, 54], [100, 74], [198, 58]);
        tube(vessel, 5, P.art, P.artLt, P.artDk);
        rect(98, 66, 5, 3, P.bloodDk);
        const stopped = k[0] === 'good';
        if (!stopped) {
          linePath([[100, 74], [94, 92]], P.blood, 3);
          [[100, 63], [102, 60], [105, 57], [108, 56], [111, 57], [113, 60]].forEach(([x, y]) => rect(x, y, 2, 2, P.bloodLt));
        }
        if (k[0] === 'lit' || stopped) {
          const col = k[0] === 'lit' ? P.lit : P.ink;
          [86, 114].forEach((x) => { const p = pointAt(vessel, x / 198); rect(x - 1, p[1] - 8, 3, 16, col); });
          if (k[0] === 'lit') [[100, 60], [96, 58], [104, 58], [100, 56]].forEach(([x, y]) => px(x, y, '#FFFFFF'));
        }
        // a clamp on the wrong tissue
        if (k[2] === 'lit' || k[2] === 'bad') {
          const col = k[2] === 'lit' ? P.lit : P.bad;
          linePath([[140, 130], [158, 108]], P.ink, 4); linePath([[140, 130], [158, 108]], col, 2);
          linePath([[150, 134], [164, 110]], P.ink, 4); linePath([[150, 134], [164, 110]], col, 2);
          if (k[2] === 'bad') splash(160, 106, 18);
        }
      }
    }
  };

  // ---------- the monitor on the page ----------
  let screen, canvas, labelLayer, lineLayer, targetLayer;
  let sceneId = null, scene = null, st = { hi: -1, picked: -1, kind: null, locked: false };
  const api = { lang: 'en', onHover: null, onPick: null };

  function init(root) {
    screen = root;
    canvas = root.querySelector('canvas');
    canvas.width = W; canvas.height = H;
    ctx = canvas.getContext('2d');
    ctx.imageSmoothingEnabled = false;
    labelLayer = root.querySelector('.mon-labels');
    lineLayer = root.querySelector('.mon-lines');
    targetLayer = root.querySelector('.mon-targets');
    if (document.fonts && document.fonts.ready) document.fonts.ready.then(layoutLabels);
  }

  function paint() {
    rect(0, 0, W, H, P.bg);
    for (let x = 0; x < W; x += 11) rect(x, 0, 1, H, P.grid);
    for (let y = 0; y < H; y += 11) rect(0, y, W, 1, P.grid);
    if (!scene) return;
    // the rounded panel the scene sits in
    rect(5, 3, 188, 144, scene.border);
    ctx.save();
    ctx.beginPath(); ctx.rect(7, 5, 184, 140); ctx.clip();
    scene.draw(st);
    ctx.restore();
    [[5, 3], [192, 3], [5, 146], [192, 146]].forEach(([x, y]) => px(x, y, P.bg));
  }

  function markTargets() {
    targetLayer.querySelectorAll('.mon-target').forEach((b) => {
      const i = Number(b.dataset.choice);
      b.classList.toggle('lit', st.hi === i && st.picked < 0);
      b.classList.toggle('dim', st.hi >= 0 && st.hi !== i && st.picked < 0);
      b.classList.toggle('good', st.picked === i && st.kind === 'good');
      b.classList.toggle('bad', st.picked === i && st.kind !== 'good');
      b.disabled = st.locked;
    });
  }

  // name tags: placed at their spot, kept inside the screen, with a dotted line to what they name
  function layoutLabels() {
    if (!scene || !labelLayer) return;
    const SW = W * S, SH = H * S;
    let svg = '';
    labelLayer.querySelectorAll('.mon-label').forEach((node, n) => {
      const lab = scene.labels[n];
      const w = node.offsetWidth, h = node.offsetHeight;
      if (!w) return;
      let x = lab.at[0] * S - w / 2, y = lab.at[1] * S - h / 2;
      x = Math.max(4, Math.min(SW - w - 4, x));
      y = Math.max(4, Math.min(SH - h - 4, y));
      node.style.left = x + 'px';
      node.style.top = y + 'px';
      if (lab.a) {
        const ax = lab.a[0] * S, ay = lab.a[1] * S;
        const nx = Math.max(x, Math.min(x + w, ax)), ny = Math.max(y, Math.min(y + h, ay));
        svg += `<line x1="${ax}" y1="${ay}" x2="${nx}" y2="${ny}"/><rect x="${ax - 2}" y="${ay - 2}" width="4" height="4"/>`;
      }
    });
    lineLayer.innerHTML = svg;
  }

  function render(id, state) {
    st = Object.assign({ hi: -1, picked: -1, kind: null, locked: false }, state);
    if (id !== sceneId) { sceneId = id; }
    scene = SCENES[id] || null;
    paint();
    // name tags
    labelLayer.replaceChildren();
    if (scene) {
      scene.labels.forEach((lab) => {
        const node = document.createElement('span');
        node.className = 'mon-label' + (lab.a ? '' : ' plain');
        node.textContent = api.lang === 'zh' ? lab.zh : lab.en;
        labelLayer.append(node);
      });
    }
    layoutLabels();
    requestAnimationFrame(layoutLabels);
    // markers A, B, C
    targetLayer.replaceChildren();
    if (scene) {
      scene.targets.forEach(([x, y], i) => {
        const b = document.createElement('button');
        b.type = 'button';
        b.className = 'mon-target key-' + i;
        b.dataset.choice = i;
        b.style.left = x * S + 'px';
        b.style.top = y * S + 'px';
        b.setAttribute('aria-label', (api.lang === 'zh' ? '選項 ' : 'Choice ') + KEYS[i]);
        b.append(Object.assign(document.createElement('span'), { textContent: KEYS[i] }));
        b.addEventListener('mouseenter', () => api.onHover && api.onHover(i));
        b.addEventListener('mouseleave', () => api.onHover && api.onHover(-1));
        b.addEventListener('focus', () => api.onHover && api.onHover(i));
        b.addEventListener('blur', () => api.onHover && api.onHover(-1));
        b.addEventListener('click', () => api.onPick && api.onPick(i));
        targetLayer.append(b);
      });
    }
    markTargets();
  }

  // light up one choice (-1 = none) without rebuilding the tags
  function setHi(i) {
    if (st.hi === i) return;
    st.hi = i;
    paint();
    markTargets();
  }

  return Object.assign(api, { init, render, setHi, KEYS, scenes: Object.keys(SCENES) });
})();
