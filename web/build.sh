#!/bin/sh
# Builds the C++ engine into biosim.js for the website (Mac / Linux).
# Run "source ./emsdk_env.sh" in your emsdk folder first, so em++ can be found.

cd "$(dirname "$0")" || exit 1
em++ -std=c++17 -O2 -fexceptions -lembind \
  ../surgery.cpp ../surgeryStep.cpp ../patient.cpp ../vitalSigns.cpp bridge.cpp \
  -o biosim.js \
  -sMODULARIZE=1 -sEXPORT_NAME=createBioSim -sSINGLE_FILE=1 -sENVIRONMENT=web -sALLOW_MEMORY_GROWTH=1 \
  && echo "Built biosim.js. Open index.html to play."
