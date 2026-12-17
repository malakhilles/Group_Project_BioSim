// consoleUI.h
// The SCREENS of the game. Every cout and cin of the game happens here (and in main.cpp).
// ConsoleUI never decides the rules: it shows the step, reads the player's answer,
// asks Surgery what happens (submit, hemostasisAttempt) and shows the result.

#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "surgery.h"

// ----- Menu screens (used by main.cpp) -----
void showWelcome();
void showMenu();                          // also shows how many surgeries were completed
void showGoodbye();

// ----- Surgery screens -----
void showBriefing(const Surgery& s);      // patient, complaint, tips, 5-step map
void showStep(const Surgery& s);          // vitals monitor, step n/5, question, 3 choices
void showFeedback(const StepResult& result);
void showRedAlert(const Surgery& s);      // the patient died: why
void showSummary(Surgery& s);             // grade, complications, final vitals, takeaways

// ----- Reading the player's answer -----
char readChoice();                        // '1', '2', '3', 'h' (hint) or 'g' (glossary)
int readHemoChoice();                     // 1, 2 or 3

// ----- Running the game -----
bool runHemostasis(Surgery& s);           // recursive: true = bleeding stopped, false = failed
void playSurgery(Surgery& s);             // the whole surgery, from briefing to report

#endif
