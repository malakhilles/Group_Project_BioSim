// game.js
// Draws the website screens and sends the player's clicks to the C++ engine.
// All game rules (steps, vitals, bleeding, grading) run in C++ (bridge.cpp);
// this file only shows the results, like consoleUI.cpp does in the console game.
//
// Language: the C++ engine gives every text in English AND Chinese.
// The player picks one language, and this file shows only that half.

let Engine = null;   // the compiled C++ module
let game = null;     // the C++ WebGame object
let locked = false;  // true while feedback is shown and the player must press Continue
let lang = 'en';     // 'en' or 'zh'

// what is on screen now, so it can be drawn again when the language changes
let lastBrief = null;
let lastSummary = null;
let lastDraw = null;   // { picked, kind, s } for the operating room
let feedback = null;   // Dr. Mei's answer after a choice, shown until Continue
let hintNote = null;   // { stepId, text } the hint asked for on this step

const $ = (id) => document.getElementById(id);
const screens = ['loading', 'menu', 'briefing', 'or', 'summary'];

// ----- Language -----

// t('Hello', '你好') returns the text for the chosen language
function t(en, zh) {
  return lang === 'zh' ? zh : en;
}

const CJK = /[㐀-鿿　-〿＀-￯]/;

// The C++ text comes as "English\nChinese", "English (Chinese)" or "English Chinese".
// Split it into its two parts.
function splitText(text) {
  const lines = text.split('\n').map((l) => l.trim()).filter(Boolean);
  if (lines.length > 1) {
    const en = lines.filter((l) => !CJK.test(l));
    const zh = lines.filter((l) => CJK.test(l));
    if (en.length && zh.length) return { en: en.join('\n'), zh: zh.join('\n') };
  }
  const line = text.trim();
  const m = line.match(/^(.*?)\s*[(（]([^()（）]*[一-鿿][^()（）]*)[)）]\s*$/);
  if (m) {
    let en = m[1].trim(), zh = m[2].trim();
    const num = en.match(/^\d+\.\s*/);           // "1. Skin incision (皮膚切開)" keeps its number
    if (num && !/^\d/.test(zh)) zh = num[0] + zh;
    return { en, zh };
  }
  const i = line.search(CJK);
  if (i > 0) return { en: line.slice(0, i).trim(), zh: line.slice(i).trim() };
  return { en: line, zh: line };
}

// The engine names complications in English only; these are their Chinese names.
const COMPLICATIONS_ZH = {
  'Femoral-region bleeding': '股部出血',
  'Ilioinguinal nerve injury': '髂腹股溝神經損傷',
  'Vas deferens & testicular artery transection': '輸精管與睪丸動脈斷裂',
  'Small bowel laceration': '小腸撕裂傷',
  'Unnecessary bowel resection': '不必要的腸切除',
  'Femoral vessel puncture': '股血管誤穿',
  'Spermatic cord strangulation/ischemia': '精索絞窄／缺血',
  'Massive ischemic stroke': '大面積缺血性中風',
  'Ventricular arrhythmia': '心室心律不整',
  'Coronary rupture / tamponade': '冠狀動脈破裂／心包填塞',
  'Stent malapposition': '支架貼壁不良'
};

// "English" -> "English\nChinese" when we know the Chinese name, so pickText can choose
function withChinese(text) {
  const zh = COMPLICATIONS_ZH[(text || '').trim()];
  return zh ? text.trim() + '\n' + zh : text;
}

// the chosen language's half of a C++ text (English if there is no Chinese)
function pickText(text) {
  const parts = splitText(text);
  return lang === 'zh' ? (parts.zh || parts.en) : parts.en;
}

function setLanguage(newLang) {
  lang = newLang;
  try { localStorage.setItem('biosim-lang', lang); } catch (e) { /* file:// may block storage */ }
  document.documentElement.lang = lang === 'zh' ? 'zh-Hant' : 'en';
  document.body.classList.toggle('lang-zh', lang === 'zh');

  // fixed labels in index.html
  document.querySelectorAll('[data-en]').forEach((node) => {
    node.textContent = lang === 'zh' ? node.dataset.zh : node.dataset.en;
  });
  document.querySelectorAll('[data-label-en]').forEach((node) => {
    const label = lang === 'zh' ? node.dataset.labelZh : node.dataset.labelEn;
    node.setAttribute('aria-label', label);
    node.title = label;
  });
  document.querySelectorAll('.lang-btn').forEach((b) => {
    b.setAttribute('aria-pressed', String(b.dataset.lang === lang));
  });

  // the screen that is open now
  if (!$('screen-briefing').hidden && lastBrief) drawBriefing(lastBrief);
  if (!$('screen-or').hidden && lastDraw) drawOR(lastDraw.picked, lastDraw.kind, lastDraw.s);
  if (!$('screen-summary').hidden && lastSummary) drawSummary(lastSummary);
  if (!$('glossary').hidden) fillGlossary();
}

// ----- Small helpers -----

function show(name) {
  screens.forEach((s) => { $('screen-' + s).hidden = (s !== name); });
}

function state() {
  return JSON.parse(game.state());
}

function el(tag, className, text) {
  const node = document.createElement(tag);
  if (className) node.className = className;
  if (text !== undefined) node.textContent = text;
  return node;
}

function fillList(list, items) {
  list.replaceChildren();
  items.forEach((item) => list.append(el('li', '', pickText(item))));
}

// ----- Vital signs -----
// Warning limits are the same as vitalSigns::isWarning() in vitalSigns.cpp

function drawVitals(box, v) {
  const tiles = [
    { label: t('BP', '血壓'), value: v.bp, unit: 'mmHg', warn: v.bp < 90, frac: v.bp / 200 },
    { label: t('HR', '心率'), value: v.hr, unit: 'bpm', warn: v.hr > 120 || v.hr < 50, frac: v.hr / 180 },
    { label: t('SpO2', '血氧'), value: v.o2, unit: '%', warn: v.o2 < 92, frac: v.o2 / 100 },
    { label: t('Blood loss', '失血量'), value: v.bl, unit: 'mL', warn: v.bl > 500, frac: v.bl / 1200 }
  ];
  box.replaceChildren();
  tiles.forEach((tile) => {
    const box2 = el('div', 'vital' + (tile.warn ? ' warn' : ''));
    const row = el('div', 'vital-row');
    row.append(el('span', 'vital-value', String(Math.round(tile.value))));
    row.append(el('span', '', tile.unit));
    row.append(el('span', 'vital-flag', tile.warn ? t('WARN', '警告') : t('OK', '正常')));
    const bar = el('div', 'bar');
    const on = Math.round(Math.min(1, Math.max(0, tile.frac)) * 10);
    for (let i = 0; i < 10; i++) bar.append(el('span', i < on ? 'on' : ''));
    box2.append(el('span', 'vital-label', tile.label), row, bar);
    box.append(box2);
  });
}

// ----- Screens -----

function showMenu() {
  closeHome();
  locked = false;
  feedback = null;
  hintNote = null;
  game.quit();
  $('menu-total').textContent = state().totalSurgeries;
  show('menu');
}

function startSurgery() {
  game.start(0);   // 0 = random case, like the console menu
  drawBriefing(state());
  show('briefing');
}

function drawBriefing(s) {
  lastBrief = s;
  $('brief-title').textContent = pickText(s.surgeryTitle);
  $('brief-patient').textContent = t(s.patient.name + ', ' + s.patient.age, s.patient.name + '，' + s.patient.age + ' 歲');
  const hernia = /hernia/i.test(s.surgeryTitle);
  $('brief-portrait').src = hernia ? 'assets/patient-hernia.png' : 'assets/patient-pci.png';
  $('brief-portrait').alt = t('Patient: ' + s.patient.name, '病人：' + s.patient.name);
  $('brief-complaint').replaceChildren(el('p', 'main-line', pickText(s.patient.complaint)));
  fillList($('brief-tips'), s.tips);
  fillList($('brief-map'), s.stepMap);
}

function enterOR() {
  game.enterOR();
  locked = false;
  feedback = null;
  hintNote = null;
  show('or');        // show first, so the monitor can measure its name tags
  drawOR();
}

// Dr. Mei's answer after a choice; extra = short notes [{ en, zh }]
function say(tagEn, tagZh, color, text, extra) {
  feedback = { tagEn, tagZh, color, text, extra: extra || [] };
}

const TAG_COLORS = { yellow: '#F6C543', teal: '#8ED1C6', pink: '#F08A9B' };

function drawOR(picked = -1, kind = null, s = state()) {
  if (s.phase === 'over') {
    drawSummary(s);
    return;
  }
  lastDraw = { picked, kind, s };
  $('or-patient').textContent = t(s.patient.name + ', ' + s.patient.age, s.patient.name + '，' + s.patient.age + ' 歲');
  $('or-surgery').textContent = pickText(s.surgeryTitle);
  $('or-hints').textContent = s.hintsLeft;
  $('or-errors').textContent = s.errors;
  drawVitals($('vitals'), s.vitals);
  $('vit-status').textContent = s.vitals.warning ? t('WARNING', '警告') : t('STABLE', '穩定');
  // the case class picks the room picture (man = hernia, woman = PCI) and moves the incision marker
  const hernia = /hernia/i.test(s.surgeryTitle);
  const room = $('screen-or');
  room.classList.toggle('case-hernia', hernia);
  room.classList.toggle('case-pci', !hernia);
  room.classList.toggle('warn', s.vitals.warning);
  $('blood').hidden = s.vitals.bl <= 100;

  const bleeding = s.phase === 'bleeding';
  drawMonitor(s, bleeding, picked, kind);
  drawDialogue(s, bleeding ? s.hemoOptions : s.step.options, bleeding);
}

// the monitor on the right: title, progress, the zoomed picture and a line of help
function drawMonitor(s, bleeding, picked, kind) {
  $('monitor').classList.toggle('bleeding', bleeding);
  const pips = $('pips');
  pips.replaceChildren();
  for (let i = 1; i <= s.stepCount; i++) {
    pips.append(el('span', i < s.stepNumber ? 'done' : (i === s.stepNumber ? 'now' : '')));
  }
  if (bleeding) {
    $('step-id').textContent = t('STOP', '止血');
    $('step-title').textContent = t('BLEEDING · Emergency hemostasis', '出血・緊急止血');
    $('step-count').textContent = t('ATTEMPT ' + s.hemoAttempt + '/3', '第 ' + s.hemoAttempt + '/3 次');
  } else {
    $('step-id').textContent = s.step.id;
    $('step-title').textContent = pickText(s.step.title);
    $('step-count').textContent = t('STEP ', '步驟 ') + s.stepNumber + '/' + s.stepCount;
  }
  Monitor.lang = lang;
  Monitor.render(bleeding ? 'BLEED' : s.step.id, { picked, kind, locked });

  const foot = $('mon-foot');
  const hint = hintNote && !bleeding && hintNote.stepId === s.step.id ? hintNote : null;
  foot.classList.toggle('hint', !!hint);
  foot.replaceChildren();
  if (hint) {
    foot.append(el('b', '', t('HINT', '提示')), document.createTextNode(pickText(hint.text)));
  } else if (locked) {
    foot.textContent = t('Your choice is marked on the monitor.', '你的選擇已標示在螢幕上。');
  } else if (matchMedia('(pointer: coarse)').matches) {
    // phones and tablets: there is no pointer to hover with
    foot.textContent = t('Letters A, B and C show where each choice happens. Tap a choice or a marker to choose it.',
      '字母 A、B、C 標示每個選項的位置。點選項或螢幕上的標記就能選擇。');
  } else {
    foot.textContent = t('Point at a choice in Dr. Mei\u2019s box to see where it happens. Click a marker to choose it.',
      '把游標移到梅醫師的選項上，就能看到位置；也可以直接點螢幕上的標記。');
  }
}

// Dr. Mei's box: the question and the choices, or her answer after a choice
function drawDialogue(s, optionTexts, bleeding) {
  const tag = $('dlg-tag'), text = $('dlg-text'), chat = $('dlg-choices');
  text.replaceChildren();
  chat.replaceChildren();
  if (locked && feedback) {
    tag.textContent = t(feedback.tagEn, feedback.tagZh);
    tag.style.background = TAG_COLORS[feedback.color];
    text.append(el('p', 'main-line', pickText(feedback.text)));
    feedback.extra.forEach((note) => text.append(el('p', 'note', t(note.en, note.zh))));
    chat.hidden = true;
  } else {
    if (bleeding) {
      tag.textContent = t('BLEEDING', '出血');
      tag.style.background = TAG_COLORS.pink;
      text.append(el('p', 'main-line question', t('The patient is bleeding! How do you stop it?', '病人正在出血！你要怎麼止血？')));
    } else {
      tag.textContent = t('STEP ', '步驟 ') + s.stepNumber + '/' + s.stepCount;
      tag.style.background = TAG_COLORS.yellow;
      text.append(el('p', 'main-line question', pickText(s.step.scenario)));
    }
    chat.hidden = false;
    optionTexts.forEach((option, i) => {
      const row = el('button', 'chat-row');
      row.type = 'button';
      row.dataset.choice = i;
      row.append(el('span', 'chat-key', Monitor.KEYS[i]), el('span', 'chat-text', pickText(option)));
      row.addEventListener('mouseenter', () => lightChoice(i));
      row.addEventListener('mouseleave', () => lightChoice(-1));
      row.addEventListener('focus', () => lightChoice(i));
      row.addEventListener('blur', () => lightChoice(-1));
      row.addEventListener('click', () => pick(i));
      chat.append(row);
    });
  }
  $('dlg-continue').hidden = !locked;
  $('step-tools').hidden = bleeding || locked;   // hint and glossary only while choosing a step
}

// light up choice i (-1 = none) in Dr. Mei's box and on the monitor
function lightChoice(i) {
  document.querySelectorAll('.chat-row').forEach((row) => row.classList.toggle('lit', Number(row.dataset.choice) === i));
  Monitor.setHi(locked ? -1 : i);
}
Monitor.onHover = lightChoice;
Monitor.onPick = (i) => pick(i);

// the player picked option i (0..2) on a step or during bleeding
function pick(i) {
  if (locked) return;
  const before = state();
  if (before.phase !== 'step' && before.phase !== 'bleeding') return;

  if (before.phase === 'bleeding') {
    const r = JSON.parse(game.hemostasis(i + 1));
    locked = true;
    if (r.result === 'controlled') {
      say('CONTROLLED', '已止血', 'teal', 'Bleeding controlled.\n出血已控制。');
    } else if (r.result === 'again') {
      say('STILL BLEEDING', '持續出血', 'pink', 'The bleeding continues! Try again.\n出血持續！請再試一次。');
    } else {
      say('FAILED', '失敗', 'pink', 'Uncontrolled hemorrhage.\n無法控制的大出血。');
    }
    drawORKeepStep(before, i, r.result === 'controlled' ? 'good' : 'bad');
    $('dlg-continue').focus();
    return;
  }

  const r = JSON.parse(game.choose(i));
  locked = true;
  const extra = [];
  if (r.complication && r.outcome !== 'fatal') {
    const c = splitText(withChinese(r.complication));
    extra.push({ en: 'Complication: ' + c.en, zh: '併發症：' + (c.zh || c.en) });
  }
  if (r.outcome === 'retry') extra.push({ en: 'Try this step again.', zh: '請重新選擇這一步。' });
  if (r.outcome === 'advance') extra.push({ en: 'The surgery moves on.', zh: '手術繼續進行下一步。' });
  if (r.bleeding) extra.push({ en: 'Bleeding! Emergency hemostasis is next.', zh: '出血了！接下來要緊急止血。' });

  if (r.outcome === 'correct') say('CORRECT', '正確', 'teal', r.feedback, extra);
  else if (r.outcome === 'fatal') say('FATAL', '致命', 'pink', r.feedback, extra);
  else say('MISTAKE', '失誤', 'pink', r.feedback, extra);

  drawORKeepStep(before, i, r.outcome === 'correct' ? 'good' : 'bad');
  $('dlg-continue').focus();
}

// After an answer the engine may already be on the next step. Keep showing the
// step the player answered (with the result) until they press Continue.
function drawORKeepStep(before, picked, kind) {
  const now = state();
  const shown = Object.assign({}, now, {
    phase: before.phase, step: before.step, stepNumber: before.stepNumber, hemoAttempt: before.hemoAttempt
  });
  drawOR(picked, kind, shown);   // the old step with the new vitals
}

function continueGame() {
  if (!locked) return;
  locked = false;
  feedback = null;
  const s = state();
  if (s.phase === 'over') {
    drawSummary(s);
    return;
  }
  drawOR();
}

// the hint shows at the bottom of the monitor until the step changes
function useHint() {
  const s = state();
  if (locked || s.phase !== 'step') return;
  const text = game.hint();
  hintNote = { stepId: s.step.id, text: text || 'No hints left.\n沒有提示了。' };
  drawOR();
}

// move the keyboard focus up or down the list of choices
function moveChoice(dir) {
  const rows = [...document.querySelectorAll('.chat-row')];
  if (!rows.length) return;
  const at = rows.indexOf(document.activeElement);
  const next = at < 0 ? (dir > 0 ? 0 : rows.length - 1) : (at + dir + rows.length) % rows.length;
  rows[next].focus();
}

function drawSummary(s) {
  lastSummary = s;
  $('sum-alert').hidden = !s.failed;
  $('sum-reason').textContent = t('Cause: ', '原因：') + pickText(withChinese(s.failReason || ''));
  $('sum-head').style.background = s.failed ? '#C8374A' : '';
  $('sum-grade').textContent = s.grade;
  $('sum-grade').classList.toggle('fail', s.grade === 'F');
  $('sum-title').textContent = pickText(s.surgeryTitle);
  $('sum-outcome').textContent = s.failed ? t('FAILED', '手術失敗') : t('SUCCESS', '手術成功');
  $('sum-errors').textContent = s.errors;
  fillList($('sum-comps'), s.complications.length ? s.complications.map(withChinese) : ['None (無)']);
  drawVitals($('sum-vitals'), s.vitals);
  fillList($('sum-takeaways'), s.takeaways);
  show('summary');
}

// ----- Glossary pop-up -----

function fillGlossary() {
  const list = $('gl-list');
  list.replaceChildren();
  JSON.parse(Engine.glossaryJson()).forEach(([term, meaning]) => {
    list.append(el('dt', '', pickText(term)), el('dd', '', pickText(meaning)));
  });
}

function openGlossary() {
  fillGlossary();
  $('glossary').hidden = false;
  $('glossary').querySelector('[data-action=close-glossary]').focus();
}

function closeGlossary() {
  $('glossary').hidden = true;
}

// ----- Home button: ask first, then retry the same case or go back to the menu -----

function openHome() {
  $('confirm-home').hidden = false;
  $('confirm-home').querySelector('[data-action=close-home]').focus();
}

function closeHome() {
  if ($('confirm-home').hidden) return;
  $('confirm-home').hidden = true;
  if (!$('screen-or').hidden) $('home-btn').focus();
}

// start the same case again from step 1 (nothing from the old try is kept or counted)
function retryCase() {
  const hernia = /hernia/i.test(state().surgeryTitle);
  closeHome();
  locked = false;
  game.quit();
  game.start(hernia ? 1 : 2);
  enterOR();
}

// ----- Buttons and keyboard -----

const actions = {
  start: startSurgery,
  glossary: openGlossary,
  'close-glossary': closeGlossary,
  enter: enterOR,
  continue: continueGame,
  hint: useHint,
  menu: showMenu,
  home: openHome,
  'close-home': closeHome,
  retry: retryCase
};

document.addEventListener('click', (e) => {
  const langBtn = e.target.closest('[data-lang]');
  if (langBtn) { setLanguage(langBtn.dataset.lang); return; }
  // "Play anyway" on the turn-your-phone message: hide it until the page is opened again
  if (e.target.closest('#rotate-ok')) { document.body.classList.add('rotate-ok'); return; }
  const btn = e.target.closest('[data-action]');
  if (btn && game) actions[btn.dataset.action]();
});

document.addEventListener('keydown', (e) => {
  if (!game || e.ctrlKey || e.metaKey || e.altKey) return;
  const key = e.key.toLowerCase();
  if (!$('confirm-home').hidden) {
    if (key === 'escape') closeHome();
    return;
  }
  if (!$('glossary').hidden) {
    if (key === 'escape') closeGlossary();
    return;
  }
  if (!$('screen-menu').hidden) {
    if (key === '1') startSurgery();
    if (key === '2') openGlossary();
  } else if (!$('screen-or').hidden) {
    const choice = { 1: 0, 2: 1, 3: 2, a: 0, b: 1, c: 2 }[key];
    if (choice !== undefined && !locked) pick(choice);
    if ((key === 'arrowdown' || key === 'arrowup') && !locked) { e.preventDefault(); moveChoice(key === 'arrowdown' ? 1 : -1); }
    if (key === 'h') useHint();
    if (key === 'g' && state().phase === 'step') openGlossary();
    if (key === 'enter' && locked) { e.preventDefault(); continueGame(); }
    if (key === 'escape') openHome();
  }
});

// ----- Fixed screen: scale the 1312 x 816 game to fit the window (no scrolling) -----

function fitStage() {
  const scale = Math.min(window.innerWidth / 1312, window.innerHeight / 816);
  $('stage').style.setProperty('--scale', String(scale));
}
window.addEventListener('resize', fitStage);
fitStage();

// ----- Start: pick the language, then load the C++ engine -----

(function chooseStartLanguage() {
  let saved = null;
  try { saved = localStorage.getItem('biosim-lang'); } catch (e) { /* ignore */ }
  const browserZh = (navigator.language || '').toLowerCase().startsWith('zh');
  setLanguage(saved || (browserZh ? 'zh' : 'en'));
})();

Monitor.init($('mon-screen'));

createBioSim().then((module) => {
  Engine = module;
  game = new Engine.WebGame();
  showMenu();
}).catch((err) => {
  $('screen-loading').querySelector('p').textContent = t('Could not load the game engine: ', '無法載入遊戲引擎：') + err;
});
