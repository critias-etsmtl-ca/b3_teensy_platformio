# **Setting Up the Environment**

Follow these steps to configure VS Code with PlatformIO for flashing the Teensy 4.1:

---

## **1. Install VS Code**
   Download and install VS Code:  
   [Download VS Code](https://code.visualstudio.com/docs/setup/windows)


---

### **2. Install PlatformIO**
   Install the PlatformIO extension in VS Code:  
   [Install PlatformIO](https://platformio.org/install/ide?install=vscode)

---

### **3. Install Git**  
This step is necessary only if you plan to use **GitLab** for this project.

1. **Download and Install Git**:  
   [Download Git](https://git-scm.com/downloads/win)
2. Follow the installation wizard and select the **default settings**.

---

### **4. Download the Project**

#### **A. Using GitLab**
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

#### **B. Without GitLab**
a. **Access the Project Repository**:  
   [Project Repository](https://gitlab.critias.ca/critias_projects/ms/MS_Mohammed_Raki/b3_teensy_platformio)

b. **Download the Repository as a ZIP File**:
   - Go to the repository page.
   - Click **Code** and select **Download ZIP**.
   - Extract the ZIP file to your desired location.  


# **Overview of the Software Architecture of VS Code and PlatformIO**

---

## **I. VS Code Architecture**

Visual Studio Code (VS Code) features a modular architecture that promotes extensibility and efficient coding for various programming languages. Its structure is divided into the following key components:

---

### **1. Core Executable Files**

These files are fundamental for running VS Code and include binaries, libraries, and localization resources.

#### **File Locations**
- **User Setup:**  
  `C:\Users\<username>\AppData\Local\Programs\Microsoft VS Code\`  
  *(Used for single-user installations.)*

- **System Setup:**  
  `C:\Program Files\Microsoft VS Code\`  
  *(Used for installations available to all system users.)*

#### **Important Files**
- **`Code.exe`**: The main executable for launching VS Code.  
- **Dynamic Link Libraries (DLLs):** Support various VS Code functionalities.  
- **Localization Files:** Provide support for multiple languages.

---

### **2. User Data and Configurations**

This folder contains user-specific settings, extensions, and cached data for customization and performance optimization.

#### **File Location**  
`C:\Users\<username>\AppData\Roaming\Code\`

#### **Key Subfolders**
- **User:** Contains personal configurations:
  - `settings.json`: Stores global settings like themes and editor behavior.
  - `keybindings.json`: Customizes keyboard shortcuts.
  - `snippets`: Houses user-defined code snippets for faster coding.
  
- **CachedData, CachedExtensionVSIXs, CachedProfilesData:**  
  Temporary files to improve performance and manage extensions or profiles.

- **Code Cache:**  
  Speeds up application startup by caching components.

---

### **3. Extensions**

Extensions enhance VS Code by providing support for new languages, tools, and features.

#### **File Location**  
`C:\Users\<username>\.vscode\extensions\`

---

## **II. PlatformIO Architecture**

PlatformIO is an integrated development environment (IDE) for embedded systems, often used as a VS Code extension. Its architecture includes the following components:

---

### **1. VS Code Extension Files**  
- Stored in the VS Code extensions folder:  
  `C:\Users\<username>\.vscode\extensions\platformio.platformio-ide-<version>\`

---

### **2. Core PlatformIO Files and Tools**  
- Stored in the PlatformIO user directory:  
  `C:\Users\<username>\.platformio\`

#### **Contents:**
- **Packages:** Includes toolchains, compilers, and debugging tools.  
- **Frameworks:** Libraries and APIs for various platforms.  
- **Project Data:** Configuration files for managing projects.

---

# **Build the Project to Generate Necessary Libraries**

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

### **What Happens During the Build Process**
1. PlatformIO checks for the required components included in the platformIO.ini file.
2. If missing, it downloads them from its repositories.
3. It installs and configures the packages to suit the Teensy platform.
4. Finally, it compiles the source code to generate the firmware binary.

By the end of this process, your environment will be fully set up, and you can inspect the newly created folders in **`.platformio`**. This ensures your system has all the necessary tools to work with Teensy boards.

### **Modify Parameters**

To ensure the correct sampling frequency for the audio, and to configure the exact sensors, you need to update specific files and configurations as outlined below.

---

#### **1. Update for audio sampling rate `AudioStream.h`**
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

#### **2. Configure PPG Sensor Settings**
Depending on whether you use the **PulseSensor PPG (analog output)** or **MAX30102**, ensure the corresponding settings are adjusted in your code:

##### **If using PulseSensor PPG (Analog Output):**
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

##### **If using MAX30102:**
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

# **Flash**
After building the project, you can Flash the Teensy 4.1 by clicking on the **PlatformIO Flash** icon in the bottom toolbar.

---

This setup ensures your development environment is ready for building and flashing Teensy using VS Code and PlatformIO.