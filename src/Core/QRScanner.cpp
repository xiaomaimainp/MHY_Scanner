#include "QRScanner.h"

#include <array>
#include <filesystem>
#include <string>

#include <QCoreApplication>
#include <QDir>

#include "ScannerLog.hpp"

// 模型文件所在目录：优先放在可执行文件同级目录下（不依赖启动时的当前工作目录），
// 其次回退到当前工作目录下的 ./ScanModel。
static QString findScanModelDir()
{
    const QString nextToExe = QCoreApplication::applicationDirPath() + "/ScanModel";
    if (QDir(nextToExe).exists())
        return nextToExe;
    if (QDir("./ScanModel").exists())
        return "./ScanModel";
    return nextToExe; // 都不存在时退回默认路径，让 OpenCV 报错信息更清晰
}

QRScanner::QRScanner()
{
    const QString modelDir = findScanModelDir();
    static constexpr std::array<const char*, 4> modelNames{
        "/detect.prototxt", "/detect.caffemodel", "/sr.prototxt", "/sr.caffemodel"
    };
    std::array<std::string, 4> paths{};
    bool ready = true;
    for (size_t i = 0; i < modelNames.size(); i++)
    {
        paths[i] = (modelDir + modelNames[i]).toStdString();
        std::error_code ec;
        if (!std::filesystem::is_regular_file(paths[i], ec) || ec ||
            std::filesystem::file_size(paths[i], ec) == 0 || ec)
            ready = false;
    }
    if (!ready)
    {
        // 缺少模型时只停用 WeChatQRCode，经典检测器仍可用于清晰二维码，
        // 避免 OpenCV 内部断言失败导致异常扩散。
        ScannerLog::error("QR", std::string("scan model missing or empty, dir=") + modelDir.toStdString());
        return;
    }

    detector = cv::makePtr<cv::wechat_qrcode::WeChatQRCode>(paths[0].c_str(),
                                                            paths[1].c_str(),
                                                            paths[2].c_str(),
                                                            paths[3].c_str());
    detector->setScaleFactor(0.4);
}

QRScanner::~QRScanner()
{
}

void QRScanner::decodeSingle(const cv::Mat& img, std::string& qrCode)
{
#ifndef TESTSPEED
    auto startTime = std::chrono::high_resolution_clock::now();
#endif
    // 快速路径：经典 QRCodeDetector（纯 CV，无神经网络），单帧约 1~5ms。
    // 对于屏幕/直播里清晰、正向的登录二维码，绝大多数能直接解出，显著分流 WeChatQRCode 的开销。
    cv::Mat points;
    std::string fastDecoded = fastDetector.detectAndDecode(img, points);
    if (!fastDecoded.empty())
    {
        qrCode = fastDecoded;
    }
    else if (!detector.empty())
    {
        // 兜底：WeChatQRCode（深度学习，更鲁棒但慢），用于经典检测器漏解的模糊/变形/小二维码。
        const std::vector<std::string>& strDecoded = detector->detectAndDecode(img);
        if (strDecoded.size() > 0)
        {
            qrCode = strDecoded[0];
        }
    }
#ifndef TESTSPEED
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
    std::cout << static_cast<float>(duration) / 1000000 << " decode: " << qrCode << std::endl;
#endif
}

void QRScanner::decodeMultiple(const cv::Mat& img, std::string& qrCode)
{
    if (detector.empty())
        return;
    const std::vector<std::string>& strDecoded = detector->detectAndDecode(img);
    for (int i = 0; i < strDecoded.size(); i++)
    {
        qrCode = strDecoded[i];
#ifdef _DEBUG
        std::cout << "decode:" << qrCode << std::endl;
#endif // DEBUG
    }
}