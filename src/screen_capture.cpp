#include "screen_capture.h"
#include "video_encoder.h"
#include <iostream>
#include <chrono>

ScreenCapture::ScreenCapture(std::shared_ptr<IOSDevice> device)
    : device(device), quality(80), target_fps(30), 
      width(1080), height(1920), capturing(false) {
}

ScreenCapture::~ScreenCapture() {
    stopContinuousCapture();
}

bool ScreenCapture::captureFrame(std::vector<uint8_t>& jpegData) {
    if (!device || !device->isConnected()) {
        return false;
    }
    
    std::vector<uint8_t> rawImage;
    
    if (!device->captureScreenshot(rawImage)) {
        return false;
    }
    
    jpegData = encodeToJPEG(rawImage);
    return !jpegData.empty();
}

bool ScreenCapture::startContinuousCapture() {
    if (capturing) {
        return true;
    }
    
    if (!device || !device->isConnected()) {
        std::cerr << "Device not connected" << std::endl;
        return false;
    }
    
    capturing = true;
    std::cout << "[+] Continuous screen capture started" << std::endl;
    return true;
}

bool ScreenCapture::stopContinuousCapture() {
    capturing = false;
    return true;
}

void ScreenCapture::setQuality(int q) {
    quality = std::max(1, std::min(100, q));
}

void ScreenCapture::setFrameRate(int fps) {
    target_fps = std::max(1, std::min(60, fps));
}

void ScreenCapture::setResolution(int w, int h) {
    width = w;
    height = h;
}

int ScreenCapture::getCurrentFrameRate() const {
    return target_fps;
}

int ScreenCapture::getDroppedFrames() const {
    return 0; // TODO: Track dropped frames
}

int ScreenCapture::getAverageLatencyMs() const {
    return 0; // TODO: Track latency
}

std::vector<uint8_t> ScreenCapture::encodeToJPEG(const std::vector<uint8_t>& rawImage) {
    // TODO: For now, assume rawImage is already PNG/JPEG data from screenshotr
    // In a real implementation, we would convert pixel data to JPEG
    return rawImage;
}
