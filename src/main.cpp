#include "CommandCenter.h"
#include "StationFacade.h"
#include "Environment.h"
#include "Logging.h"
#include <iostream>
#include <string>
#include <vector>
#include <streambuf>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {
    UINT detectOutputCodepage() {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD type = handle ? GetFileType(handle) : FILE_TYPE_UNKNOWN;
        if (type == FILE_TYPE_PIPE or type == FILE_TYPE_DISK) return GetACP();
        UINT cp = GetConsoleOutputCP();
        return cp == 0 ? GetACP() : cp;
    }

    class ConsoleUtf8Buf : public std::streambuf {
        std::streambuf* target_;
        UINT cp_;
    protected:
        int_type overflow(int_type ch) override {
            if (ch == traits_type::eof()) return traits_type::not_eof(ch);
            char c = static_cast<char>(ch);
            if (static_cast<unsigned char>(c) < 0x80)
                return target_->sputc(c) == traits_type::eof() ? traits_type::eof() : ch;
            return xsputn(&c, 1) == 1 ? ch : traits_type::eof();
        }
        std::streamsize xsputn(const char* s, std::streamsize n) override {
            if (n <= 0) return 0;
            if (cp_ == CP_UTF8 or cp_ == 0) return target_->sputn(s, n);
            int wlen = MultiByteToWideChar(CP_UTF8, 0, s, static_cast<int>(n), nullptr, 0);
            if (wlen <= 0) return target_->sputn(s, n);
            std::wstring wstr(static_cast<size_t>(wlen), L'\0');
            MultiByteToWideChar(CP_UTF8, 0, s, static_cast<int>(n), &wstr[0], wlen);
            int len = WideCharToMultiByte(cp_, 0, wstr.data(), wlen, nullptr, 0, nullptr, nullptr);
            if (len <= 0) return target_->sputn(s, n);
            std::string out(static_cast<size_t>(len), '\0');
            WideCharToMultiByte(cp_, 0, wstr.data(), wlen, &out[0], len, nullptr, nullptr);
            target_->sputn(out.data(), len);
            return n;
        }
    public:
        ConsoleUtf8Buf(std::streambuf* target, UINT cp) : target_(target), cp_(cp) {}
    };

    std::string toUtf8FromCp(const std::string& in, UINT cp) {
        if (cp == CP_UTF8 or cp == 0 or in.empty()) return in;
        int wlen = MultiByteToWideChar(cp, 0, in.data(), static_cast<int>(in.size()), nullptr, 0);
        if (wlen <= 0) return in;
        std::wstring wstr(static_cast<size_t>(wlen), L'\0');
        MultiByteToWideChar(cp, 0, in.data(), static_cast<int>(in.size()), &wstr[0], wlen);
        int len = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), wlen, nullptr, 0, nullptr, nullptr);
        if (len <= 0) return in;
        std::string out(static_cast<size_t>(len), '\0');
        WideCharToMultiByte(CP_UTF8, 0, wstr.data(), wlen, &out[0], len, nullptr, nullptr);
        return out;
    }

    bool isConsoleHandle() {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD type = handle ? GetFileType(handle) : FILE_TYPE_UNKNOWN;
        return type == FILE_TYPE_CHAR;
    }
}
#endif

namespace {
    void runScenario(StationFacade& facade, const std::vector<std::string>& commands) {
        for (const auto& cmd : commands) {
            std::string line = cmd;
            std::cout << "> " << line << "\n";
            facade.processInput(line);
        }
    }
}

int main() {
#ifdef _WIN32
    UINT outCp = detectOutputCodepage();
    ConsoleUtf8Buf buf(std::cout.rdbuf(), outCp);
    std::cout.rdbuf(&buf);
#endif

    auto proxy = std::make_shared<LoggingProxy>();
    Module::setLogger(proxy.get());

    Module::resetIdCounter(1);
    CommandCenter center(10, 300.0, proxy);
    center.setEnvironment(std::make_unique<EarthOrbit>());
    StationFacade facade(center, proxy);

    std::cout << "\n=== Scenario 1: console + text ===\n";
    runScenario(facade, {
        "set_logger console",
        "set_format text",
        "build solar \"Солнечная панель\"",
        "build crew \"Жилой отсек\"",
        "build biology \"Биолаборатория\"",
        "activate 0",
        "activate 1",
        });

    std::cout << "\n=== Scenario 2: file logs.json + json ===\n";
    runScenario(facade, {
        "set_logger file logs.json",
        "set_format json",
        "activate 2",
        "energy 2 10",
        "research 2",
        });

    std::cout << "\n=== Scenario 3: alert + null ===\n";
    runScenario(facade, {
        "set_logger console",
        "set_format text",
        "damage 1 90",
        "set_logger null",
        "repair 1",
        "set_logger console",
        "set_format text",
        "status",
        });

    std::cout << "\n=== Scenario 4: format switching ===\n";
    runScenario(facade, {
        "set_format csv",
        "list_modules",
        "set_format text",
        "list_modules",
        });

    std::cout << "\n=== Interactive mode ===\n";
    std::cout << "Type help for commands. Type quit to exit.\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
#ifdef _WIN32
        if (isConsoleHandle()) {
            line = toUtf8FromCp(line, GetConsoleCP() == 0 ? GetACP() : GetConsoleCP());
        }
#endif
        if (line == "quit" or line == "exit") break;
        facade.processInput(line);
    }

    Module::setLogger(nullptr);
    return 0;
}