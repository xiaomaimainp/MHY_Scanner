#pragma once

#include <string>
#include <string_view>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <filesystem>

// 线程安全、带时间戳与自动轮转的日志。
// 替代原 MhyApi.hpp 中裸写 Config/scanner.log 的 WriteScannerLog。
class ScannerLog
{
public:
    enum class Level : int
    {
        Debug = 0,
        Info = 1,
        Warn = 2,
        Error = 3,
    };

    static void setLevel(Level lvl) { s_level = lvl; }

    static void info(std::string_view tag, std::string_view msg) { write(Level::Info, tag, msg); }
    static void warn(std::string_view tag, std::string_view msg) { write(Level::Warn, tag, msg); }
    static void error(std::string_view tag, std::string_view msg) { write(Level::Error, tag, msg); }

private:
    static constexpr size_t MaxSize = 1 * 1024 * 1024; // 单文件 1MB
    static constexpr int MaxFiles = 3;                  // 保留 3 个历史文件

    inline static std::mutex s_mutex{};
    inline static Level s_level{ Level::Info };

    static std::string stamp()
    {
        const auto now = std::chrono::system_clock::now();
        const auto t = std::chrono::system_clock::to_time_t(now);
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                            now.time_since_epoch()) %
                        1000;
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return oss.str();
    }

    static void rotateIfNeeded(const std::string& path)
    {
        std::error_code ec;
        const auto size = std::filesystem::file_size(path, ec);
        if (ec || size < MaxSize)
            return;
        std::filesystem::remove(path + ".3", ec);
        for (int i = MaxFiles - 1; i >= 1; --i)
            std::filesystem::rename(path + "." + std::to_string(i), path + "." + std::to_string(i + 1), ec);
        std::filesystem::rename(path, path + ".1", ec);
    }

    static void write(Level lvl, std::string_view tag, std::string_view msg)
    {
        if (lvl < s_level)
            return;
        std::lock_guard<std::mutex> lock(s_mutex);
        const std::string path = "Config/scanner.log";
        try
        {
            std::error_code ec;
            std::filesystem::create_directories("Config", ec);
            rotateIfNeeded(path);
            std::ofstream out(path, std::ios::app);
            if (out)
                out << "[" << stamp() << "][" << tag << "] " << msg << '\n';
        }
        catch (...) {}
    }
};
