#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <limits>
#define NOMINMAX
#include <Windows.h>
#ifdef max
#undef max
#endif
#ifdef min
#undef min
#endif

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

    static int readInt(const std::string& prompt, int minVal, int maxVal);
    static std::string readLine(const std::string& prompt);
    static void waitKey(const std::string& msg = "Press Enter to continue...");
    static void showSuccess(const std::string& msg);
    static void showError(const std::string& msg);
    static int showMenu(const std::string& title, const std::vector<std::string>& options);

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
        "  ____              ____             _        _   ",
        " / ___|__ _ _ __  |  _ \\ ___ _ __ | |_ __ _| |  ",
        "| |   / _` | '__| | |_) / _ \\ '_ \\| __/ _` | |  ",
        "| |__| (_| | |    |  _ <  __/ | | | || (_| | |  ",
        " \\____\\__,_|_|    |_| \\_\\___|_| |_|\\__\\__,_|_|  ",
        "                                                ",
        "     ____            _                          ",
        "    / ___| _   _ ___| |_ ___ _ __ ___           ",
        "    \\___ \\| | | / __| __/ _ \\ '_ ` _ \\          ",
        "     ___) | |_| \\__ \\ ||  __/ | | | | |         ",
        "    |____/ \\__, |___/\\__\\___|_| |_| |_|         ",
        "           |___/                                "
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

inline std::string TUI::readLine(const std::string& prompt) {
    std::cout << colorize(prompt, Color::CYAN, Style::NORMAL);
    std::string s;
    std::getline(std::cin, s);
    return s;
}

inline void TUI::waitKey(const std::string& msg) {
    std::cout << colorize(msg, Color::YELLOW, Style::NORMAL);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string tmp;
    std::getline(std::cin, tmp);
}

inline void TUI::showSuccess(const std::string& msg) {
    std::cout << colorize(msg, Color::GREEN, Style::BOLD) << '\n';
    waitKey();
}

inline void TUI::showError(const std::string& msg) {
    std::cout << colorize(msg, Color::RED, Style::BOLD) << '\n';
    waitKey();
}

inline int TUI::readInt(const std::string& prompt, int minVal, int maxVal) {
    int val = minVal - 1;
    while (val < minVal || val > maxVal) {
        std::cout << colorize(prompt, Color::CYAN, Style::NORMAL);
        if (std::cin >> val) {
            if (val >= minVal && val <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            }
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << colorize("Invalid. Enter a number between " + std::to_string(minVal) + " and " + std::to_string(maxVal) + ".\n", Color::RED, Style::NORMAL);
    }
    return val;
}

inline int TUI::showMenu(const std::string& title, const std::vector<std::string>& options) {
    std::cout << colorize("  " + title + "\n", Color::YELLOW, Style::BOLD);
    Line(50);
    for (size_t i = 0; i < options.size(); ++i)
        std::cout << "  " << colorize(std::to_string(i + 1) + ". ", Color::CYAN, Style::NORMAL) << options[i] << '\n';
    Line(50);
    return readInt(" Your choice: ", 1, static_cast<int>(options.size()));
}
