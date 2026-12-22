// BS-51 / BS-52. Build with logger.cpp and run in a fresh process.
#include "logger.h"
#include <filesystem>
#include <regex>
#include <stdexcept>

namespace fs = std::filesystem;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

int main() {
    const auto dir = fs::temp_directory_path() /
        ("algochain-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (!fs::create_directory(dir)) return 2;
    const auto path = dir / "events.log";
    std::ostringstream captured;
    auto* original = std::cout.rdbuf(captured.rdbuf());
    int result = 0;
    try {
        Logger::init(path.string(), LogLevel::INFO);
        Logger::enableFile(true);
        Logger::info("late enable", "TEST");
        Logger::cleanup();
        check(!fs::exists(path), "Late enable unexpectedly opened a file");

        std::ofstream(path) << "existing line\n";
        Logger::enableFile(true);
        Logger::init(path.string(), LogLevel::INFO);
        Logger::debug("filtered", "TEST");
        Logger::info("accepted", "TEST");
        Logger::warning("warning", "TEST");
        Logger::error("error", "TEST");
        Logger::success("success", "TEST");
        Logger::enableConsole(false);
        Logger::info("file only", "TEST");
        Logger::cleanup();

        std::ifstream input(path);
        std::ostringstream contents;
        contents << input.rdbuf();
        const auto console = captured.str();
        const auto file = contents.str();
        check(file.find("existing line") == 0, "File must append");
        check(console.find("\033[33m") != std::string::npos, "Missing console color");
        check(file.find('\033') == std::string::npos, "ANSI escape in file");
        check(file.find("file only") != std::string::npos &&
              console.find("file only") == std::string::npos, "Console mute failed");
        const std::regex stamp(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[INFO \] \[TEST\] accepted)");
        for (const auto* out : {&console, &file}) {
            check(std::regex_search(*out, stamp), "Timestamp or component mismatch");
            check(out->find("filtered") == std::string::npos, "DEBUG leaked at INFO");
            for (auto event : {"[WARN ] [TEST] warning", "[ERROR] [TEST] error", "[SUCC ] [TEST] success"})
                check(out->find(event) != std::string::npos, "Missing severity or component");
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        result = 1;
    }
    Logger::cleanup();
    std::cout.rdbuf(original);
    fs::remove(path);
    fs::remove(dir);
    if (!result) std::cout << "PASS BS-51 and BS-52\n";
    return result;
}
