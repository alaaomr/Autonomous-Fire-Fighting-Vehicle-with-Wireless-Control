<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Fire-Fighting Robot Dashboard</title>
  <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
  <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
  <style>
    :root {
      --primary: #1e3a8a;
      --danger: #ef4444;
      --warning: #f59e0b;
      --success: #10b981;
      --info: #3b82f6;
      --dark: #111827;
      --light: #f9fafb;
      --gray: #6b7280;
    }
    
    * { 
      box-sizing: border-box; 
      margin: 0; 
      padding: 0; 
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; 
    }
    
    body { 
      background: linear-gradient(135deg, #f0f4f8 0%, #e2ebf0 100%); 
      padding: 20px; 
      min-height: 100vh;
    }
    
    .container {
      max-width: 1400px;
      margin: 0 auto;
    }
    
    h1 { 
      text-align: center; 
      color: var(--primary); 
      margin-bottom: 20px;
      font-size: 2.2rem;
      text-shadow: 0 2px 4px rgba(0,0,0,0.1);
    }
    
    .subtitle {
      text-align: center;
      color: var(--gray);
      margin-bottom: 30px;
      font-weight: 500;
    }

    #statusBar { 
      display: flex; 
      flex-wrap: wrap; 
      justify-content: center; 
      gap: 15px; 
      margin-bottom: 25px; 
    }
    
    .status-indicator {
      background: white; 
      padding: 12px 20px; 
      border-radius: 12px;
      box-shadow: 0 3px 10px rgba(0,0,0,0.1); 
      font-size: 16px;
      display: flex;
      align-items: center;
      gap: 8px;
      min-width: 200px;
    }
    
    .status-indicator i {
      font-size: 18px;
    }

    .btn-container {
      text-align:center; 
      margin-bottom: 30px;
      display: flex;
      justify-content: center;
      flex-wrap: wrap;
      gap: 15px;
    }
    
    .btn { 
      padding: 14px 30px; 
      font-size: 18px; 
      border-radius: 10px; 
      border: none; 
      cursor: pointer; 
      transition: all 0.3s ease;
      display: flex;
      align-items: center;
      gap: 10px;
      font-weight: 600;
      box-shadow: 0 4px 6px rgba(0,0,0,0.1);
    }
    
    .btn-warning { 
      background-color: var(--warning); 
      color: white; 
    }
    
    .btn-warning:hover { 
      background-color: #d97706; 
      transform: translateY(-2px);
      box-shadow: 0 6px 8px rgba(0,0,0,0.15);
    }
    
    .btn-danger { 
      background-color: var(--danger); 
      color: white; 
    }
    
    .btn-danger:hover { 
      background-color: #dc2626; 
      transform: translateY(-2px);
      box-shadow: 0 6px 8px rgba(0,0,0,0.15);
    }
    
    .btn-success {
      background-color: var(--success);
      color: white;
    }
    
    .btn-success:hover {
      background-color: #0d9b6c;
      transform: translateY(-2px);
      box-shadow: 0 6px 8px rgba(0,0,0,0.15);
    }

    .layout { 
      display: flex; 
      flex-wrap: wrap; 
      justify-content: center; 
      gap: 30px; 
      margin-bottom: 30px;
    }
    
    .left-panel, .right-panel { 
      flex: 1; 
      min-width: 320px; 
      max-width: 600px; 
    }
    
    .card {
      background-color: white; 
      padding: 20px; 
      border-radius: 15px;
      box-shadow: 0 4px 20px rgba(0,0,0,0.1); 
      margin-bottom: 20px;
      transition: all 0.4s ease;
      border-left: 5px solid transparent;
    }
    
    .card.danger { 
      background-color: #fee2e2; 
      transform: scale(1.02);
      border-left-color: var(--danger);
      animation: pulse 1.5s infinite;
    }
    
    .card.warning {
      background-color: #fef3c7;
      border-left-color: var(--warning);
    }
    
    .card-header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 15px;
    }
    
    .sensor-title { 
      font-size: 18px; 
      font-weight: 600; 
      color: var(--dark);
      display: flex;
      align-items: center;
      gap: 10px;
    }
    
    .sensor-value { 
      font-size: 28px; 
      font-weight: bold; 
      color: var(--dark); 
      margin: 10px 0;
    }
    
    .sensor-details {
      color: var(--gray);
      font-size: 14px;
      margin-top: 5px;
    }
    
    .progress-container {
      margin-top: 15px;
    }
    
    .progress-bar {
      height: 10px;
      border-radius: 5px;
      background-color: #e5e7eb;
      overflow: hidden;
      margin-top: 5px;
    }
    
    .progress {
      height: 100%;
      border-radius: 5px;
      transition: width 0.5s ease;
    }
    
    .progress-danger {
      background-color: var(--danger);
    }
    
    .progress-warning {
      background-color: var(--warning);
    }
    
    .progress-success {
      background-color: var(--success);
    }
    
    .progress-info {
      background-color: var(--info);
    }
    
    canvas { 
      width: 100% !important; 
      height: 400px !important;
    }
    
    .flame-sensor-grid {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 15px;
      margin-top: 20px;
    }
    
    .flame-sensor {
      background: white;
      border-radius: 10px;
      padding: 15px;
      text-align: center;
      box-shadow: 0 2px 5px rgba(0,0,0,0.1);
      transition: all 0.3s ease;
    }
    
    .flame-sensor.active {
      background: #fee2e2;
      box-shadow: 0 0 15px rgba(239, 68, 68, 0.5);
    }
    
    .flame-sensor i {
      font-size: 24px;
      margin-bottom: 10px;
    }
    
    .flame-sensor-value {
      font-weight: bold;
      font-size: 18px;
    }
    
    .flame-sensor-label {
      font-size: 12px;
      color: var(--gray);
      margin-top: 5px;
    }
    
    .notification {
      position: fixed;
      top: 20px;
      right: 20px;
      background: white;
      padding: 15px 20px;
      border-radius: 8px;
      box-shadow: 0 5px 15px rgba(0,0,0,0.1);
      display: flex;
      align-items: center;
      gap: 10px;
      transform: translateX(200%);
      transition: transform 0.3s ease;
      z-index: 1000;
    }
    
    .notification.show {
      transform: translateX(0);
    }
    
    .notification i {
      font-size: 20px;
    }
    
    .notification-danger {
      border-left: 4px solid var(--danger);
    }
    
    .notification-success {
      border-left: 4px solid var(--success);
    }
    
    .water-level-container {
      display: flex;
      align-items: flex-end;
      height: 200px;
      margin-top: 15px;
      background: #f0f4f8;
      border-radius: 8px;
      padding: 5px;
      position: relative;
      border: 1px solid #e2e8f0;
    }
    
    .water-level {
      width: 100%;
      background: linear-gradient(to top, #3b82f6, #60a5fa);
      border-radius: 6px;
      transition: height 0.5s ease;
      position: relative;
      overflow: hidden;
    }
    
    .water-level::after {
      content: '';
      position: absolute;
      top: 0;
      left: 0;
      right: 0;
      bottom: 0;
      background: linear-gradient(to bottom, 
        rgba(255,255,255,0.8) 0%, 
        rgba(255,255,255,0) 50%, 
        rgba(255,255,255,0.8) 100%);
      animation: waterShimmer 3s infinite linear;
    }
    
    .water-level-marks {
      position: absolute;
      left: 0;
      right: 0;
      top: 0;
      bottom: 0;
      display: flex;
      flex-direction: column;
      justify-content: space-between;
    }
    
    .water-mark {
      display: flex;
      align-items: center;
      height: 1px;
      background: rgba(0,0,0,0.2);
      position: relative;
    }
    
    .water-mark::after {
      content: attr(data-value);
      position: absolute;
      left: calc(100% + 5px);
      font-size: 10px;
      color: var(--gray);
    }
    
    .remote-app-card {
      display: flex;
      flex-direction: column;
      gap: 15px;
    }
    
    .connection-status {
      display: flex;
      align-items: center;
      gap: 10px;
      padding: 10px;
      border-radius: 8px;
      background: #f8fafc;
    }
    
    .connection-icon {
      width: 40px;
      height: 40px;
      border-radius: 50%;
      display: flex;
      align-items: center;
      justify-content: center;
      font-size: 18px;
    }
    
    .connection-icon.connected {
      background: #dcfce7;
      color: #16a34a;
    }
    
    .connection-icon.disconnected {
      background: #fee2e2;
      color: #dc2626;
    }
    
    .connection-details {
      flex: 1;
    }
    
    .connection-title {
      font-weight: 600;
      margin-bottom: 2px;
    }
    
    .connection-meta {
      font-size: 12px;
      color: var(--gray);
    }
    
    .remote-control-buttons {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 10px;
    }
    
    .control-btn {
      background: white;
      border: 1px solid #e2e8f0;
      border-radius: 8px;
      padding: 12px;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      cursor: pointer;
      transition: all 0.2s ease;
    }
    
    .control-btn:hover {
      background: #f8fafc;
      transform: translateY(-2px);
    }
    
    .control-btn i {
      font-size: 20px;
      margin-bottom: 5px;
    }
    
    .control-btn span {
      font-size: 12px;
      color: var(--gray);
    }
    
    @keyframes pulse {
      0% { box-shadow: 0 0 0 0 rgba(239, 68, 68, 0.4); }
      70% { box-shadow: 0 0 0 10px rgba(239, 68, 68, 0); }
      100% { box-shadow: 0 0 0 0 rgba(239, 68, 68, 0); }
    }
    
    @keyframes flicker {
      0%, 100% { opacity: 0.8; }
      50% { opacity: 1; }
    }
    
    @keyframes waterShimmer {
      0% { transform: translateY(-100%); }
      100% { transform: translateY(100%); }
    }
    
    .flame-animation {
      position: fixed;
      bottom: 0;
      left: 0;
      width: 100%;
      height: 100px;
      background: linear-gradient(0deg, rgba(255,100,0,0.8) 0%, rgba(255,200,0,0.4) 70%, transparent 100%);
      z-index: 100;
      display: none;
      animation: flicker 0.5s infinite alternate;
    }
    
    @media (max-width: 768px) {
      .layout {
        flex-direction: column;
      }
      
      .left-panel, .right-panel {
        max-width: 100%;
      }
      
      .btn {
        padding: 12px 20px;
        font-size: 16px;
      }
      
      h1 {
        font-size: 1.8rem;
      }
      
      .flame-sensor-grid {
        grid-template-columns: repeat(2, 1fr);
      }
      
      .remote-control-buttons {
        grid-template-columns: repeat(2, 1fr);
      }
    }
  </style>
</head>
<body>
<div class="container">
  <h1>🔥 Fire-Fighting Robot Dashboard</h1>
  <p class="subtitle">Flame Sensor Monitoring & Fire Detection System</p>

  <div id="statusBar">
    <div class="status-indicator" id="mainStatus">
      <i class="fas fa-circle" style="color: #10b981;"></i>
      <span>Status: Online</span>
    </div>
    <div class="status-indicator" id="flameStatus">
      <i class="fas fa-fire"></i>
      <span>Flame: Not Detected</span>
    </div>
    <div class="status-indicator" id="sensorStatus">
      <i class="fas fa-sensor"></i>
      <span>Sensors: 3/3 Active</span>
    </div>
    <div class="status-indicator">
      <i class="fas fa-battery-three-quarters"></i>
      <span>Battery: <span id="batteryLevel">78%</span></span>
    </div>
    <div class="status-indicator">
      <i class="fas fa-clock"></i>
      <span>Last Update: <span id="timeNow"></span></span>
    </div>
    <div class="status-indicator" id="remoteStatus">
      <i class="fas fa-mobile-alt"></i>
      <span>Remote: Connected</span>
    </div>
  </div>

  <div class="btn-container">
    <button class="btn btn-warning" id="simulateBtn">
      <i class="fas fa-burn"></i>
      <span>Start </span>
    </button>
    <button class="btn btn-success" id="calibrateBtn">
      <i class="fas fa-sliders-h"></i>
      <span>Calibrate Sensors</span>
    </button>
    <button class="btn btn-danger" id="emergencyBtn">
      <i class="fas fa-stop-circle"></i>
      <span>Emergency Stop</span>
    </button>
    <button class="btn btn-info" id="connectBtn" style="background-color: var(--info); color: white;">
      <i class="fas fa-link"></i>
      <span>Connect Remote</span>
    </button>
  </div>

  <div class="layout">
    <div class="left-panel">
      <div class="card">
        <div class="card-header">
          <div class="sensor-title">
            <i class="fas fa-fire"></i>
            <span>Flame Sensor Network</span>
          </div>
          <div class="sensor-details">IR Sensitivity: 760-1100 nm</div>
        </div>
        
        <div class="flame-sensor-grid">
          <div class="flame-sensor" id="sensorFront">
            <i class="fas fa-arrow-up"></i>
            <div class="flame-sensor-value" id="sensorFrontValue">0</div>
            <div class="flame-sensor-label">Front Sensor</div>
          </div>
          <div class="flame-sensor" id="sensorLeft">
            <i class="fas fa-arrow-left"></i>
            <div class="flame-sensor-value" id="sensorLeftValue">0</div>
            <div class="flame-sensor-label">Left Sensor</div>
          </div>
          <div class="flame-sensor" id="sensorRight">
            <i class="fas fa-arrow-right"></i>
            <div class="flame-sensor-value" id="sensorRightValue">0</div>
            <div class="flame-sensor-label">Right Sensor</div>
          </div>
          <div class="flame-sensor" id="sensorIntensity">
            <i class="fas fa-fire-alt"></i>
            <div class="flame-sensor-value" id="sensorIntensityValue">0%</div>
            <div class="flame-sensor-label">Flame Intensity</div>
          </div>
          <div class="flame-sensor" id="sensorDistance">
            <i class="fas fa-ruler"></i>
            <div class="flame-sensor-value" id="sensorDistanceValue">0m</div>
            <div class="flame-sensor-label">Approx. Distance</div>
          </div>
          <div class="flame-sensor" id="sensorConfidence">
            <i class="fas fa-check-circle"></i>
            <div class="flame-sensor-value" id="sensorConfidenceValue">0%</div>
            <div class="flame-sensor-label">Detection Confidence</div>
          </div>
        </div>
      </div>
      
      <div class="card" id="responseCard">
        <div class="card-header">
          <div class="sensor-title">
            <i class="fas fa-robot"></i>
            <span>Robot Response</span>
          </div>
        </div>
        <div class="sensor-value" id="responseStatus">Idle</div>
        <div class="progress-container">
          <div>Response Progress</div>
          <div class="progress-bar">
            <div class="progress progress-info" id="responseProgress" style="width: 0%"></div>
          </div>
        </div>
        <div class="sensor-details" id="responseDetails">Waiting for flame detection...</div>
      </div>
    </div>

    <div class="right-panel">
      <div class="card">
        <div class="card-header">
          <div class="sensor-title">
            <i class="fas fa-chart-line"></i>
            <span>Flame Sensor Data</span>
          </div>
          <div class="sensor-details">Last 30 seconds of sensor readings</div>
        </div>
        <canvas id="flameChart"></canvas>
      </div>
      
      <div class="card">
        <div class="card-header">
          <div class="sensor-title">
            <i class="fas fa-water"></i>
            <span>Extinguishing System</span>
          </div>
        </div>
        <div class="sensor-value" id="waterStatus">Ready</div>
        <div class="progress-container">
          <div>Water Tank Level</div>
          <div class="progress-bar">
            <div class="progress progress-info" id="waterProgress" style="width: 100%"></div>
          </div>
        </div>
        <div class="water-level-container">
          <div class="water-level" id="waterLevelVisual" style="height: 100%;"></div>
          <div class="water-level-marks">
            <div class="water-mark" data-value="100%"></div>
            <div class="water-mark" data-value="75%"></div>
            <div class="water-mark" data-value="50%"></div>
            <div class="water-mark" data-value="25%"></div>
            <div class="water-mark" data-value="0%"></div>
          </div>
        </div>
        <div class="sensor-details" id="waterDetails">Tank capacity: 5L | Pressure: 45 PSI</div>
      </div>
      
      <div class="card">
        <div class="card-header">
          <div class="sensor-title">
            <i class="fas fa-mobile-alt"></i>
            <span>Remote Control App</span>
          </div>
        </div>
        <div class="remote-app-card">
          <div class="connection-status">
            <div class="connection-icon connected" id="connectionIcon">
              <i class="fas fa-link"></i>
            </div>
            <div class="connection-details">
              <div class="connection-title">Connected to Robot</div>
              <div class="connection-meta" id="connectionMeta">Signal strength: Excellent | Latency: 32ms</div>
            </div>
          </div>
          
          <div class="remote-control-buttons">
            <div class="control-btn" id="moveForward">
              <i class="fas fa-arrow-up"></i>
              <span>Forward</span>
            </div>
            <div class="control-btn" id="moveLeft">
              <i class="fas fa-arrow-left"></i>
              <span>Left</span>
            </div>
            <div class="control-btn" id="moveRight">
              <i class="fas fa-arrow-right"></i>
              <span>Right</span>
            </div>
            <div class="control-btn" id="moveBack">
              <i class="fas fa-arrow-down"></i>
              <span>Back</span>
            </div>
            <div class="control-btn" id="sprayWater">
              <i class="fas fa-spray-can"></i>
              <span>Spray</span>
            </div>
            <div class="control-btn" id="stopRobot">
              <i class="fas fa-stop"></i>
              <span>Stop</span>
            </div>
          </div>
        </div>
      </div>
    </div>
  </div>
</div>

<div class="flame-animation" id="flameAnimation"></div>

<div class="notification" id="fireNotification">
  <i class="fas fa-exclamation-triangle" style="color: var(--danger);"></i>
  <div>
    <div class="notification-title">Flame Detected!</div>
    <div class="notification-message">Emergency protocol activated</div>
  </div>
</div>

<div class="notification" id="extinguishNotification">
  <i class="fas fa-check-circle" style="color: var(--success);"></i>
  <div>
    <div class="notification-title">Fire Extinguished!</div>
    <div class="notification-message">System returning to normal</div>
  </div>
</div>

<div class="notification" id="connectionNotification">
  <i class="fas fa-wifi"></i>
  <div>
    <div class="notification-title" id="connectionTitle">Connection Established</div>
    <div class="notification-message" id="connectionMessage">Remote app connected successfully</div>
  </div>
</div>

<audio id="alarm" src="https://www.soundjay.com/misc/sounds/alarm-01.mp3" loop></audio>
<audio id="waterSound" src="https://www.soundjay.com/mechanical/sounds/water-pump-01.mp3" loop></audio>

<script>
  // DOM Elements
  const mainStatus = document.getElementById('mainStatus');
  const flameStatus = document.getElementById('flameStatus');
  const sensorStatus = document.getElementById('sensorStatus');
  const timeNow = document.getElementById('timeNow');
  const batteryLevel = document.getElementById('batteryLevel');
  const remoteStatus = document.getElementById('remoteStatus');
  
  // Flame sensor elements
  const sensorFront = document.getElementById('sensorFront');
  const sensorLeft = document.getElementById('sensorLeft');
  const sensorRight = document.getElementById('sensorRight');
  const sensorFrontValue = document.getElementById('sensorFrontValue');
  const sensorLeftValue = document.getElementById('sensorLeftValue');
  const sensorRightValue = document.getElementById('sensorRightValue');
  const sensorIntensityValue = document.getElementById('sensorIntensityValue');
  const sensorDistanceValue = document.getElementById('sensorDistanceValue');
  const sensorConfidenceValue = document.getElementById('sensorConfidenceValue');
  
  // Response elements
  const responseCard = document.getElementById('responseCard');
  const responseStatus = document.getElementById('responseStatus');
  const responseProgress = document.getElementById('responseProgress');
  const responseDetails = document.getElementById('responseDetails');
  
  // Water system elements
  const waterStatus = document.getElementById('waterStatus');
  const waterProgress = document.getElementById('waterProgress');
  const waterLevelVisual = document.getElementById('waterLevelVisual');
  const waterDetails = document.getElementById('waterDetails');
  
  // Remote app elements
  const connectionIcon = document.getElementById('connectionIcon');
  const connectionMeta = document.getElementById('connectionMeta');
  const connectBtn = document.getElementById('connectBtn');
  
  // Notifications
  const fireNotification = document.getElementById('fireNotification');
  const extinguishNotification = document.getElementById('extinguishNotification');
  const connectionNotification = document.getElementById('connectionNotification');
  const connectionTitle = document.getElementById('connectionTitle');
  const connectionMessage = document.getElementById('connectionMessage');
  
  // Visual effects
  const flameAnimation = document.getElementById('flameAnimation');
  
  // Audio
  const alarm = document.getElementById('alarm');
  const waterSound = document.getElementById('waterSound');
  
  // Simulation variables
  let flameActive = false;
  let simulationInterval;
  let fireStartTime;
  let waterLevel = 100;
  let battery = 78;
  let responseProgressValue = 0;
  let remoteConnected = true;
  let connectionInterval;
  
  // Flame sensor data
  let sensorData = {
    front: 0,
    left: 0,
    right: 0,
    intensity: 0,
    distance: 0,
    confidence: 0
  };
  
  // Initialize flame sensor chart
  const flameCtx = document.getElementById('flameChart').getContext('2d');
  const flameChart = new Chart(flameCtx, {
    type: 'line',
    data: {
      labels: [],
      datasets: [
        { 
          label: 'Front Sensor', 
          borderColor: '#ef4444', 
          backgroundColor: 'rgba(239, 68, 68, 0.1)',
          borderWidth: 2,
          pointRadius: 0,
          data: [], 
          tension: 0.1 
        },
        { 
          label: 'Left Sensor', 
          borderColor: '#f59e0b', 
          backgroundColor: 'rgba(245, 158, 11, 0.1)',
          borderWidth: 2,
          pointRadius: 0,
          data: [], 
          tension: 0.1 
        },
        { 
          label: 'Right Sensor', 
          borderColor: '#10b981', 
          backgroundColor: 'rgba(16, 185, 129, 0.1)',
          borderWidth: 2,
          pointRadius: 0,
          data: [], 
          tension: 0.1 
        },
        { 
          label: 'Flame Intensity', 
          borderColor: '#7c3aed', 
          backgroundColor: 'rgba(124, 58, 237, 0.1)',
          borderWidth: 2,
          pointRadius: 0,
          data: [], 
          tension: 0.1,
          borderDash: [5, 5],
          yAxisID: 'y1'
        }
      ]
    },
    options: {
      responsive: true,
      maintainAspectRatio: false,
      animation: false,
      scales: {
        y: { 
          beginAtZero: true, 
          max: 1024,
          title: {
            display: true,
            text: 'Sensor Value (0-1024)'
          },
          grid: {
            color: 'rgba(0, 0, 0, 0.05)'
          }
        },
        y1: {
          position: 'right',
          beginAtZero: true,
          max: 100,
          title: {
            display: true,
            text: 'Intensity (%)'
          },
          grid: {
            drawOnChartArea: false
          }
        },
        x: {
          grid: {
            display: false
          }
        }
      },
      plugins: {
        legend: {
          position: 'top',
          labels: {
            boxWidth: 12,
            padding: 20,
            usePointStyle: true,
            pointStyle: 'circle'
          }
        },
        tooltip: {
          mode: 'index',
          intersect: false
        },
        annotation: {
          annotations: {
            thresholdLine: {
              type: 'line',
              yMin: 400,
              yMax: 400,
              borderColor: 'rgb(255, 99, 132)',
              borderWidth: 2,
              borderDash: [6, 6],
              label: {
                content: 'Detection Threshold',
                enabled: true,
                position: 'left'
              }
            }
          }
        }
      },
      interaction: {
        mode: 'nearest',
        axis: 'x',
        intersect: false
      }
    }
  });

  // Update chart with new sensor data
  function updateFlameChart() {
    const now = new Date().toLocaleTimeString();
    if (flameChart.data.labels.length > 15) {
      flameChart.data.labels.shift();
      flameChart.data.datasets.forEach(dataset => dataset.data.shift());
    }
    flameChart.data.labels.push(now);
    flameChart.data.datasets[0].data.push(sensorData.front);
    flameChart.data.datasets[1].data.push(sensorData.left);
    flameChart.data.datasets[2].data.push(sensorData.right);
    flameChart.data.datasets[3].data.push(sensorData.intensity);
    flameChart.update();
  }

  // Update time display
  function updateTime() {
    const now = new Date();
    timeNow.innerText = now.toLocaleTimeString();
  }

  // Update battery level (gradual discharge)
  function updateBattery() {
    if (flameActive) {
      battery -= 0.1; // Faster discharge during fire
    } else {
      battery -= 0.02; // Slow discharge normally
    }
    
    if (battery < 0) battery = 0;
    
    batteryLevel.innerText = `${Math.floor(battery)}%`;
    
    // Change battery icon based on level
    const batteryIcon = mainStatus.querySelector('i');
    if (battery > 70) {
      batteryIcon.style.color = '#10b981';
    } else if (battery > 30) {
      batteryIcon.style.color = '#f59e0b';
    } else {
      batteryIcon.style.color = '#ef4444';
    }
  }

  // Update remote connection status
  function updateConnection() {
    if (!remoteConnected) return;
    
    // Simulate connection quality changes
    const qualities = ['Excellent', 'Good', 'Fair', 'Poor'];
    const latencies = [32, 45, 68, 92, 120];
    const randomQuality = qualities[Math.floor(Math.random() * qualities.length)];
    const randomLatency = latencies[Math.floor(Math.random() * latencies.length)];
    
    connectionMeta.textContent = `Signal strength: ${randomQuality} | Latency: ${randomLatency}ms`;
    
    // Update connection icon based on quality
    if (randomQuality === 'Excellent' || randomQuality === 'Good') {
      connectionIcon.className = 'connection-icon connected';
      connectionIcon.innerHTML = '<i class="fas fa-link"></i>';
    } else {
      connectionIcon.className = 'connection-icon warning';
      connectionIcon.innerHTML = '<i class="fas fa-exclamation-triangle"></i>';
    }
  }

  // Update flame sensor values
  function updateSensors() {
    if (flameActive) {
      // Simulate flame detection with some randomness
      sensorData.front = Math.min(1024, sensorData.front + 50 + Math.random() * 100);
      sensorData.left = Math.min(1024, sensorData.left + 30 + Math.random() * 80);
      sensorData.right = Math.min(1024, sensorData.right + 30 + Math.random() * 80);
      sensorData.intensity = Math.min(100, sensorData.intensity + 5 + Math.random() * 10);
      sensorData.distance = Math.max(0.1, sensorData.distance - 0.1 - Math.random() * 0.2);
      sensorData.confidence = Math.min(100, sensorData.confidence + 5 + Math.random() * 15);
      
      // Ensure values don't go below 0
      sensorData.distance = Math.max(0.1, sensorData.distance);
    } else {
      // Gradually return to normal when no flame
      sensorData.front = Math.max(0, sensorData.front - 10 - Math.random() * 20);
      sensorData.left = Math.max(0, sensorData.left - 8 - Math.random() * 15);
      sensorData.right = Math.max(0, sensorData.right - 8 - Math.random() * 15);
      sensorData.intensity = Math.max(0, sensorData.intensity - 5 - Math.random() * 10);
      sensorData.distance = Math.min(5, sensorData.distance + 0.1 + Math.random() * 0.2);
      sensorData.confidence = Math.max(0, sensorData.confidence - 10 - Math.random() * 20);
    }
    
    // Update sensor displays
    sensorFrontValue.textContent = Math.floor(sensorData.front);
    sensorLeftValue.textContent = Math.floor(sensorData.left);
    sensorRightValue.textContent = Math.floor(sensorData.right);
    sensorIntensityValue.textContent = `${Math.floor(sensorData.intensity)}%`;
    sensorDistanceValue.textContent = `${sensorData.distance.toFixed(1)}m`;
    sensorConfidenceValue.textContent = `${Math.floor(sensorData.confidence)}%`;
    
    // Highlight active sensors
    sensorFront.classList.toggle('active', sensorData.front > 400);
    sensorLeft.classList.toggle('active', sensorData.left > 400);
    sensorRight.classList.toggle('active', sensorData.right > 400);
  
    // Update flame status
    const anyFlameDetected = sensorData.front > 400 || sensorData.left > 400 || sensorData.right > 400;
    if (anyFlameDetected) {
      flameStatus.innerHTML = '<i class="fas fa-fire" style="color: #ef4444;"></i><span>Flame: DETECTED</span>';
    } else {
      flameStatus.innerHTML = '<i class="fas fa-fire"></i><span>Flame: Not Detected</span>';
    }
    
    return anyFlameDetected;
  }

  // Update robot response
  function updateResponse(flameDetected) {
    if (flameDetected) {
      responseCard.classList.add('danger');
      responseStatus.textContent = 'Extinguishing Fire';
      responseStatus.style.color = 'var(--danger)';
      
      // Increase response progress when flame is detected
      responseProgressValue = Math.min(100, responseProgressValue + 2);
      responseProgress.style.width = `${responseProgressValue}%`;
      responseProgress.className = 'progress progress-danger';
      
      if (responseProgressValue < 30) {
        responseDetails.textContent = 'Approaching fire source...';
      } else if (responseProgressValue < 70) {
        responseDetails.textContent = 'Positioning for optimal spray...';
      } else {
        responseDetails.textContent = 'Spraying water to extinguish flames...';
      }
      
      // Use water when actively fighting fire
      if (responseProgressValue > 30) {
        waterLevel = Math.max(0, waterLevel - 0.5);
        waterProgress.style.width = `${waterLevel}%`;
        waterLevelVisual.style.height = `${waterLevel}%`;
        waterStatus.textContent = 'Active';
        waterDetails.textContent = `Extinguishing | Pressure: ${Math.floor(60 + Math.random() * 20)} PSI`;
        
        if (waterLevel < 30) {
          waterProgress.className = 'progress progress-danger';
          waterStatus.style.color = 'var(--danger)';
        } else if (waterLevel < 70) {
          waterProgress.className = 'progress progress-warning';
          waterStatus.style.color = 'var(--warning)';
        }
      }
    } else {
      // Reset response when no flame
      if (responseProgressValue > 0) {
        responseProgressValue = Math.max(0, responseProgressValue - 1);
        responseProgress.style.width = `${responseProgressValue}%`;
        
        if (responseProgressValue === 0) {
          responseCard.classList.remove('danger');
          responseStatus.textContent = 'Idle';
          responseStatus.style.color = 'var(--dark)';
          responseDetails.textContent = 'Waiting for flame detection...';
          responseProgress.className = 'progress progress-info';
          
          // Reset water status
          waterStatus.textContent = 'Ready';
          waterStatus.style.color = 'var(--dark)';
          waterDetails.textContent = 'Tank capacity: 5L | Pressure: 45 PSI';
        } else {
          responseStatus.textContent = 'Returning to Base';
          responseDetails.textContent = 'Mission complete, returning to home position...';
        }
      }
    }
  }

  // Show notification
  function showNotification(notification) {
    notification.classList.add('show');
    setTimeout(() => {
      notification.classList.remove('show');
    }, 5000);
  }

  // Toggle remote connection
  function toggleConnection() {
    remoteConnected = !remoteConnected;
    
    if (remoteConnected) {
      // Connect
      clearInterval(connectionInterval);
      connectionInterval = setInterval(updateConnection, 3000);
      updateConnection();
      
      remoteStatus.innerHTML = '<i class="fas fa-circle" style="color: #10b981;"></i><span>Remote: Connected</span>';
      connectionIcon.className = 'connection-icon connected';
      connectionIcon.innerHTML = '<i class="fas fa-link"></i>';
      connectBtn.innerHTML = '<i class="fas fa-unlink"></i><span>Disconnect</span>';
      
      connectionTitle.textContent = 'Connection Established';
      connectionMessage.textContent = 'Remote app connected successfully';
      connectionNotification.classList.add('notification-success');
      showNotification(connectionNotification);
    } else {
      // Disconnect
      clearInterval(connectionInterval);
      
      remoteStatus.innerHTML = '<i class="fas fa-circle" style="color: #ef4444;"></i><span>Remote: Disconnected</span>';
      connectionIcon.className = 'connection-icon disconnected';
      connectionIcon.innerHTML = '<i class="fas fa-unlink"></i>';
      connectionMeta.textContent = 'No connection to robot';
      connectBtn.innerHTML = '<i class="fas fa-link"></i><span>Connect</span>';
      
      connectionTitle.textContent = 'Connection Lost';
      connectionMessage.textContent = 'Remote app disconnected from robot';
      connectionNotification.classList.remove('notification-success');
      connectionNotification.classList.add('notification-danger');
      showNotification(connectionNotification);
    }
  }

  // Start fire simulation
  document.getElementById('simulateBtn').onclick = () => {
    if (flameActive) return;

    flameActive = true;
    fireStartTime = Date.now();
    
    // Play alarm and show effects
    alarm.play();
    flameAnimation.style.display = 'block';
    
    // Update status indicators
    mainStatus.innerHTML = '<i class="fas fa-circle" style="color: #ef4444;"></i><span>Status: Emergency</span>';
    
    // Show fire notification
    showNotification(fireNotification);
    
    // Start simulation interval
    simulationInterval = setInterval(() => {
      const flameDetected = updateSensors();
      updateResponse(flameDetected);
      updateBattery();
      updateTime();
      updateFlameChart();
      
      // Random chance to extinguish fire (increases over time)
      const elapsed = (Date.now() - fireStartTime) / 1000;
      if (elapsed > 5 && Math.random() > 0.95) {
        stopFire();
      }
      
      // Stop if water runs out
      if (waterLevel <= 0) {
        stopFire();
        waterLevel = 0;
        waterProgress.style.width = '0%';
        waterLevelVisual.style.height = '0%';
      }
    }, 500);
  };

  // Calibrate sensors
  document.getElementById('calibrateBtn').onclick = () => {
    if (flameActive) return;
    
    // Simulate calibration process
    responseStatus.textContent = 'Calibrating';
    responseDetails.textContent = 'Adjusting sensor sensitivity...';
    responseProgress.style.width = '0%';
    responseProgress.className = 'progress progress-info';
    
    let calProgress = 0;
    const calInterval = setInterval(() => {
      calProgress += 5;
      responseProgress.style.width = `${calProgress}%`;
      
      if (calProgress >= 100) {
        clearInterval(calInterval);
        responseStatus.textContent = 'Calibration Complete';
        responseDetails.textContent = 'All sensors calibrated successfully';
        setTimeout(() => {
          responseStatus.textContent = 'Idle';
          responseDetails.textContent = 'Waiting for flame detection...';
          responseProgress.style.width = '0%';
        }, 3000);
      }
    }, 100);
  };

  // Stop fire simulation
  function stopFire() {
    clearInterval(simulationInterval);
    flameActive = false;
    
    // Stop sounds and effects
    alarm.pause();
    alarm.currentTime = 0;
    waterSound.pause();
    waterSound.currentTime = 0;
    flameAnimation.style.display = 'none';
    
    // Show extinguish notification
    showNotification(extinguishNotification);
    
    // Reset status
    mainStatus.innerHTML = '<i class="fas fa-circle" style="color: #10b981;"></i><span>Status: Online</span>';
  }

  // Emergency stop button
  document.getElementById('emergencyBtn').onclick = () => {
    if (flameActive) {
      stopFire();
    }
    
    // Reset all values to normal
    sensorData = {
      front: 0,
      left: 0,
      right: 0,
      intensity: 0,
      distance: 0,
      confidence: 0
    };
    
    waterLevel = 100;
    waterProgress.style.width = '100%';
    waterLevelVisual.style.height = '100%';
    waterProgress.className = 'progress progress-info';
    waterStatus.textContent = 'Ready';
    waterStatus.style.color = 'var(--dark)';
    waterDetails.textContent = 'Tank capacity: 5L | Pressure: 45 PSI';
    
    responseProgressValue = 0;
    responseProgress.style.width = '0%';
    responseCard.classList.remove('danger');
    responseStatus.textContent = 'Idle';
    responseStatus.style.color = 'var(--dark)';
    responseDetails.textContent = 'Waiting for flame detection...';
    
    updateSensors();
    updateTime();
  };

  // Remote control buttons
  document.getElementById('moveForward').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Moving Forward';
    responseDetails.textContent = 'Manual control: Moving forward at 0.5m/s';
  };

  document.getElementById('moveLeft').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Turning Left';
    responseDetails.textContent = 'Manual control: Turning left at 30°/s';
  };

  document.getElementById('moveRight').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Turning Right';
    responseDetails.textContent = 'Manual control: Turning right at 30°/s';
  };

  document.getElementById('moveBack').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Moving Backward';
    responseDetails.textContent = 'Manual control: Moving backward at 0.3m/s';
  };

  document.getElementById('sprayWater').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Manual Spray';
    responseDetails.textContent = 'Manually spraying water at target';
    waterSound.play();
    
    // Use some water
    waterLevel = Math.max(0, waterLevel - 5);
    waterProgress.style.width = `${waterLevel}%`;
    waterLevelVisual.style.height = `${waterLevel}%`;
  };

  document.getElementById('stopRobot').onclick = () => {
    if (!remoteConnected) return;
    responseStatus.textContent = 'Stopped';
    responseDetails.textContent = 'Manual control: Robot stopped';
    waterSound.pause();
    waterSound.currentTime = 0;
  };

  // Connect/disconnect remote
  document.getElementById('connectBtn').onclick = toggleConnection;

  // Initialize with normal values
  updateTime();
  updateBattery();
  updateSensors();
  updateFlameChart();
  toggleConnection(); // Start with connected state
  
  // Update battery and sensors periodically
  setInterval(() => {
    if (!flameActive) {
      updateBattery();
      updateSensors();
      updateTime();
      updateFlameChart();
    }
  }, 3000);
</script>
</body>
</html>