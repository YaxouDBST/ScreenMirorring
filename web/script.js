// iOS Screen Mirror Web Interface
// Statistics tracking
const stats = {
    frameCount: 0,
    droppedFrames: 0,
    totalLatency: 0,
    frameTimestamps: [],
    isStreaming: false,
    startTime: null,
    lastCaptureTime: null
};

// Initialize
document.addEventListener('DOMContentLoaded', () => {
    updateDeviceStatus();
    setupEventListeners();
    startStatsUpdate();
});

function setupEventListeners() {
    document.getElementById('streamBtn').addEventListener('click', toggleStream);
}

function updateDeviceStatus() {
    fetch('/api/device-status')
        .then(r => r.json())
        .then(data => {
            const statusEl = document.getElementById('deviceStatus');
            if (data.connected) {
                statusEl.innerHTML = `✅ Connected: ${data.name} (${data.os_version})`;
                statusEl.style.borderLeftColor = '#4CAF50';
            } else {
                statusEl.innerHTML = '❌ Disconnected';
                statusEl.style.borderLeftColor = '#f44336';
            }
        })
        .catch(err => {
            console.error('Failed to get device status:', err);
            document.getElementById('deviceStatus').innerHTML = '❌ Error';
        });
}

function captureFrame() {
    const spinner = document.getElementById('loadingSpinner');
    spinner.style.display = 'block';
    
    const startTime = performance.now();
    
    fetch('/api/capture')
        .then(r => {
            const endTime = performance.now();
            const latency = Math.round(endTime - startTime);
            
            stats.totalLatency += latency;
            stats.frameCount++;
            
            return r.blob();
        })
        .then(blob => {
            const img = document.getElementById('screenDisplay');
            img.src = URL.createObjectURL(blob);
            
            img.onload = () => {
                spinner.style.display = 'none';
            };
        })
        .catch(err => {
            console.error('Failed to capture frame:', err);
            spinner.style.display = 'none';
        });
}

function toggleStream() {
    const btn = document.getElementById('streamBtn');
    stats.isStreaming = !stats.isStreaming;
    
    if (stats.isStreaming) {
        btn.innerHTML = '⏸️ Stop Stream';
        btn.classList.add('active');
        startStreaming();
        document.getElementById('statusValue').textContent = 'Streaming';
    } else {
        btn.innerHTML = '▶️ Start Stream';
        btn.classList.remove('active');
        stopStreaming();
        document.getElementById('statusValue').textContent = 'Idle';
    }
}

let streamInterval = null;

function startStreaming() {
    const fps = parseInt(document.getElementById('frameRate').value) || 30;
    const interval = 1000 / fps;
    
    stats.frameTimestamps = [];
    
    streamInterval = setInterval(() => {
        if (stats.isStreaming) {
            captureFrame();
        }
    }, interval);
}

function stopStreaming() {
    if (streamInterval) {
        clearInterval(streamInterval);
        streamInterval = null;
    }
}

function sendHomeButton() {
    fetch('/api/control', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ action: 'home' })
    }).catch(err => console.error('Home button failed:', err));
}

function sendLockButton() {
    fetch('/api/control', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ action: 'lock' })
    }).catch(err => console.error('Lock button failed:', err));
}

function sendVolumeUp() {
    fetch('/api/control', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ action: 'volume_up' })
    }).catch(err => console.error('Volume up failed:', err));
}

function sendVolumeDown() {
    fetch('/api/control', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ action: 'volume_down' })
    }).catch(err => console.error('Volume down failed:', err));
}

function updateQuality(value) {
    document.getElementById('qualityValue').textContent = value + '%';
    fetch('/api/settings', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ quality: parseInt(value) })
    }).catch(err => console.error('Quality update failed:', err));
}

function updateFrameRate(value) {
    console.log('Frame rate changed to:', value);
    if (stats.isStreaming) {
        stopStreaming();
        setTimeout(startStreaming, 100);
    }
}

function calculateFPS() {
    const now = performance.now();
    stats.frameTimestamps.push(now);
    
    // Keep only last 60 frames (1 second at 60 FPS)
    stats.frameTimestamps = stats.frameTimestamps.filter(t => now - t < 1000);
    
    return stats.frameTimestamps.length;
}

function startStatsUpdate() {
    setInterval(() => {
        const fps = calculateFPS();
        const avgLatency = stats.frameCount > 0 
            ? Math.round(stats.totalLatency / stats.frameCount) 
            : 0;
        
        document.getElementById('fpsValue').textContent = fps;
        document.getElementById('latencyValue').textContent = avgLatency + 'ms';
        document.getElementById('frameCountValue').textContent = stats.frameCount;
    }, 500);
    
    // Update device status every 5 seconds
    setInterval(updateDeviceStatus, 5000);
}

// Keyboard shortcuts
document.addEventListener('keydown', (e) => {
    if (e.code === 'Space') {
        e.preventDefault();
        captureFrame();
    }
    if (e.code === 'KeyS' && e.ctrlKey) {
        e.preventDefault();
        toggleStream();
    }
    if (e.code === 'KeyH' && e.ctrlKey) {
        e.preventDefault();
        sendHomeButton();
    }
});
