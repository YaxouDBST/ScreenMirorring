#include "webserver.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <map>
#include <cstring>

// Simple HTTP server implementation
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

WebServer::WebServer(int port)
    : port(port), running(false) {
}

WebServer::~WebServer() {
    stop();
}

bool WebServer::start() {
    if (running) {
        return true;
    }
    
    running = true;
    server_thread = std::thread(&WebServer::run, this);
    return true;
}

bool WebServer::stop() {
    running = false;
    if (server_thread.joinable()) {
        server_thread.join();
    }
    return true;
}

bool WebServer::isRunning() const {
    return running;
}

void WebServer::attachIOSDevice(std::shared_ptr<IOSDevice> device) {
    ios_device = device;
}

void WebServer::attachScreenCapture(std::shared_ptr<ScreenCapture> capture) {
    screen_capture = capture;
}

void WebServer::run() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return;
    }
    
    // Allow address reuse
    int reuse = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        std::cerr << "Failed to set socket options" << std::endl;
        close(server_fd);
        return;
    }
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Failed to bind socket" << std::endl;
        close(server_fd);
        return;
    }
    
    if (listen(server_fd, 5) < 0) {
        std::cerr << "Failed to listen on socket" << std::endl;
        close(server_fd);
        return;
    }
    
    std::cout << "[+] Web server listening on port " << port << std::endl;
    
    while (running) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            if (running) {
                std::cerr << "Accept failed" << std::endl;
            }
            continue;
        }
        
        // Read HTTP request
        char buffer[4096] = {0};
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            std::string request(buffer);
            std::string response;
            
            handleRequest(request, response);
            
            send(client_fd, response.c_str(), response.length(), 0);
        }
        
        close(client_fd);
    }
    
    close(server_fd);
}

void WebServer::handleRequest(const std::string& request, std::string& response) {
    // Simple request parsing
    std::istringstream iss(request);
    std::string method, path, protocol;
    iss >> method >> path >> protocol;
    
    // Return a simple HTML response
    std::string html = "<!DOCTYPE html><html><head><title>iOS Screen Mirror</title>"
        "<style>body { font-family: Arial; margin: 20px; background: #1e1e1e; color: #fff; }"
        ".container { max-width: 1200px; }"
        "h1 { color: #4CAF50; }"
        ".screen { width: 100%; border: 2px solid #4CAF50; margin: 20px 0; }"
        ".btn { padding: 10px 20px; margin: 5px; background: #4CAF50; color: white; border: none; cursor: pointer; }"
        ".stats { margin-top: 20px; padding: 10px; background: #333; }"
        "</style></head><body>"
        "<div class='container'>"
        "<h1>iOS Screen Mirror</h1>"
        "<p>Connect your iOS device to view and control it.</p>"
        "<div class='screen'><p style='text-align:center;color:#666;'>Screen Display Here</p></div>"
        "<button class='btn' onclick='alert(\"Capture Frame\")'>Capture Frame</button>"
        "<button class='btn' onclick='alert(\"Start Stream\")'>Start Stream</button>"
        "<button class='btn' onclick='alert(\"Home Button\")'>Home Button</button>"
        "<div class='stats'>"
        "<p>FPS: 0 | Latency: 0ms | Frames: 0</p>"
        "</div></div>"
        "<script>console.log('iOS Screen Mirror loaded');</script>"
        "</body></html>";
    
    // Build HTTP response
    std::ostringstream oss;
    oss << "HTTP/1.1 200 OK\r\n";
    oss << "Content-Type: text/html\r\n";
    oss << "Content-Length: " << html.length() << "\r\n";
    oss << "Connection: close\r\n";
    oss << "\r\n";
    oss << html;
    
    response = oss.str();
}
