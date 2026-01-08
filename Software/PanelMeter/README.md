# Panel Meter Firmware

This project contains the firmware for the Panel Meter device, based on the Microchip PIC32CK1025GC01100 microcontroller and the Harmony 3 framework.

## Prerequisites

Before working with this project in Visual Studio Code, ensure you have the following installed:

1.  **Visual Studio Code**: The recommended code editor.
2.  **VS Code Extensions**:
    *   [C/C++ Extension Pack](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools-extension-pack) (from Microsoft)
    *   [CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) (from Microsoft)
3.  **Microchip XC32 Compiler**: The compiler for PIC32 microcontrollers. Ensure it is installed and that the `bin` directory is in your system's `PATH`.
4.  **Ninja Build System**: A fast build system used by the project. Download it and ensure it's in your system's `PATH`.
5.  **CMake**: The build system generator. Download it and ensure it's in your system's `PATH`.

## Working with VS Code

### 1. Open the Project

Open the `Software/PanelMeter` directory in Visual Studio Code.

```
code C:/work2/asdaq_git/PanelMetermplab/PanalMeter_VS/Software/PanelMeter
```

### 2. Configure the Project

1.  When you open the folder, the **CMake Tools** extension will automatically start configuring the project.
2.  You will be prompted to select a "kit". Choose the appropriate XC32 compiler toolchain.
3.  The extension will detect the `CMakeLists.txt` and the presets defined in `cmake/PanelMeter/default/CMakePresets.json`.
4.  Select the `default` preset when prompted.
5.  If configuration does not start automatically, you can run the `CMake: Configure` command from the command palette (`Ctrl+Shift+P`).

### 3. Build the Project

Once the project is configured successfully, you can build it by:

*   Pressing **F7**.
*   Clicking the **Build** button in the VS Code status bar.
*   Running the `CMake: Build` command from the command palette.

The build output will be located in the `_build/PanelMeter/default` directory, and the final artifacts (ELF and HEX files) will be placed in the `out/PanelMeter` directory.

### 4. Debugging (Hardware Required)

Hardware debugging allows you to step through the code on the target device.

1.  **Hardware Connection**: Connect a Microchip hardware debugger (e.g., PICkit 4, ICD 5) to your PC and the target board.
2.  **Create `launch.json`**:
    *   Go to the "Run and Debug" view in VS Code (Ctrl+Shift+D).
    *   Click "create a launch.json file".
    *   Select the "C++ (GDB)" debugger.
    *   Replace the contents of the generated `launch.json` with the following template. You will need to adjust the `gdbPath` and `gdbTarget` to match your setup.

    ```json
    {
        "version": "0.2.0",
        "configurations": [
            {
                "name": "Debug PanelMeter (Hardware)",
                "type": "cppdbg",
                "request": "launch",
                "program": "${workspaceFolder}/out/PanelMeter/default.elf",
                "cwd": "${workspaceFolder}",
                "stopAtEntry": true,
                "MIMode": "gdb",
                "miDebuggerPath": "C:/path/to/your/xc32-gdb.exe", // <-- UPDATE THIS PATH
                "miDebuggerServerAddress": "localhost:3333", // Or the port your debug server uses
                "preLaunchTask": "CMake: build"
            }
        ]
    }
    ```

3.  **Start the Debug Server**: You need to start a GDB server that connects to your hardware debugger. This is typically done using Microchip's `mdb.exe` command-line tool. The exact command depends on your debugger and device.

4.  **Start Debugging**:
    *   Once the GDB server is running, go to the "Run and Debug" view.
    *   Select the "Debug PanelMeter (Hardware)" configuration from the dropdown.
    *   Press **F5** to start debugging.

## Project Structure

| Path                          | Purpose                                            |
|-------------------------------|----------------------------------------------------|
| _build                        | The CMake build output directory.                  |
| cmake                         | Generated CMake files.                             |
| MCC_Panel/src                 | Application source code.                           |
| MCC_Panel/src/config/default  | Harmony 3 configuration for the default build.     |
| .vscode                       | VS Code workspace settings.                        |
| .vscode/PanelMeter.mplab.json | The MPLAB X project file.                          |
| out                           | Final build artifacts (ELF, HEX files).            |