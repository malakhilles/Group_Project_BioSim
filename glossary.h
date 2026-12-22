// glossary.h
// Iris Feng, B14508012
// The glossary of the game. When the player presses G, openGlossary() shows a small menu
// with the anatomy and medical terms used in the two surgeries. It only shows text.
// It does not change the patient, the vital signs or the score, so opening it is not a mistake.

#ifndef GLOSSARY_H
#define GLOSSARY_H

// shows the glossary menu and returns when the player chooses 0 or presses Enter,
// the caller then shows the same surgery step again
void openGlossary();

#endif
