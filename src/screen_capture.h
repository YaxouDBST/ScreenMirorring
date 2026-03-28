#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include "ios_device.h"

class ScreenCapture {
public:
    ScreenCapture(std::shared_ptr<IOSDevice> device);
    ~ScreenCapture();
    
    // Capture operations
    bool captureFrame(std::vector<uint8_t>& jpegData);
    bool startContinuousCapture();
    bool stopContinuousCapture();
    
    // Configuration
    void setQuality(int quality); // 1-100
    void setFrameRate(int fps); // target frames per second
    void setResolution(int width, int height);
    
    // Stats
    int getCurrentFrameRate() const;
    int getDroppedFrames() const;
    int getAverageLatencyMs() const;
    
private:
    std::shared_ptr<IOSDevice> device;
    int quality;
    int target_fps;
    int width;
    int height;
    bool capturing;
    
    std::vector<uint8_t> encodeToJPEG(const std::vector<uint8_t>& rawImage);
};
