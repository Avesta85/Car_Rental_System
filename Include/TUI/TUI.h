#pragma once
#include <string>
#include <iostream>
#include <Windows.h>

enum class Color {
    RESET = 0,
    RED = 31,
    GREEN = 32,
    YELLOW = 33,
    BLUE = 34,
    MAGENTA = 35,
    CYAN = 36,
    WHITE = 37

};

enum class Style {
    NORMAL = 0,
    BOLD = 1
};

class TUI {
public:

    static std::string colorize(const std::string& text, Color color, Style style);
    static void ClearLastLine();
    static void ClearCurrentLine();
    static void ClearAll();
    static void Line(unsigned int line_size = 50);
    static void Header(const std::string& name, const std::string& role);

};


inline std::string TUI::colorize(const std::string& text, Color color, Style style) {
    return "\033[" + std::to_string(static_cast<int>(style)) + ";"
        + std::to_string(static_cast<int>(color)) + "m" + text + "\033[0m";
}

inline void TUI::ClearLastLine() {
    std::cout << "\x1b[F\x1b[K";
}

inline void TUI::ClearCurrentLine()
{
    std::cout << "\x1b[2K\r";
}


inline void TUI::ClearAll() {
    system("cls");
}

inline void TUI::Line(unsigned int line_size) {
    std::cout << std::string(line_size, '-') << std::endl;
}

inline void TUI::Header(const std::string& name, const std::string& role) {
    ClearAll();

    std::string logo[] = {
        "   ______            _____             _              _ _   ",
        "  / ____|          |  __ \\\           | |            | | |  ",
        " | |     __ _ _ __ | |__) |___  _   _| | ___   _ __ | | |_ ",
        " | |    / _` | '_ \\|  _  // _ \\| | | | |/ _ \\ | '_ \\| | __|",
        " | |___| (_| | | | | | \\ \\ (_) | |_| | |  __/_| |_) | | |_ ",
        "  \\_____\\__,_|_| |_|_|  \\_\\___/ \\__,_|_|\\___(_) .__/|_|\\__|",
        "                                               | |         ",
        "                                               |_|         "
    };

    std::cout << colorize("==================================================\n", Color::CYAN, Style::BOLD);
    for (const auto& line : logo) {
        std::cout << colorize(line, Color::YELLOW, Style::BOLD) << '\n';
    }
    std::cout << colorize("==================================================\n", Color::CYAN, Style::BOLD);

    std::cout << colorize("  User: ", Color::GREEN, Style::BOLD)
              << colorize(name, Color::WHITE, Style::BOLD)
              << "   "
              << colorize("Role: ", Color::GREEN, Style::BOLD)
              << colorize(role, Color::WHITE, Style::BOLD)
              << "\n\n";
}

