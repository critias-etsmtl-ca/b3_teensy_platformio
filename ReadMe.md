# **I. Setting Up the Environment**

Follow these steps to configure VS Code with PlatformIO for flashing the Teensy 4.1:

---

## **1. Install VS Code**
   Download and install VS Code:  
   [Download VS Code](https://code.visualstudio.com/docs/setup/windows)


---

## **2. Install PlatformIO**
   Install the PlatformIO extension in VS Code:  
   [Install PlatformIO](https://platformio.org/install/ide?install=vscode)

---

## **3. Install LIS3DH Library**

Navigate to the Library Manager:
   In the PlatformIO Home interface, click Libraries.

Search for the LIS3DH library:
   Type LIS3DH or DFRobot LIS3DH in the search bar.

Select the correct library:
   Locate the DFRobot_LIS3DH library from the search results.
   Confirm it matches the desired library (check the documentation or repository link).

Install the library:
   Click the Install button for the appropriate version of the library.
   Wait for the installation process to complete.

## **4. Install Git**  
This step is necessary only if you plan to use **GitLab** for this project.

1. **Download and Install Git**:  
   [Download Git](https://git-scm.com/downloads/win)
2. Follow the installation wizard and select the **default settings**.

---

## **5. Download the Project**

### **A. Using GitLab**
a. **Access the Project Repository**:  
   [Project Repository](https://gitlab.critias.ca/critias_projects/ms/MS_Mohammed_Raki/b3_teensy_platformio)

b. **Clone the Repository Using VS Code**:
   - Go to the repository page.
   - Click on **Code** and select **HTTPS**.
   - In your browser, use the **Open with VS Code** option.
   - Choose a folder where you want to clone the project. Once selected, VS Code will provide the following options:
     - **Open**: Opens the project in the current window.
     - **Open in New Window**: Opens the project in a new VS Code window.
     - **Add to Workspace**: Adds the project to your existing workspace.

### **B. Without GitLab**
a. **Access the Project Repository**:  
   [Project Repository](https://gitlab.critias.ca/critias_projects/ms/MS_Mohammed_Raki/b3_teensy_platformio)

b. **Download the Repository as a ZIP File**:
   - Go to the repository page.
   - Click **Code** and select **Download ZIP**.
   - Extract the ZIP file to your desired location.  



# **II. Build the Project to Generate Necessary Libraries**

When using PlatformIO for the first time to flash a Teensy, clicking on the **PlatformIO Build** icon in the bottom toolbar initiates the setup process. During this step, PlatformIO automatically downloads and installs all the required components, including:
   - **Framework-ArduinoTeensy**: Provides the Arduino core for Teensy boards.
   - **Libraries**: Any dependencies defined in the project.
   - **Toolchain**: Compilers and linkers specific to ARM Cortex-M microcontrollers.
   - **Cores**: Drivers and hardware specifications for the Teensy board.

  After the build process, you'll notice changes in the directory structure at:  
   **`C:\Users\<username>\.platformio\`**  
   
   This path is PlatformIO's user directory, where it manages packages and tools. By comparing the folder contents before and after the first build, you'll see the creation of several folders, such as:

   - **`packages`**: Contains the installed frameworks, toolchains, and utilities.
   - **`platforms`**: Contains specific hardware platform files for Teensy.
   - **`libdeps`**: Stores project-specific libraries.

## **1. What Happens During the Build Process**
1. PlatformIO checks for the required components included in the platformIO.ini file.
2. If missing, it downloads them from its repositories.
3. It installs and configures the packages to suit the Teensy platform.
4. Finally, it compiles the source code to generate the firmware binary.

By the end of this process, your environment will be fully set up, and you can inspect the newly created folders in **`.platformio`**. This ensures your system has all the necessary tools to work with Teensy boards.

## **2. Modify Parameters**

To ensure the correct sampling frequency for the audio, and to configure the exact sensors, you need to update specific files and configurations as outlined below.

---

### **a. Update for audio sampling rate `AudioStream.h`**
File Path:  
`C:\Users\<username>\.platformio\packages\framework-arduinoteensy\cores\teensy4\AudioStream.h`

Update the following lines:  
- **Line 54**  
  Replace:  
  ```cpp
  #define AUDIO_BLOCK_SAMPLES 128
  ```  
  With:  
  ```cpp
  #define AUDIO_BLOCK_SAMPLES 48
  ```  

- **Line 58**  
  Replace:  
  ```cpp
  #define AUDIO_SAMPLE_RATE_EXACT 44100.0f
  ```  
  With:  
  ```cpp
  #define AUDIO_SAMPLE_RATE_EXACT 48000.0f
  ```  

---

### **b. Configure PPG Sensor Settings**
Depending on whether you use the **PulseSensor PPG (analog output)** or **MAX30102**, ensure the corresponding settings are adjusted in your code:

#### **If using PulseSensor PPG (Analog Output):**
1. **Comment the initialization for MAX30102 in `main.c`**:
   ```cpp
   // while (!particleSensor.begin()) {
   //   Serial.println("MAX30102 was not found");
   //   delay(1000);
   // }
   // particleSensor.sensorConfiguration(//Arguments);
   ```
   
2. **Modify `PPG.cpp` for sensor configuration:**  
   - Comment this line:
     ```cpp
     int16_t Signal = particleSensor.readLatestSample();
     ```  
   - Uncomment this line:
     ```cpp
     int16_t Signal = analogRead(_PPGpin);
     ```

#### **If using MAX30102:**
1. **Uncomment the initialization for MAX30102 in `main.c`**:
   ```cpp
   while (!particleSensor.begin()) {
     Serial.println("MAX30102 was not found");
     delay(1000);
   }
   particleSensor.sensorConfiguration(//Arguments);
   ```

2. **Modify `PPG.cpp`:**  
   - Uncomment this line:
     ```cpp
     int16_t Signal = particleSensor.readLatestSample();
     ```  
   - Comment this line:
     ```cpp
     int16_t Signal = analogRead(_PPGpin);
     ```

---

These changes ensure compatibility and proper operation of your platform based on the sensor type and sampling frequency requirements.

---

# **III. Flash**
After building the project, you can Flash the Teensy 4.1 by clicking on the **PlatformIO Flash** icon in the bottom toolbar.

---

This setup ensures your development environment is ready for building and flashing Teensy using VS Code and PlatformIO.