# BioSim OR

A surgery simulator that runs in the terminal, written in C++, in English and Traditional Chinese.
You get a random patient case (inguinal hernia repair or heart PCI), read each surgery step, and pick the right move while watching the patient's vital signs. Mistakes make the vitals worse; at the end you get a grade from S to F.

## How to set up and play

See the setup guide: **[SETUP.md](SETUP.md)** (English) | **[SETUP.zh-TW.md](SETUP.zh-TW.md)** (繁體中文)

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
├── .gitignore          Tells Git to skip build files (.obj, .exe, build/)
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

## How the files connect

The engine files never print to the screen or read input; only `consoleUI` and `main` talk to the player.

```
vitalSigns  ←  surgeryStep  ←  patient  ←  surgery  ←  consoleUI  ←  main
(numbers)      (questions)     (who)       (rules)     (screens)     (start)
```

Each arrow means "is used by": for example, `surgery` uses `patient`, and `consoleUI` uses `surgery`.
