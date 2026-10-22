#include "ConfigDate.h"

#include <nlohmann/json.hpp>

#include <iostream>
#include <mutex>
#include <fstream>
#include <filesystem>

#include <QSaveFile>
#include <QIODevice>
#include <QByteArray>
#include <QString>

ConfigDate::ConfigDate()
{
    m_config = loadConfig();
}

ConfigDate::~ConfigDate()
{
}

ConfigDate& ConfigDate::getInstance()
{
    static ConfigDate instance;
    return instance;
}

void ConfigDate::updateConfig(const std::string& config)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_config = config;
    try
    {
        // 先校验 JSON，避免把非法内容写进配置
        const auto json = nlohmann::json::parse(config);
        const QString path = QString::fromStdString(ConfigFilePath);
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
            return;
        const QByteArray bytes = QString::fromStdString(json.dump(4)).toUtf8();
        if (file.write(bytes) != bytes.size() || !file.commit())
        {
            // 写失败：保留旧文件，不破坏现有账号
            std::cerr << "保存配置文件失败: " << ConfigFilePath << "\n";
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "保存配置时 JSON 解析失败: " << e.what() << "\n";
    }
}

std::string ConfigDate::getConfig() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_config;
}

std::string ConfigDate::loadConfig()
{
    if (std::filesystem::exists(ConfigFilePath))
    {
        const std::string& configContent = readConfigFile(ConfigFilePath);
        return configContent;
    }
    else
    {
        return defaultConfig();
    }
}

std::string ConfigDate::readConfigFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (file.is_open())
    {
        const std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        std::cout << "读取配置文件成功。\n";
        return content;
    }
    else
    {
        std::cout << "无法读取配置文件。\n";
        return "";
    }
}

void ConfigDate::createDefaultConfigFile(const std::string& filePath, const std::string& Config)
{
    std::filesystem::path directory = std::filesystem::path(filePath).parent_path();
    if (!std::filesystem::exists(directory))
    {
        if (!std::filesystem::create_directories(directory))
        {
            std::cout << "无法创建配置文件夹。\n";
            exit(0);
        }
    }
    std::ofstream file(filePath);
    if (file.is_open())
    {
        file << Config;
        file.close();
        std::cout << "创建并写入默认配置文件成功。\n";
    }
    else
    {
        std::cout << "无法创建配置文件。\n";
    }
}

std::string ConfigDate::defaultConfig()
{
    const static char* defaultConfig = R"({"auto_exit": false,"auto_login":false,"auto_start": false,"account":[],"last_account":0,"live_room_id":"","live_room_ids":[],"num":0})";
    m_config = defaultConfig;
    createDefaultConfigFile(ConfigFilePath, defaultConfig);
    return defaultConfig;
}
