#pragma once

#include <vector>
#include <cstdint>

class VideoEncoder {
public:
    VideoEncoder();
    ~VideoEncoder();
    
    // JPEG encoding
    static std::vector<uint8_t> encodeJPEG(
        const uint8_t* imageData, 
        int width, 
        int height, 
        int quality = 80
    );
    
    // H.264 encoding (for future use)
    static std::vector<uint8_t> encodeH264(
        const uint8_t* imageData,
        int width,
        int height,
        int bitrate = 2000 // kbps
    );
    
private:
    // Internal encoding functions
};
