@echo off
rem Builds the C++ engine into biosim.js for the website (Windows).
rem Run this inside the "Emscripten Command Prompt" (emsdk\emcmdprompt.bat),
rem or after running emsdk_env.bat, so the em++ command can be found.

cd /d "%~dp0"
call em++ -std=c++17 -O2 -fexceptions -lembind ^
  ..\surgery.cpp ..\surgeryStep.cpp ..\patient.cpp ..\vitalSigns.cpp bridge.cpp ^
  -o biosim.js ^
  -sMODULARIZE=1 -sEXPORT_NAME=createBioSim -sSINGLE_FILE=1 -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH=1
if %errorlevel% neq 0 exit /b %errorlevel%
echo Built biosim.js. Open index.html to play.
