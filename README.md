🚀 Hardware Health Monitor (C++ | Windows API)
# 🖥️ Hardware Health Monitor

A real-time Hardware Health Monitoring Tool built in C++ using Windows API and PDH (Performance Data Helper).

This tool monitors system resource usage and provides live diagnostics with alert mechanisms.

---

## 📌 Features

✅ Real-time CPU Usage Monitoring  
✅ RAM Usage Monitoring  
✅ Disk Usage Monitoring  
✅ Health Status Classification (Normal / Warning / Critical)  
✅ Automatic Logging System  
✅ Alert System (Sound Notification)  
✅ Unicode-safe Windows API Implementation  

---

## 🛠 Technologies Used

- C++
- Windows API
- PDH (Performance Data Helper)
- Visual Studio
- File Handling (Logging System)

---

## 📊 How It Works

The system:

1. Collects CPU usage using PDH API
2. Retrieves RAM usage using `GlobalMemoryStatusEx`
3. Calculates Disk usage using `GetDiskFreeSpaceEx`
4. Compares values against predefined thresholds
5. Displays health status
6. Logs system report automatically
7. Triggers alert if resource usage exceeds critical level

---

## 🧠 Health Classification Logic

| Usage % | Status     |
|----------|------------|
| < 70%    | Normal     |
| 70–89%   | Warning    |
| ≥ 90%    | Critical   |

---

## 📂 Project Structure



HardwareHealthMonitor/
│
├── main.cpp
├── hardware_report.txt (auto-generated)
└── README.md


---

## ▶️ How To Run

1. Open Visual Studio
2. Create a new C++ Console Application
3. Replace `main.cpp` with the provided source code
4. Build and Run

⚠️ Windows OS Required

---

## 📈 Sample Output



HARDWARE HEALTH MONITOR

CPU Usage : 25.43% -> Normal
RAM Usage : 58% -> Normal
Disk Usage : 62.15% -> Normal


If usage exceeds threshold:



!!! SYSTEM ALERT: CRITICAL RESOURCE USAGE !!!


---

## 📄 Log File

The system automatically generates:



hardware_report.txt


Each log entry includes:
- Date & Time
- CPU Usage
- RAM Usage
- Disk Usage

---

## 🔐 Cybersecurity Relevance

This project demonstrates:

- System monitoring techniques
- Resource spike detection
- Basic anomaly detection logic
- Logging & diagnostics
- Windows performance counters usage

---

## 🚀 Future Improvements

- CPU & GPU Temperature Monitoring
- GUI Version (Qt / Windows Forms)
- Graph Visualization
- Email Alerts
- Background Service Mode
- Log Integrity Protection

---

## 👨‍💻 Author

**Raja Ali Shahid**  
BS Cyber Security Student  
Riphah International University  
