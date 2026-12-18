# BioSim OR: How to set up and play

**English** | [繁體中文](SETUP.zh-TW.md)

BioSim OR is a surgery simulator that runs in the terminal, in English and Traditional Chinese.
You get a random patient case, read each surgery step, and pick the right move while watching the patient's vital signs.

There are two versions:

- **Console version:** you build the game from the code (Windows, Mac or Linux). See [Setup](#setup).
- **Website version:** open one file in your browser, nothing to install. See [Website version](#website-version).

**Just want to play?** Get the single file **`BioSimOR.html`** (in `web/dist/`, or ask us for it) and double-click it. You don't need the code or the internet. On a phone, see [Play on a phone](#play-on-a-phone).

---

## Setup

### Step 1: Get the code

Pick one of these:

- **With Git:**
  ```
  git clone https://github.com/malakhilles/Group_Project_BioSim.git
  cd Group_Project_BioSim
  ```
- **Without Git:** open https://github.com/malakhilles/Group_Project_BioSim, click the green **Code** button, then **Download ZIP**, and unzip it.

If the page says "404" or "not found", the repository is private. Ask us to add you, or ask for a ZIP of the code.

### Step 2: Build and run

#### Windows (Visual Studio compiler)

1. Install **Visual Studio Community** (free): https://visualstudio.microsoft.com/
   During the install, tick **"Desktop development with C++"**. That is the only part you need.
2. Press the Windows key, search for **Developer PowerShell for VS**, and open it.
   (A normal PowerShell won't work, because it can't find the compiler.)
3. Go to the game folder, for example:
   ```
   cd "C:\Users\YourName\Downloads\Group_Project_BioSim"
   ```
4. Build the game (only `mkdir build` is needed the first time):
   ```
   mkdir build
   cl /nologo /utf-8 /std:c++17 /EHsc *.cpp /Fo:build\ /Fe:build\biosim.exe
   ```
   `/utf-8` matters: without it the Chinese text comes out garbled.
5. Play:
   ```
   .\build\biosim.exe
   ```

#### Mac

1. Open **Terminal** and install the compiler (only once):
   ```
   xcode-select --install
   ```
2. Go to the game folder, build, and play:
   ```
   cd ~/Downloads/Group_Project_BioSim
   mkdir -p build
   clang++ -std=c++17 *.cpp -o build/biosim
   ./build/biosim
   ```

#### Linux

```
cd Group_Project_BioSim
mkdir -p build
g++ -std=c++17 *.cpp -o build/biosim
./build/biosim
```

---

## How to play

1. On the main menu, type a number and press **Enter**:

   | Key | What it does |
   |---|---|
   | `1` | Start a random surgery (hernia repair or heart PCI) |
   | `2` | Open the glossary of medical terms |
   | `3` | Exit |

2. Read the patient briefing, then press **Enter**.
3. At each surgery step, you see the vital signs monitor, the situation, and 3 choices:

   | Key | What it does |
   |---|---|
   | `1` `2` `3` | Pick a choice |
   | `H` | Get a hint (you have 2 per surgery) |
   | `G` | Open the glossary |

4. Watch the vital signs (blood pressure, heart rate, oxygen, blood loss). Mistakes make them worse.
   If the patient starts bleeding, you get up to 3 tries to stop it.
5. At the end you get a grade: **S**, **A**, **B**, or **F** (failed).
   A fatal mistake, uncontrolled bleeding, or vital signs reaching a critical level ends the surgery early.

## Website version

The same game also runs in a web browser, with a pixel-art operating room. Nothing needs to be installed.

### Play

1. Get the code (Step 1 above).
2. Open the `web` folder and double-click **`index.html`**. It opens in your browser (Chrome, Edge, Firefox or Safari).
3. Pick **English** or **中文** in the top-right corner. The game remembers your choice.

Keep the internet on the first time: the pixel fonts come from Google Fonts. Without internet the game still works, with a plain font.

### Controls

| Key or click | What it does |
|---|---|
| `1` on the menu | Start a random surgery (hernia repair or heart PCI) |
| `2` on the menu | Open the glossary |
| `A` `B` `C` or `1` `2` `3` | Pick a choice |
| `↑` `↓` then `Enter` | Move through the choices and pick one |
| Point at a choice | Its spot lights up on the monitor (and the other way round) |
| Click a marker on the monitor | Pick that choice |
| `H` | Get a hint; it shows under the monitor (2 per surgery) |
| `G` | Open the glossary |
| `Enter` | Continue after Dr. Mei's answer |
| `Esc` or the house button | Leave the surgery: retry this case, go back to the menu, or keep operating |

The rules, the vital signs and the grades are the same as in the console game.

### Play on a phone

A computer is recommended, but you can also play on a phone held sideways.

Opening the downloaded `BioSimOR.html` in the iPhone **Files** app (or an Android file manager) only shows text or a blank preview. The game has to run in a browser, and phone browsers only open games from a web address. So let your computer send the game to the phone:

1. Connect the computer and the phone to the **same Wi-Fi**. If that Wi-Fi stops devices from reaching each other (common at schools and offices), turn on the phone's **Personal Hotspot** and connect the computer to it.
2. Find the computer's address:
   - **Windows:** run `ipconfig` and look for **IPv4 Address** under Wi-Fi, for example `172.20.10.3`.
   - **Mac:** run `ipconfig getifaddr en0`.
3. On the computer, in the project folder, run (needs **Python 3**; on Mac type `python3`):
   ```
   python -m http.server 8000 --directory web/dist
   ```
   If you only have the single file, run `python -m http.server 8000` in the folder that has `BioSimOR.html`.
   On Windows, click **Allow** if asked. On a hotspot Windows calls the network **Public**, so tick **Public networks** too.
4. On the phone, open **Safari** (iPhone) or **Chrome** (Android) and go to `http://<the address>:8000/BioSimOR.html`, for example `http://172.20.10.3:8000/BioSimOR.html`.
5. Turn the phone sideways and play. For an icon on the home screen: **Share → Add to Home Screen** (Safari) or **⋮ → Add to Home screen** (Chrome).
6. When you are done, press `Ctrl+C` on the computer. The link only works while this command is running.

On a phone there is no hover: tapping a choice or a marker picks it straight away.

### Share it as one file

**`web/dist/BioSimOR.html`** is the whole website game in one file: the engine, the pictures and the fonts are all inside. Send just this file to a friend (by chat, email or a USB stick). They double-click it and play, with no code, no install and no internet.

If you change anything in `web/` (or rebuild `biosim.js`), make the file again so it has your changes:

1. Install **Python 3**, then once: `pip install fonttools pillow`
2. In the project folder, run: `python web/pack.py`
3. The new file is in `web/dist/BioSimOR.html`.

The first run needs the internet: it downloads the two fonts into `web/.fontcache/` (Git skips this folder). Later runs use the saved fonts.

### Rebuild after changing the C++ code (only for developers)

`web/biosim.js` is the C++ engine compiled for the browser. Playing does not need any tools. If you change the engine files (`surgery`, `surgeryStep`, `patient`, `vitalSigns`) or `web/bridge.cpp`, rebuild it:

1. Install **Emscripten**: https://emscripten.org/docs/getting_started/downloads.html
2. Build:
   - **Windows:** open the **Emscripten Command Prompt** (`emsdk\emcmdprompt.bat`), then run `web\build.bat`.
   - **Mac / Linux / Git Bash:** run `emsdk_env` as the Emscripten page says, then `sh web/build.sh`.
3. Reload `index.html` in the browser.
4. Run `python web/pack.py` to update the single file too (see Share it as one file).

---

## Something not working?

| Problem | Fix |
|---|---|
| `'cl' is not recognized` | You are in a normal PowerShell. Open **Developer PowerShell for VS** instead (Step 2, Windows). |
| Chinese text shows as `???` or strange symbols | Windows: rebuild with `/utf-8` in the command. Also try running the game in **Windows Terminal**. |
| Chinese text shows as empty boxes | Your terminal font has no Chinese characters. Use Windows Terminal, or change the terminal font. |
| `cannot open output file build\biosim.exe` | The `build` folder is missing. Run `mkdir build` first. |
| Website: stuck on "Loading the operating room…" or "Could not load the game engine" | `web/biosim.js` is missing. Download the code again, or rebuild it (see Website version). |
| Website: the letters look plain, not pixel style | `index.html` loads the fonts from the internet. Connect and reload the page, or play `web/dist/BioSimOR.html`, which has the fonts inside. |
| Website: the single file plays an older version | It was made before your changes. Run `python web/pack.py` again. |
| Phone: the game shows up as text or a blank page | The Files app can't run the game. Open it in Safari or Chrome through your computer (see Play on a phone). |
| Phone: Safari or Chrome can't connect | Check that the phone and the computer are on the same Wi-Fi or hotspot, the `http.server` command is still running, and Windows Firewall allows Python on **Public** networks. The address can change when you reconnect, so check it again with `ipconfig`. |

