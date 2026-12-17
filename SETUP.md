# BioSim OR: How to set up and play (console version)

**English** | [繁體中文](SETUP.zh-TW.md)

BioSim OR is a surgery simulator that runs in the terminal, in English and Traditional Chinese.
You get a random patient case, read each surgery step, and pick the right move while watching the patient's vital signs.

To try it, you build the game from the code (Windows, Mac or Linux).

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

---

## Something not working?

| Problem | Fix |
|---|---|
| `'cl' is not recognized` | You are in a normal PowerShell. Open **Developer PowerShell for VS** instead (Step 2, Windows). |
| Chinese text shows as `???` or strange symbols | Windows: rebuild with `/utf-8` in the command. Also try running the game in **Windows Terminal**. |
| Chinese text shows as empty boxes | Your terminal font has no Chinese characters. Use Windows Terminal, or change the terminal font. |
| `cannot open output file build\biosim.exe` | The `build` folder is missing. Run `mkdir build` first. |

