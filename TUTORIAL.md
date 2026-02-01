# HWMonitor - Complete Installation and Setup Tutorial

This comprehensive guide will walk you through the complete setup process for the HWMonitor hardware monitoring system, from installing dependencies to running your first monitoring session.

---

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Part 1: Python Environment Setup](#part-1-python-environment-setup)
3. [Part 2: Installing Required Software](#part-2-installing-required-software)
4. [Part 3: Arduino Setup (Optional)](#part-3-arduino-setup-optional)
5. [Part 4: Configuring the Python Script](#part-4-configuring-the-python-script)
6. [Part 5: Running the Monitor](#part-5-running-the-monitor)
7. [Part 6: Analyzing the Data](#part-6-analyzing-the-data)
8. [Advanced Configuration](#advanced-configuration)
9. [Troubleshooting Guide](#troubleshooting-guide)

---

## Prerequisites

Before starting, ensure you have:

- **Operating System**: Windows 7/8/10/11 (64-bit recommended)
- **Python**: Version 3.7 or higher
- **Hardware**: 
  - NVIDIA GPU (optional, for GPU monitoring)
  - Arduino board with DS18B20 sensors (optional, for external temperature monitoring)
- **Administrator Access**: Required for Open Hardware Monitor installation

---

## Part 1: Python Environment Setup

### Step 1.1: Install Python

1. **Download Python**:
   - Go to [python.org/downloads](https://www.python.org/downloads/)
   - Download Python 3.7 or higher (3.10+ recommended)

2. **Install Python**:
   - Run the installer
   - ✅ **IMPORTANT**: Check "Add Python to PATH" during installation
   - Click "Install Now"
   - Wait for installation to complete

3. **Verify Installation**:
   ```bash
   python --version
   ```
   You should see output like: `Python 3.10.x`

### Step 1.2: Install Required Python Libraries

Open Command Prompt (cmd) or PowerShell and run:

```bash
pip install psutil wmi pyserial pynvml
```

**What each library does**:
- `psutil`: Monitors CPU, RAM, and system processes
- `wmi`: Interfaces with Windows Management Instrumentation for hardware data
- `pyserial`: Communicates with Arduino via serial port
- `pynvml`: Monitors NVIDIA GPU temperature, usage, and memory

**Verify Installation**:
```bash
pip list | findstr "psutil wmi pyserial pynvml"
```

You should see all four libraries listed with their versions.

---

## Part 2: Installing Required Software

### Step 2.1: Install Open Hardware Monitor

Open Hardware Monitor is required for CPU temperature monitoring.

1. **Download**:
   - Go to [openhardwaremonitor.org](https://openhardwaremonitor.org/)
   - Click "Download" and save the ZIP file

2. **Extract**:
   - Right-click the ZIP file → Extract All
   - Choose a permanent location (e.g., `C:\Program Files\OpenHardwareMonitor`)

3. **Run Open Hardware Monitor**:
   - Navigate to the extracted folder
   - Right-click `OpenHardwareMonitor.exe`
   - Select "Run as administrator" (important!)
   - The application will open showing your hardware sensors

4. **Keep it Running**:
   - Minimize (don't close) Open Hardware Monitor
   - It must run in the background while using HWMonitor

**Tip**: Create a shortcut and set it to run as administrator by default:
- Right-click shortcut → Properties → Advanced → Check "Run as administrator"

### Step 2.2: Install NVIDIA Drivers (if applicable)

If you have an NVIDIA GPU:

1. **Check Current Drivers**:
   - Right-click desktop → NVIDIA Control Panel
   - Help → System Information → Driver version

2. **Update if Needed**:
   - Go to [nvidia.com/drivers](https://www.nvidia.com/drivers)
   - Enter your GPU model
   - Download and install the latest driver
   - Restart your computer after installation

---

## Part 3: Arduino Setup (Optional)

This section is only needed if you want to monitor external temperatures with DS18B20 sensors.

### Step 3.1: Hardware Assembly

**Required Components**:
- 1x Arduino board (Uno, Nano, or Mega)
- 4x DS18B20 temperature sensors
- 4x 4.7kΩ resistors (pull-up resistors)
- Breadboard and jumper wires
- USB cable (Arduino to PC)

**Wiring Diagram for Each Sensor**:
```
DS18B20 Pin Layout (looking at flat side):
   ___________
  |  |  |  |  |
  |  |  |  |  |
   ‾‾‾‾‾‾‾‾‾‾‾
   GND  DATA  VCC

Connections:
- GND  → Arduino GND
- DATA → Arduino Pin (A0, A1, A2, or A3) + 4.7kΩ resistor to VCC
- VCC  → Arduino 5V
```

**Pin Assignments**:
- A0: Air Intake temperature
- A1: Radiator temperature
- A2: Case temperature
- A3: Power Supply temperature

### Step 3.2: Install Arduino IDE

1. **Download**:
   - Go to [arduino.cc/software](https://www.arduino.cc/en/software)
   - Download Arduino IDE for Windows

2. **Install**:
   - Run the installer
   - Follow the installation wizard
   - Install USB drivers when prompted

### Step 3.3: Install Required Arduino Libraries

1. **Open Arduino IDE**

2. **Install OneWire Library**:
   - Click: Tools → Manage Libraries
   - Search for "OneWire"
   - Click "Install" on "OneWire by Jim Studt"

3. **Install DallasTemperature Library**:
   - In the same Library Manager
   - Search for "DallasTemperature"
   - Click "Install" on "DallasTemperature by Miles Burton"

### Step 3.4: Upload Arduino Sketch

1. **Open the Sketch**:
   - In Arduino IDE: File → Open
   - Navigate to your HWMonitor folder
   - Open `sketch_jan27d.ino`

2. **Select Your Board**:
   - Tools → Board → Select your Arduino model (e.g., "Arduino Uno")

3. **Select COM Port**:
   - Tools → Port → Select your Arduino's port (e.g., "COM3")
   - If you don't see any ports, check USB connection

4. **Upload**:
   - Click the Upload button (→ arrow icon)
   - Wait for "Done uploading" message

5. **Verify Operation**:
   - Tools → Serial Monitor
   - Set baud rate to 9600
   - You should see temperature readings like:
     ```
     AirIn:22.50	AirRadiator:24.30	AirCase:23.10	AirPowerSupply:25.00
     ```

### Step 3.5: Note Your COM Port

You'll need this for the Python script configuration:

**Windows Method**:
1. Open Device Manager
2. Expand "Ports (COM & LPT)"
3. Note the COM port number (e.g., COM5)

**Arduino IDE Method**:
- Tools → Port (the selected port is your Arduino's COM port)

---

## Part 4: Configuring the Python Script

### Step 4.1: Clone or Download the Repository

```bash
git clone https://github.com/angelodias01/HWMONITOR.git
cd HWMONITOR
```

Or download as ZIP from GitHub and extract.

### Step 4.2: Configure Log File Path

1. **Open `Hwmonitor` file** in a text editor (Notepad++, VS Code, etc.)

2. **Find line 39** (the log_file variable):
   ```python
   log_file = r"C:\Users\olegn\Documents\HWMonitor\HWMonitor\hardware_log.csv"
   ```

3. **Change to your preferred path**:
   ```python
   log_file = r"C:\Users\YourUsername\Documents\HWMonitor\hardware_log.csv"
   ```

   **Tips**:
   - Replace `YourUsername` with your actual Windows username
   - Use raw string (r"...") to handle backslashes correctly
   - The directory will be created automatically if it doesn't exist

### Step 4.3: Configure Serial Port (if using Arduino)

1. **Find line 63** (serial port configuration):
   ```python
   ser = serial.Serial('COM5', 9600, timeout=1)
   ```

2. **Change COM5 to your Arduino's port**:
   ```python
   ser = serial.Serial('COM3', 9600, timeout=1)  # Use your port number
   ```

### Step 4.4: Skip Arduino (if not using external sensors)

If you're **not** using Arduino sensors, you have two options:

**Option A: Comment out serial code** (recommended for beginners):
1. Add `#` before the serial-related lines
2. Or modify the `read_temperatures()` function to return default values

**Option B: Use without Arduino**:
The script will show "N/A" for external temperatures but continue monitoring CPU/GPU/RAM.

---

## Part 5: Running the Monitor

### Step 5.1: Pre-flight Checklist

Before running HWMonitor, verify:
- ✅ Python and all libraries installed
- ✅ Open Hardware Monitor running as administrator
- ✅ Arduino connected (if using external sensors)
- ✅ Configuration file edited with correct paths

### Step 5.2: Start Monitoring

1. **Open Command Prompt**:
   - Press `Win + R`
   - Type `cmd` and press Enter

2. **Navigate to HWMonitor directory**:
   ```bash
   cd C:\path\to\HWMONITOR
   ```

3. **Run the script**:
   ```bash
   python Hwmonitor
   ```

### Step 5.3: Verify Operation

You should see output like:
```
Monitoring started. Data is being saved to: C:\Users\...\hardware_log.csv
2024-01-27 14:30:15 | CPU Temp: 45°C | CPU Usage: 23% | CPU Clock: 3600 MHz | GPU 0 (NVIDIA) | Temp: 42°C | Usage: 15% | Mem: 2048 MB | RAM Usage: 45% | Total RAM: 16384 MB | AirIn Temp: 22.5°C | AirRadiator Temp: 24.3°C | AirCase Temp: 23.1°C | AirPowerSupply Temp: 25.0°C
```

### Step 5.4: Stop Monitoring

- Press `Ctrl + C` to stop
- The script will gracefully close all connections
- You should see: "Serial port closed successfully!"

---

## Part 6: Analyzing the Data

### Step 6.1: Open the CSV Log File

1. **Locate the file**:
   - Navigate to the path you configured (e.g., `C:\Users\YourName\Documents\HWMonitor\`)
   - Find `hardware_log.csv`

2. **Open with Excel or Google Sheets**:
   - Double-click the file (opens in Excel)
   - Or: Right-click → Open with → Microsoft Excel

### Step 6.2: Understanding the Data

**Columns**:
- **Timestamp**: Date and time of reading
- **CPU Package Temp**: Overall CPU temperature (°C)
- **CPU Usage**: CPU utilization percentage
- **CPU Clock Speed**: Current CPU frequency (MHz)
- **GPU Name**: GPU identifier
- **GPU Temp**: GPU temperature (°C)
- **GPU Usage**: GPU utilization percentage
- **GPU Memory Usage**: VRAM used (MB)
- **RAM Usage**: System RAM percentage
- **Total RAM**: Total system memory (MB)
- **AirIn/Radiator/Case/PowerSupply Temp**: External sensor readings (°C)

### Step 6.3: Creating Charts

**In Excel**:
1. Select the data columns you want to visualize
2. Insert → Charts → Line Chart
3. Useful charts:
   - CPU/GPU temperature over time
   - CPU usage vs. time
   - GPU memory usage trends

**Tips**:
- Filter by date/time range for specific analysis
- Use conditional formatting to highlight high temperatures
- Create pivot tables for summary statistics

---

## Advanced Configuration

### Running as a Background Service

**Option 1: Task Scheduler**
1. Open Task Scheduler
2. Create Basic Task
3. Set trigger (e.g., "At startup")
4. Action: Start a program
5. Program: `pythonw.exe`
6. Arguments: `"C:\path\to\HWMONITOR\Hwmonitor"`

**Option 2: NSSM (Non-Sucking Service Manager)**
1. Download NSSM from [nssm.cc](https://nssm.cc/)
2. Install HWMonitor as a Windows service
3. Starts automatically with Windows

### Customizing Update Interval

**In Python script (Hwmonitor)**, find line 196:
```python
time.sleep(2)  # Wait 2 seconds before next reading
```

Change to your desired interval:
```python
time.sleep(5)  # Wait 5 seconds (slower, less data)
time.sleep(1)  # Wait 1 second (faster, more data)
```

### Adding More Temperature Sensors

**Arduino side**:
1. Increase `ONE_WIRE_BUS_COUNT` in sketch
2. Add more pin numbers to `oneWirePins` array
3. Add corresponding labels in the loop

**Python side**:
1. Update CSV header with new column names
2. Modify `read_temperatures()` to parse additional values

---

## Troubleshooting Guide

### Problem: "ModuleNotFoundError: No module named 'psutil'"

**Solution**:
```bash
pip install psutil
```
If still not working:
```bash
python -m pip install psutil
```

### Problem: "Error opening serial port COM5"

**Possible Causes & Solutions**:

1. **Wrong COM port**:
   - Check Device Manager for correct port number
   - Update line 63 in Hwmonitor script

2. **Arduino not connected**:
   - Check USB connection
   - Try a different USB cable or port

3. **Port in use by another program**:
   - Close Arduino IDE Serial Monitor
   - Close other serial terminal programs
   - Restart computer if necessary

4. **Permission denied**:
   - Run Command Prompt as administrator
   - Check USB driver installation

### Problem: "Cannot connect to WMI namespace root\OpenHardwareMonitor"

**Solution**:
1. Ensure Open Hardware Monitor is running
2. Run Open Hardware Monitor as administrator
3. If still failing, restart Open Hardware Monitor
4. Check Windows Event Viewer for WMI errors

### Problem: CPU Temperature shows "N/A"

**Solutions**:
1. Verify Open Hardware Monitor is running
2. Check that Open Hardware Monitor shows CPU temperature
3. Run both OHM and Python script as administrator
4. Update to latest Open Hardware Monitor version

### Problem: GPU Temperature shows "N/A"

**Solutions**:
1. Verify you have an NVIDIA GPU:
   ```bash
   nvidia-smi
   ```
2. Update NVIDIA drivers
3. Reinstall pynvml:
   ```bash
   pip uninstall pynvml
   pip install pynvml
   ```

### Problem: Arduino temperatures show "N/A"

**Solutions**:
1. Check Arduino Serial Monitor shows valid readings
2. Verify sensor wiring and pull-up resistors
3. Test sensors individually
4. Check for:
   - Loose connections
   - Faulty sensors (read as -127°C or 85°C)
   - Incorrect pin assignments

### Problem: CSV file not being created

**Solutions**:
1. Check file path is valid
2. Ensure you have write permissions
3. Try simpler path: `C:\hwmonitor_log.csv`
4. Check disk space

### Problem: Script crashes with "NVML initialization failed"

**Solutions**:
- If you don't have an NVIDIA GPU, comment out GPU-related code
- Or modify script to handle missing GPU gracefully
- Update NVIDIA drivers
- Reinstall CUDA toolkit if using older drivers

---

## Best Practices

1. **Regular Monitoring**:
   - Run during stress tests or gaming sessions
   - Monitor for at least 30 minutes to capture trends

2. **Data Management**:
   - Archive old CSV files monthly
   - Use date stamps in filenames for organization

3. **Temperature Thresholds**:
   - CPU: Typically safe up to 80-85°C
   - GPU: Typically safe up to 80-85°C
   - Take action if consistently above 90°C

4. **Maintenance**:
   - Clean dust from computer regularly
   - Check thermal paste every 1-2 years
   - Verify fan operation

---

## Additional Resources

- **Open Hardware Monitor**: [openhardwaremonitor.org](https://openhardwaremonitor.org/)
- **NVIDIA NVML Documentation**: [NVIDIA Developer](https://developer.nvidia.com/nvidia-management-library-nvml)
- **DS18B20 Datasheet**: [Maxim Integrated](https://datasheets.maximintegrated.com/en/ds/DS18B20.pdf)
- **Arduino Documentation**: [arduino.cc](https://www.arduino.cc/)
- **Python psutil**: [pypi.org/project/psutil](https://pypi.org/project/psutil/)

---

## Getting Help

If you're still having issues:

1. **Check existing GitHub issues**: Someone might have had the same problem
2. **Create a new issue**: Include:
   - Error messages (full text)
   - Your configuration
   - Python version
   - Operating system
   - Steps to reproduce

---

## Conclusion

Congratulations! You now have a fully functional hardware monitoring system. This tool will help you:
- Monitor system health in real-time
- Identify performance bottlenecks
- Detect overheating issues early
- Analyze trends over time

**Next Steps**:
- Experiment with different monitoring intervals
- Set up automated alerts for high temperatures
- Create custom visualizations in Excel
- Share your monitoring data with the community

---

**Happy Monitoring! 🎉📊**

For updates and more information, visit the [GitHub repository](https://github.com/angelodias01/HWMONITOR).
