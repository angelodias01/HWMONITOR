# HWMonitor Project

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.7+](https://img.shields.io/badge/python-3.7+-blue.svg)](https://www.python.org/downloads/)

## Overview

**HWMonitor** is a Python-based hardware monitoring tool designed to track and log critical system parameters in real-time. It is ideal for system administrators, developers, and hardware enthusiasts who need to monitor system performance, diagnose issues, or analyze hardware behavior over time.

The tool collects data such as CPU temperature, usage, clock speed, GPU performance, RAM usage, and external temperature readings from a serial device (e.g., an Arduino-based sensor). The collected data is stored in a CSV file for later analysis and can also be transmitted via a serial port for real-time monitoring.

---

## Key Features

- **CPU Monitoring**:
  - Logs CPU package temperature (via Open Hardware Monitor)
  - Tracks CPU usage (percentage)
  - Monitors CPU clock speed (MHz)

- **GPU Monitoring**:
  - Supports multiple NVIDIA GPUs
  - Captures GPU temperature, utilization (%), and memory usage (MB)
  - Automatic detection of all available NVIDIA GPUs

- **RAM Monitoring**:
  - Tracks RAM usage (percentage)
  - Logs total available memory (MB)

- **External Sensors**:
  - Reads external temperature sensors connected via a serial port (e.g., Arduino)
  - Supports up to 4 DS18B20 temperature sensors
  - Monitors: Air intake, radiator, case, and power supply temperatures

- **Data Logging**:
  - Saves all collected data in a CSV file for easy analysis
  - Real-time data is printed to the console
  - Automatic log directory creation

- **Serial Communication**:
  - Sends monitoring data via serial communication to external devices (optional)
  - Configurable COM port and baud rate

---

## Requirements

### Software Requirements

- **Python 3.7 or higher**
- **Python Libraries**:
  - `psutil` - Cross-platform system and process utilities
  - `wmi` - Windows Management Instrumentation (Windows only)
  - `pyserial` - Serial port communication
  - `pynvml` - NVIDIA GPU monitoring library

- **Open Hardware Monitor**:
  - Required for CPU temperature readings
  - Must be running in the background
  - Download from: [Open Hardware Monitor](https://openhardwaremonitor.org/)

### Hardware Requirements

- **NVIDIA GPU** (optional):
  - Required for GPU monitoring using the `pynvml` library
  - Supports multiple GPUs

- **External Temperature Sensor** (optional):
  - Arduino board (Uno, Nano, Mega, etc.)
  - 4x DS18B20 temperature sensors
  - 4x 4.7kΩ pull-up resistors
  - USB cable for serial communication

---

## Installation

### Quick Start

1. **Clone the repository**:
   ```bash
   git clone https://github.com/angelodias01/HWMONITOR.git
   cd HWMONITOR
   ```

2. **Install Python dependencies**:
   ```bash
   pip install psutil wmi pyserial pynvml
   ```

3. **Download and install Open Hardware Monitor**:
   - Download from [openhardwaremonitor.org](https://openhardwaremonitor.org/)
   - Extract and run `OpenHardwareMonitor.exe` as administrator
   - Keep it running in the background

4. **Configure the script** (optional):
   - Edit `Hwmonitor` file to change the log file path (line 39)
   - Change the COM port if your Arduino is on a different port (line 63)

5. **Run the monitoring script**:
   ```bash
   python Hwmonitor
   ```

For detailed installation instructions, see [TUTORIAL.md](TUTORIAL.md).

---

## Usage

### Running the Monitor

1. Ensure Open Hardware Monitor is running
2. Connect your Arduino (if using external sensors)
3. Run the Python script:
   ```bash
   python Hwmonitor
   ```

### Stopping the Monitor

Press `Ctrl+C` to stop the monitoring and gracefully close all connections.

### Output Files

- **CSV Log File**: `C:\Users\<username>\Documents\HWMonitor\HWMonitor\hardware_log.csv`
  - Contains timestamped entries with all monitored parameters
  - Can be opened in Excel, Google Sheets, or any CSV viewer

- **Console Output**: Real-time monitoring data displayed in the terminal

---

## Configuration

### Customizing Log File Location

Edit line 39 in `Hwmonitor`:
```python
log_file = r"C:\Your\Custom\Path\hardware_log.csv"
```

### Changing Serial Port

Edit line 63 in `Hwmonitor` to match your Arduino's COM port:
```python
ser = serial.Serial('COM5', 9600, timeout=1)  # Change COM5 to your port
```

To find your Arduino's COM port:
- Windows: Device Manager > Ports (COM & LPT)
- Arduino IDE: Tools > Port

---

## Use Cases

- **System Performance Monitoring**:
  - Track CPU, GPU, and RAM usage to identify bottlenecks or performance issues

- **Hardware Diagnostics**:
  - Monitor temperatures and usage to detect overheating or hardware failures

- **Environmental Monitoring**:
  - Use external sensors to monitor air intake and exhaust temperatures in server rooms or other environments

- **Data Analysis**:
  - Analyze logged data over time to identify trends or optimize system performance

- **Overclocking Safety**:
  - Monitor temperatures during stress tests to ensure safe operating conditions

---

## Troubleshooting

### Common Issues

1. **"Error opening serial port COM5"**
   - Check if Arduino is connected and powered on
   - Verify the COM port number in Device Manager
   - Close other applications that might be using the serial port

2. **"Cannot connect to WMI namespace"**
   - Ensure Open Hardware Monitor is running as administrator
   - Restart Open Hardware Monitor if necessary

3. **"NVML initialization failed"**
   - Install latest NVIDIA drivers
   - Ensure you have an NVIDIA GPU

4. **No temperature readings**
   - For CPU: Check that Open Hardware Monitor is running
   - For GPU: Verify NVIDIA drivers are installed
   - For Arduino: Check serial connection and sensor wiring

---

## Project Structure

```
HWMONITOR/
├── Hwmonitor                    # Main Python monitoring script
├── sketch_jan27d.ino            # Arduino temperature sensor sketch
├── OpenHardwareMonitorLib.dll   # Open Hardware Monitor library
├── OpenHardwareMonitorLib.sys   # Open Hardware Monitor driver
├── README.md                    # This file
└── TUTORIAL.md                  # Detailed installation tutorial
```

---

---

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

---

## License

This project is open-source and available under the **MIT License**. Feel free to modify, distribute, and use it for personal or commercial purposes.

---

## Support

If you encounter any issues or have questions:
1. Check the [Troubleshooting](#troubleshooting) section
2. Review the [TUTORIAL.md](TUTORIAL.md) for detailed setup instructions
3. Open an issue on GitHub

---

## Acknowledgments

- [Open Hardware Monitor](https://openhardwaremonitor.org/) - For providing CPU temperature monitoring
- [NVIDIA NVML](https://developer.nvidia.com/nvidia-management-library-nvml) - For GPU monitoring capabilities
- [DallasTemperature Library](https://github.com/milesburton/Arduino-Temperature-Control-Library) - For DS18B20 sensor support

---

## Author

Hardware Monitoring Team

---

**Happy Monitoring! 🌡️📊**
