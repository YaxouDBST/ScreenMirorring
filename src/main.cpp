#include <iostream>
#include <memory>
#include <signal.h>
#include <unistd.h>
#include "ios_device.h"
#include "screen_capture.h"
#include "webserver.h"

static std::shared_ptr<WebServer> g_server;

void signalHandler(int signum) {
    std::cout << "\n[*] Interrupt signal (" << signum << ") received." << std::endl;
    if (g_server) {
        g_server->stop();
    }
    exit(signum);
}

int main(int argc, char* argv[]) {
    std::cout << "=== iOS Screen Mirroring Server ===" << std::endl;
    std::cout << "Version 0.1.0 (Wired USB only)" << std::endl << std::endl;
    
    // Parse command line arguments
    int port = 8080;
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }
    
    // Register signal handler
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
    
    try {
        // Initialize iOS device connection
        std::cout << "[*] Initializing iOS device connection..." << std::endl;
        auto ios_device = std::make_shared<IOSDevice>();
        
        if (!ios_device->connect()) {
            std::cerr << "[!] Failed to connect to iOS device." << std::endl;
            std::cerr << "[!] Make sure:" << std::endl;
            std::cerr << "    1. iOS device is connected via USB" << std::endl;
            std::cerr << "    2. Device is unlocked and trusts the computer" << std::endl;
            std::cerr << "    3. libimobiledevice-1.0 and usbmuxd are installed" << std::endl;
            return 1;
        }
        
        std::cout << "[+] Connected to device: " << ios_device->getDeviceName() << std::endl;
        std::cout << "[+] Device UDID: " << ios_device->getDeviceUDID() << std::endl;
        std::cout << "[+] OS Version: " << ios_device->getOSVersion() << std::endl;
        
        // Initialize screen capture
        std::cout << "[*] Initializing screen capture..." << std::endl;
        auto screen_capture = std::make_shared<ScreenCapture>(ios_device);
        screen_capture->setQuality(80);
        screen_capture->setFrameRate(30);
        
        // Start web server
        std::cout << "[*] Starting web server on port " << port << "..." << std::endl;
        g_server = std::make_shared<WebServer>(port);
        g_server->attachIOSDevice(ios_device);
        g_server->attachScreenCapture(screen_capture);
        
        if (!g_server->start()) {
            std::cerr << "[!] Failed to start web server" << std::endl;
            return 1;
        }
        
        std::cout << "[+] Web server started successfully" << std::endl;
        std::cout << "[+] Open http://localhost:" << port << " in your browser" << std::endl;
        std::cout << "[+] Press Ctrl+C to stop" << std::endl;
        
        // Keep the server running
        while (true) {
            sleep(1);
        }
        
    } catch (const std::exception& e) {
        std::cerr << "[!] Exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
