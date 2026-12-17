// inputUtil.h
// Safe keyboard input for the whole game (used by consoleUI.cpp and main.cpp).
// It always reads a WHOLE line, so a leftover Enter can never skip the next question,
// and typing letters can never get the game stuck in an endless loop.
//
// Everything is in this header on purpose:
// - getValidInput<T>() is a template, and the compiler needs its full code
//   in every file that uses it
// - waitEnter() is inline, so it can live in a header without "defined twice" errors

#ifndef INPUTUTIL_H
#define INPUTUTIL_H

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

// Reads one line and turns it into a value of type T (for example int or char).
// Throws std::invalid_argument if the line is empty, is not a T,
// or has extra characters after the value ("1abc", "1 2").
// Throws std::runtime_error if the input is closed (Ctrl+Z / Ctrl+D).
template <typename T>
T getValidInput() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed 輸入已結束");
    }

    std::istringstream in(line);
    T value;
    if (!(in >> value)) {
        throw std::invalid_argument("Invalid input 輸入無效");
    }

    char extra;
    if (in >> extra) {
        throw std::invalid_argument("Invalid input 輸入無效");
    }

    return value;
}

// Waits until the player presses Enter.
// Throws std::runtime_error if the input is closed (Ctrl+Z / Ctrl+D).
inline void waitEnter() {
    std::cout << "\nPress Enter to continue... 按 Enter 繼續";
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed 輸入已結束");
    }
}

#endif
