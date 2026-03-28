#pragma once

#include <string>
#include <memory>
#include <thread>
#include <atomic>
#include "ios_device.h"
#include "screen_capture.h"

class WebServer {
public:
    WebServer(int port = 8080);
    ~WebServer();
    
    bool start();
    bool stop();
    bool isRunning() const;
    
    void attachIOSDevice(std::shared_ptr<IOSDevice> device);
    void attachScreenCapture(std::shared_ptr<ScreenCapture> capture);
    
    int getPort() const { return port; }
    
private:
    int port;
    std::atomic<bool> running;
    std::thread server_thread;
    
    std::shared_ptr<IOSDevice> ios_device;
    std::shared_ptr<ScreenCapture> screen_capture;
    
    void run();
    static void handleRequest(const std::string& request, std::string& response);
};
