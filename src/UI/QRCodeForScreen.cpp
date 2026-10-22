#include "QRCodeForScreen.h"

#include <atomic>
#include <chrono>
#include <thread>

#include <QFuture>
#include <QtConcurrent/QtConcurrent>
#include <QThreadPool>

#include "QRScanner.h"
#include "ScreenScan.h"
#include "ScreenShotDXGI.hpp"
#include "ScannerLog.hpp"

#define DELAYED 200

QRCodeForScreen::QRCodeForScreen(QObject* parent) :
    QThread(parent),
    m_stop(false)
{
    m_config = &ConfigDate::getInstance();
}

QRCodeForScreen::~QRCodeForScreen()
{
    if (!this->isInterruptionRequested())
    {
        m_stop.store(false);
    }
    this->requestInterruption();
    this->wait();
}

void QRCodeForScreen::setLoginInfo(const std::string& uid, const std::string& token)
{
    this->uid = uid;
    this->gameToken = token;
}

void QRCodeForScreen::setLoginInfo(const std::string& uid, const std::string& token, const std::string& name)
{
    this->uid = uid;
    this->gameToken = token;
    this->m_name = name;
}

void QRCodeForScreen::setLoginInfo1(const std::string& uid, const std::string& stoken, const std::string& mid)
{
    this->uid = uid;
    this->gameToken = stoken;
    this->mid = mid;
}

void QRCodeForScreen::LoginOfficial()
{
    QThreadPool threadPool;
    threadPool.setMaxThreadCount(threadNumber);
    std::mutex mtx;
    ScreenShotDXGI screenshotdxgi;
    int w{ 0 };
    int h{ 0 };
    if (!screenshotdxgi.InitDevice() || !screenshotdxgi.InitDupl(0, w, h))
    {
        // 采集都还没开始，属于环境问题，不是“扫码失败”。
        ScannerLog::error("扫码(屏幕-官服)", "DXGI 屏幕采集初始化失败");
        stop();
        Q_EMIT loginResults(ScanRet::STREAMERROR);
        return;
    }
    long mBufferSize = w * h * 4;
    uint8_t* mBuffer = new UCHAR[mBufferSize];
    while (m_stop.load())
    {
        screenshotdxgi.getFrame(100);
        screenshotdxgi.copyFrameToBuffer(&mBuffer, mBufferSize);
        cv::Mat img;
        cv::resize(cv::Mat(h, w, CV_8UC4, mBuffer), img, { 1280, 720 });
#ifndef SHOW
        cv::imshow("Video_Stream", img);
        cv::waitKey(1);
#endif
        threadPool.tryStart([&, img = std::move(img)]() {
            try
            {
                thread_local QRScanner qrScanners;
                std::string str;
                qrScanners.decodeSingle(img, str);
                std::string ticket;
                if (!parseOfficialQRCode(str, ticket))
                {
                    // 画面里没有（或不是）登录二维码：正常等待，不算失败。
                    return;
                }
                if (lastTicket == ticket)
                {
                    return;
                }
                if (!mtx.try_lock())
                {
                    return;
                }
                try
                {
                    if (!m_stop.load())
                    {
                        mtx.unlock();
                        return;
                    }
                    const std::string passportQrUrl = PandaScanQRCode(scanUrl, ticket, gameType);
                    if (!passportQrUrl.empty())
                    {
                        lastTicket = ticket;
                        lastQrCode = passportQrUrl;
                        nlohmann::json config = nlohmann::json::parse(m_config->getConfig());
                        if (config["auto_login"])
                        {
                            continueLastLogin();
                        }
                        else
                        {
                            emit loginConfirm(gameType, true);
                        }
                    }
                    else
                    {
                        emit loginResults(ScanRet::FAILURE_1);
                    }
                    stop();
                }
                catch (...)
                {
                    mtx.unlock();
                    throw;
                }
                mtx.unlock();
            }
            catch (const std::exception& e)
            {
                // 解码异常（例如模型缺失）只记录日志并继续扫描：
                // 用户可能还没放出二维码，不应该直接报“扫码失败”并停止。
                static std::atomic<int> failures{ 0 };
                if (failures.fetch_add(1) < 3)
                    ScannerLog::warn("扫码(屏幕-官服)", e.what());
            }
            catch (...)
            {
                static std::atomic<int> failures{ 0 };
                if (failures.fetch_add(1) < 3)
                    ScannerLog::warn("扫码(屏幕-官服)", "unknown decode error");
            }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAYED));
        screenshotdxgi.doneWithFrame();
    }
    delete[] mBuffer;
}

void QRCodeForScreen::LoginBH3BiliBili()
{
    QThreadPool threadPool;
    threadPool.setMaxThreadCount(threadNumber);
    std::mutex mtx;
    ScreenShotDXGI screenshotdxgi;
    int w{ 0 };
    int h{ 0 };
    if (!screenshotdxgi.InitDevice() || !screenshotdxgi.InitDupl(0, w, h))
    {
        ScannerLog::error("扫码(屏幕-B服)", "DXGI 屏幕采集初始化失败");
        stop();
        Q_EMIT loginResults(ScanRet::STREAMERROR);
        return;
    }
    long mBufferSize = w * h * 4;
    uint8_t* mBuffer = new UCHAR[mBufferSize];
    while (m_stop.load())
    {
        screenshotdxgi.getFrame(100);
        screenshotdxgi.copyFrameToBuffer(&mBuffer, mBufferSize);
        cv::Mat img;
        cv::resize(cv::Mat(h, w, CV_8UC4, mBuffer), img, { 1280, 720 });
#ifndef SHOW
        cv::imshow("Video_Stream", img);
        cv::waitKey(1);
#endif
        threadPool.tryStart([&, img = std::move(img)]() {
            try
            {
                thread_local QRScanner qrScanners;
                std::string str;
                qrScanners.decodeSingle(img, str);
                std::string ticket;
                if (!parseOfficialQRCode(str, ticket) || gameType != GameType::Honkai3)
                {
                    return;
                }
                if (lastTicket == ticket)
                {
                    return;
                }
                if (!mtx.try_lock())
                {
                    return;
                }
                try
                {
                    if (!m_stop.load())
                    {
                        mtx.unlock();
                        return;
                    }
                    if (ret = scanCheck(ticket); ret == ScanRet::SUCCESS)
                    {
                        lastTicket = ticket;
                        nlohmann::json config = nlohmann::json::parse(m_config->getConfig());
                        if (config["auto_login"])
                        {
                            continueLastLogin();
                        }
                        else
                        {
                            emit loginConfirm(GameType::Honkai3_BiliBili, true);
                        }
                    }
                    else
                    {
                        emit loginResults(ScanRet::FAILURE_1);
                    }
                    stop();
                }
                catch (...)
                {
                    mtx.unlock();
                    throw;
                }
                mtx.unlock();
            }
            catch (const std::exception& e)
            {
                static std::atomic<int> failures{ 0 };
                if (failures.fetch_add(1) < 3)
                    ScannerLog::warn("扫码(屏幕-B服)", e.what());
            }
            catch (...)
            {
                static std::atomic<int> failures{ 0 };
                if (failures.fetch_add(1) < 3)
                    ScannerLog::warn("扫码(屏幕-B服)", "unknown decode error");
            }
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAYED));
        screenshotdxgi.doneWithFrame();
    }
    delete[] mBuffer;
}

void QRCodeForScreen::continueLastLogin()
{
    switch (servertype)
    {
        using enum ServerType;
    case Official:
    {
        bool b = ScanPassportQRLogin(lastQrCode, gameToken, mid) &&
                 ConfirmPassportQRLogin(lastQrCode, gameToken, mid);
        if (b)
        {
            Q_EMIT loginResults(ScanRet::SUCCESS);
        }
        else
        {
            Q_EMIT loginResults(ScanRet::FAILURE_2);
        }
    }
    break;
    case BH3_BiliBili:
    {
        ret = scanConfirm(lastTicket, uid, gameToken, m_name);
        Q_EMIT loginResults(ret);
    }
    break;
    default:
        break;
    }
}

void QRCodeForScreen::run()
{
    ret = ScanRet::UNKNOW;
    m_stop.store(true);
#ifndef SHOW
    cv::namedWindow("Video_Stream", cv::WINDOW_AUTOSIZE);
#endif
    switch (servertype)
    {
    case ServerType::Official:
        LoginOfficial();
        break;
    case ServerType::BH3_BiliBili:
        LoginBH3BiliBili();
        break;
    default:
        break;
    }
#ifndef SHOW
    cv::destroyWindow("Video_Stream");
#endif
}

void QRCodeForScreen::stop()
{
    m_stop.store(false);
}

void QRCodeForScreen::setServerType(const ServerType servertype)
{
    this->servertype = servertype;
}
