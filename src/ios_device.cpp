#include "ios_device.h"
#include <iostream>
#include <cstring>

IOSDevice::IOSDevice() 
    : device(nullptr), lockdownd_client(nullptr), screenshotr_client(nullptr), 
      connected(false), streaming(false) {
}

IOSDevice::~IOSDevice() {
    disconnect();
}

bool IOSDevice::connect() {
    // Try to connect to the first available device
    // If no UDID is specified, libimobiledevice will connect to the first device
    idevice_error_t ret = idevice_new(&device, nullptr);
    
    if (ret != IDEVICE_E_SUCCESS) {
        std::cerr << "Failed to connect to device: " << ret << std::endl;
        std::cerr << "\nTroubleshooting:" << std::endl;
        std::cerr << "1. Ensure USB cable is connected" << std::endl;
        std::cerr << "2. Device must be unlocked" << std::endl;
        std::cerr << "3. Accept 'Trust This Computer' on device" << std::endl;
        std::cerr << "4. Try: bash device_setup.sh" << std::endl;
        return false;
    }
    
    // Get device UDID
    char* udid = nullptr;
    idevice_get_udid(device, &udid);
    if (udid) {
        device_udid = udid;
        free(udid);
    }
    
    if (device_udid.empty()) {
        std::cerr << "Failed to get device UDID" << std::endl;
        idevice_free(device);
        device = nullptr;
        return false;
    }
    
    std::cout << "[+] Connected to device: " << device_udid << std::endl;
    
    if (!initializeClients()) {
        disconnect();
        return false;
    }
    
    connected = true;
    return true;
}

bool IOSDevice::disconnect() {
    cleanupClients();
    
    if (device) {
        idevice_free(device);
        device = nullptr;
    }
    
    connected = false;
    return true;
}

bool IOSDevice::isConnected() const {
    return connected;
}

std::string IOSDevice::getDeviceUDID() const {
    return device_udid;
}

std::string IOSDevice::getDeviceName() const {
    // TODO: Get device name via property list
    return "iOS Device";
}

std::string IOSDevice::getOSVersion() const {
    // TODO: Get OS version via property list
    return "Unknown";
}

bool IOSDevice::initializeClients() {
    std::cout << "[*] Establishing lockdownd connection..." << std::endl;
    
    // First, establish a lockdownd connection
    lockdownd_error_t ret = lockdownd_client_new_with_handshake(device, &lockdownd_client, "ScreenMirror");
    
    if (ret != LOCKDOWN_E_SUCCESS) {
        std::cerr << "[!] Failed to create lockdownd client (error: " << ret << ")" << std::endl;
        std::cerr << "\n[!] Device trust issue. To fix:" << std::endl;
        std::cerr << "    1. Unplug USB cable" << std::endl;
        std::cerr << "    2. Unlock your device" << std::endl;
        std::cerr << "    3. Plug back in" << std::endl;
        std::cerr << "    4. You should see: 'Trust This Computer?' - tap Trust" << std::endl;
        std::cerr << "    5. Run script: bash device_setup.sh" << std::endl;
        std::cerr << "    6. Then: ./build/mirror_server 8080" << std::endl;
        return false;
    }
    
    std::cout << "[+] Lockdownd connection established" << std::endl;
    
    // Get the screenshotr service descriptor
    std::cout << "[*] Starting screenshotr service..." << std::endl;
    lockdownd_service_descriptor_t service = nullptr;
    ret = lockdownd_start_service(lockdownd_client, "com.apple.screenshotr", &service);
    
    if (ret != LOCKDOWN_E_SUCCESS) {
        std::cerr << "[!] Failed to start screenshotr service (error: " << ret << ")" << std::endl;
        std::cerr << "[!] Possible causes:" << std::endl;
        std::cerr << "    - Device not trusted/paired" << std::endl;
        std::cerr << "    - Service not available on this iOS version" << std::endl;
        std::cerr << "    - Device locked or passive" << std::endl;
        std::cerr << "[*] Try: bash device_setup.sh" << std::endl;
        if (service) lockdownd_service_descriptor_free(service);
        return false;
    }
    
    std::cout << "[+] Screenshotr service started" << std::endl;
    
    // Now initialize screenshotr client with the service descriptor
    std::cout << "[*] Creating screenshotr client..." << std::endl;
    screenshotr_error_t st_ret = screenshotr_client_new(device, service, &screenshotr_client);
    
    if (st_ret != SCREENSHOTR_E_SUCCESS) {
        std::cerr << "[!] Failed to create screenshotr client (error: " << st_ret << ")" << std::endl;
        if (service) lockdownd_service_descriptor_free(service);
        return false;
    }
    
    std::cout << "[+] Screenshotr client created successfully" << std::endl;
    if (service) lockdownd_service_descriptor_free(service);
    return true;
}

void IOSDevice::cleanupClients() {
    if (screenshotr_client) {
        screenshotr_client_free(screenshotr_client);
        screenshotr_client = nullptr;
    }
    
    if (lockdownd_client) {
        lockdownd_client_free(lockdownd_client);
        lockdownd_client = nullptr;
    }
}

bool IOSDevice::captureScreenshot(std::vector<uint8_t>& imageData) {
    if (!connected || !screenshotr_client) {
        return false;
    }
    
    char* imgdata = nullptr;
    uint64_t imgsize = 0;
    
    screenshotr_error_t ret = screenshotr_take_screenshot(screenshotr_client, &imgdata, &imgsize);
    
    if (ret != SCREENSHOTR_E_SUCCESS) {
        std::cerr << "Failed to take screenshot: " << ret << std::endl;
        return false;
    }
    
    // Copy to vector
    imageData.clear();
    imageData.insert(imageData.end(), (uint8_t*)imgdata, (uint8_t*)imgdata + imgsize);
    
    free(imgdata);
    return true;
}

bool IOSDevice::startScreenStream() {
    if (!connected) {
        return false;
    }
    
    streaming = true;
    return true;
}

bool IOSDevice::stopScreenStream() {
    streaming = false;
    return true;
}

bool IOSDevice::sendTouchEvent(float x, float y, int type) {
    // TODO: Implement touch event sending using misagent or similar
    return false;
}

bool IOSDevice::sendHomeButton() {
    // TODO: Implement home button using misagent
    return false;
}