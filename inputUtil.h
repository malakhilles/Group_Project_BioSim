// inputUtil.h
// Safe keyboard input for the whole game, used by main.cpp and consoleUI.cpp.
// All code lives in this header: a template and an inline function must be visible to every file that uses them.

#ifndef INPUTUTIL_H
#define INPUTUTIL_H

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

// Template: one function that reads a whole line as any type T (int in the menu, char for 1/2/3/H/G).
// Throws invalid_argument for bad input ("abc", "1 2", empty) and runtime_error if input is closed.
template <typename T>
T getValidInput() {
    std::string line;
    if (!std::getline(std::cin, line)) {          // whole line, so a leftover Enter never skips a question
        throw std::runtime_error("Input closed 輸入已結束");
    }

    std::istringstream in(line);                  // read the line the same way cin would
    T value;
    if (!(in >> value)) {                         // not a T, e.g. letters when we want a number
        throw std::invalid_argument("Invalid input 輸入無效");
    }

    char extra;
    if (in >> extra) {                            // extra characters after the value, e.g. "1abc"
        throw std::invalid_argument("Invalid input 輸入無效");
    }

    return value;
}

// Waits until the player presses Enter. Throws std::runtime_error if the input is closed (Ctrl+Z / Ctrl+D).
// `inline` lets this function live in a header without a "defined twice" error.
inline void waitEnter() {
    std::cout << "\nPress Enter to continue... 按 Enter 繼續";
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed 輸入已結束");
    }
}

#endif
