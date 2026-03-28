#ifndef IOS_DEVICE_H
#define IOS_DEVICE_H

#include <string>
#include <vector>
#include <cstdint>

// libimobiledevice headers
#include <libimobiledevice/libimobiledevice.h>
#include <libimobiledevice/lockdown.h>
#include <libimobiledevice/screenshotr.h>

class IOSDevice {
public:
    IOSDevice();
    ~IOSDevice();
    
    // Connection management
    bool connect();
    bool disconnect();
    bool isConnected() const;
    
    // Device information
    std::string getDeviceUDID() const;
    std::string getDeviceName() const;
    std::string getOSVersion() const;
    
    // Screen capture
    bool captureScreenshot(std::vector<uint8_t>& imageData);
    
    // Streaming control
    bool startScreenStream();
    bool stopScreenStream();
    bool isStreaming() const { return streaming; }
    
    // Input events
    bool sendTouchEvent(float x, float y, int type);
    bool sendHomeButton();
    
private:
    idevice_t device;
    lockdownd_client_t lockdownd_client;
    screenshotr_client_t screenshotr_client;
    std::string device_udid;
    bool connected;
    bool streaming;
    
    // Helper methods
    bool initializeClients();
    void cleanupClients();
};

#endif // IOS_DEVICE_H