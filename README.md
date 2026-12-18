# BioSim OR

## ⬇ [Download the game (BioSimOR.html)](web/dist/BioSimOR.html)

1. Click the link above, then click the **Download raw file** button (the ⬇ icon at the top right of the file).
2. Double-click the downloaded **BioSimOR.html**. It opens in your web browser and plays offline, with nothing to install.

> **💻 Best played on a computer (PC or laptop).** The game is one wide screen made for a mouse and keyboard. It also works on a phone held sideways, but everything is smaller there. A phone can't open the downloaded file from its Files app: see **[Play on a phone](SETUP.md#play-on-a-phone)** ([中文](SETUP.zh-TW.md#在手機上玩)).

A surgery simulator that runs in the terminal, written in C++, in English and Traditional Chinese.
You get a random patient case (inguinal hernia repair or heart PCI), read each surgery step, and pick the right move while watching the patient's vital signs. Mistakes make the vitals worse; at the end you get a grade from S to F.

There is also a **website version** in the `web/` folder: the same game in a pixel-art operating room, played in the browser.

## How to set up and play

See the setup guide: **[SETUP.md](SETUP.md)** (English) | **[SETUP.zh-TW.md](SETUP.zh-TW.md)** (繁體中文)

## Website version

Open **`web/index.html`** in a web browser (double-click it). Nothing needs to be installed.

- The same C++ engine runs the game. It is compiled to WebAssembly into `web/biosim.js`, so the rules, steps and grades are exactly the same as the console game.
- The screen is one fixed operating room: vital signs on the left, a monitor that shows a zoomed pixel-art view of the body for each step, and Dr. Mei's box at the bottom with the choices.
- Pick **English** or **中文** in the top-right corner. Only one language is shown at a time.
- **Recommended: play on a computer.** With a mouse, pointing at a choice lights up its spot on the monitor before you pick, and the keyboard shortcuts work.
- **On a phone:** turn it sideways. Held upright, the game shows a "Turn your phone sideways" message (you can tap **Play anyway**). On touch screens the choices in Dr. Mei's box are taller and the A/B/C markers are easier to tap. There is no hover on a phone, so tapping a choice picks it straight away. To open the game on a phone, your computer sends it over Wi-Fi: see [Play on a phone](SETUP.md#play-on-a-phone).
- To share the game with someone who doesn't have the code, send **`web/dist/BioSimOR.html`**. It is one file with the engine, pictures and fonts packed inside, and it plays offline. Make it again with `python web/pack.py`.
- See [SETUP.md](SETUP.md#website-version) for the controls, sharing the single file, and how to rebuild `biosim.js` after changing the C++ code.

## File tree

```
Group_Project_BioSim/
├── main.cpp            Starts the game and runs the main menu
├── consoleUI.h/.cpp    Draws every screen and runs one surgery from start to end
├── inputUtil.h         Reads the player's typed input safely
├── surgery.h/.cpp      The game rules: steps, mistakes, bleeding and grading
├── surgeryStep.h/.cpp  The question book: every step, choice and its effect
├── patient.h/.cpp      The patient and the two random cases
├── vitalSigns.h/.cpp   The patient's vital signs and how they change
├── glossary.h/.cpp     The medical terms menu
├── SETUP.md            Setup guide (English)
├── SETUP.zh-TW.md      Setup guide (Traditional Chinese)
├── web/                Website version (open index.html)
│   ├── index.html      The page: every screen of the website game
│   ├── style.css       The pixel look and the Toca Boca colors
│   ├── game.js         Draws the screens and sends the player's choices to the engine
│   ├── monitor.js      Draws the pixel-art anatomy monitor for each step
│   ├── bridge.cpp      Connects the C++ engine to the web page
│   ├── biosim.js       The C++ engine compiled for the browser (made by build.sh / build.bat)
│   ├── build.sh        Rebuilds biosim.js (Mac, Linux, Git Bash)
│   ├── build.bat       Rebuilds biosim.js (Windows)
│   ├── pack.py         Packs the whole website into one file to share
│   ├── dist/
│   │   └── BioSimOR.html   The single file to send to friends (made by pack.py)
│   └── assets/         Operating room pictures, doctor and patient portraits
├── .gitignore          Tells Git to skip build files (.obj, .exe, build/) and downloaded fonts
└── .vscode/
    ├── settings.json   Hides build files in the VS Code file explorer
    └── tasks.json      VS Code build task (Mac clang, single file)
```

## What each file does

| File | What it does |
|---|---|
| `main.cpp` | Where the program starts. Turns on UTF-8 and colors on Windows, shows the main menu (start a random surgery, glossary, exit), and creates and deletes each surgery. |
| `consoleUI.h/.cpp` | Everything the player sees: welcome screen, menu, patient briefing, each step with the vital signs monitor, feedback, red alert and the final summary. It also runs one surgery: reads the choice, handles hints (H), the glossary (G) and the bleeding control steps. |
| `inputUtil.h` | A small template that reads one line of input and checks it is a valid number or letter. Throws an error on bad input so the game can ask again. |
| `surgery.h/.cpp` | The game engine. Keeps track of the current step, checks each choice (correct, retry, move on or fatal), applies the effects to the patient, handles bleeding control (up to 3 tries) and gives the final grade. `InguinalHernia` and `AMI_PCI` are the two surgeries built on it. |
| `surgeryStep.h/.cpp` | Data only. Every step of both surgeries: the situation, the 3 choices, how serious each wrong choice is, and how each choice changes the vitals. Also holds the case info (tips and takeaways). |
| `patient.h/.cpp` | The patient being operated on: name, age, complaint, vital signs, complications, mistakes and hints left. Also holds the two random patient cases and picks one at random. |
| `vitalSigns.h/.cpp` | Blood pressure, heart rate, oxygen and blood loss. Applies changes, keeps values in a safe range, checks for warning and critical levels, and prints the vital signs monitor. |
| `glossary.h/.cpp` | A menu of anatomy and medical terms used in the two surgeries, with English and Chinese explanations. Opening it does not count as a mistake. |
| `web/bridge.cpp` | The website's link to the engine. Wraps one surgery in a `WebGame` object the page can call (start, choose, stop the bleeding, hint, quit) and returns the game state as JSON. It only reads the engine; it does not change the rules. |
| `web/game.js` | Runs the website screens: main menu, pre-op briefing, operating room, post-op report and glossary. Shows only the chosen language, adds the home button (retry or back to menu), and passes every choice to the engine. |
| `web/monitor.js` | Draws the monitor in the operating room: a zoomed pixel-art view of the body for each of the 10 steps, plus the bleeding emergency. Markers A, B and C show where each choice happens and light up together with the choices in Dr. Mei's box. |
| `web/index.html`, `web/style.css` | The page layout and its pixel style. The game is one fixed 1312 x 816 screen that scales to fit the window, so it never scrolls. On touch screens `style.css` makes the choices and markers bigger, and `index.html` has the "Turn your phone sideways" message for phones held upright. |
| `web/pack.py` | Makes `web/dist/BioSimOR.html`: puts the page, the scripts, the engine, the pictures (as smaller WebP) and the fonts (only the characters the game uses) into one HTML file that works with no internet. Needs `pip install fonttools pillow`. |

## How the files connect

The engine files never print to the screen or read input; only `consoleUI` and `main` talk to the player.

```
vitalSigns  ←  surgeryStep  ←  patient  ←  surgery  ←  consoleUI  ←  main
(numbers)      (questions)     (who)       (rules)     (screens)     (start)
```

The website uses the same engine. It swaps `consoleUI` and `main` for the web files:

```
surgery  ←  web/bridge.cpp  ←  web/game.js + web/monitor.js  ←  web/index.html
(rules)     (link to page)      (screens and monitor)            (the page)
```

Each arrow means "is used by": for example, `surgery` uses `patient`, and `consoleUI` uses `surgery`.
