# Smartwatch PC Simulator Setup Guide

This guide explains how to install everything needed to run the **LVGL PC simulator** for the smartwatch project.

The simulator allows us to test the UI, menus, watchfaces, gestures, and pure software logic **without needing the physical ESP32-S3 watch hardware**.

---

## Important

You **do not** need to clone LVGL separately.

You **do not** need to clone `lv_port_pc_vscode` separately.

The simulator is already included in this repository inside the folder:

```text
simulator/
```

The only repository you need to clone is the main smartwatch repository.

---

## What You Will Get

After following this guide, you should be able to:

- Build the LVGL simulator on your PC.
- Run a 240x240 simulator window.
- Test the digital watchface.
- Use your mouse as a touch input.
- Modify UI code and instantly rebuild/test it.

The simulator window is square, but the real watch display is round. Therefore, always keep important UI elements inside the central “safe zone”.

---

# 1. Required Software

### Required Extensions

Search for and install:

1. **C/C++**  
   Publisher: Microsoft

2. **CMake Tools**  
   Publisher: Microsoft

### Optional Extension

If you want to prepare for the real ESP32 hardware later:

3. **PlatformIO IDE**  
   Publisher: PlatformIO Labs

You do not need PlatformIO for the PC simulator.

---

## 1.3 Install MSYS2

MSYS2 gives us the GCC compiler, CMake, Make, and SDL2.

Download MSYS2 here:

https://www.msys2.org/

Install it using the default location:

```text
C:\msys64
```

**Do not install it inside OneDrive.**

---

# 2. Configure MSYS2

After installing MSYS2, open the correct terminal.

Important:

Use:

```text
MSYS2 MINGW64
```

Do **not** use plain `MSYS2 MSYS` if you can avoid it.

You can find it in the Windows Start Menu.

---

## 2.1 Update MSYS2

In the **MSYS2 MINGW64** terminal, run:

```bash
pacman -Syu
```

If it asks you to close the terminal, close it, reopen **MSYS2 MINGW64**, and run the command again:

```bash
pacman -Syu
```

Repeat until it says there is nothing left to update.

---

## 2.2 Install Compiler and Simulator Dependencies

Run this command in **MSYS2 MINGW64**:

```bash
pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-make mingw-w64-x86_64-pkg-config mingw-w64-x86_64-sdl2
```

Copy and paste by pressing **Shift + Insert** or **Right Click and paste** in the terminal.

Press `Enter` or `Y` if prompted.

This installs:

- GCC / G++ compiler
- CMake
- Make
- pkg-config
- SDL2

SDL2 is the library that creates the simulator window on your PC.

---

## 3.1 Verify Installation

Close PowerShell completely and open a **new** PowerShell window.

Run these commands:

```powershell
gcc --version
```

```powershell
g++ --version
```

```powershell
cmake --version
```

```powershell
mingw32-make --version
```

```powershell
pkg-config --modversion sdl2
```

All commands should work and print version numbers.

If they do not work, the PATH was not added correctly or VS Code/PowerShell was not restarted.

---

# 4. Enable Git Long Paths

Windows has a default path length limit. This project contains many files, especially inside LVGL and FreeRTOS.

Run this command in PowerShell:

```powershell
git config --global core.longpaths true
```

This prevents errors like:

```text
Filename too long
```

---

# 5. Clone the Smartwatch Repository

## Important: Avoid OneDrive

Do **not** clone the repository inside OneDrive if possible.

OneDrive can cause problems with:

- Git
- CMake
- MSYS2
- Long file paths
- File locking
- Sync conflicts

Use a short path like:

```text
C:\dev\smartwatch
```

or:

```text
C:\projects\smartwatch
```

---

## 5.1 Clone Commands

Open PowerShell and run:

```powershell
mkdir C:\dev
cd C:\dev
```

Then clone the repository:

```powershell
git clone <YOUR_REPOSITORY_URL>
```

Example:

```powershell
git clone https://github.com/your-org/smartwatch.git
```

Then enter the folder:

```powershell
cd smartwatch
```

If the simulator is currently on a branch, switch to that branch:

```powershell
git checkout 18-uiux-setup
```

If the simulator has already been merged into `main`, use:

```powershell
git checkout main
git pull
```

---

# 6. Repository Structure

After cloning, you should see something like this:

```text
smartwatch/
├── simulator/
│   ├── lvgl/
│   ├── FreeRTOS/
│   ├── src/
│   ├── CMakeLists.txt
│   ├── lv_conf.h
│   └── ...
├── docs/
├── pflichtenheft/
├── resources/
├── .gitignore
└── README.md
```

The important folder for UI testing is:

```text
simulator/
```

Inside it:

- `simulator/src/main.c` contains the simulator entry point and current watchface code.
- `simulator/lv_conf.h` contains LVGL configuration.
- `simulator/CMakeLists.txt` controls the simulator build.
- `simulator/lvgl/` contains the LVGL library.
- `simulator/FreeRTOS/` contains FreeRTOS files used by the simulator project.

Do not manually clone LVGL into this folder. It is already there.

---

# 7. Open the Simulator Folder in VS Code

For building and running the simulator, open the simulator folder directly.

In VS Code:

```text
File -> Open Folder...
```

Select:

```text
C:\dev\smartwatch\simulator
```

Do not open only the parent `smartwatch` folder if the CMake build buttons do not appear.

The CMake Tools extension works best when the opened folder contains `CMakeLists.txt`.

---

# 8. Select the CMake Kit

After opening the `simulator` folder, VS Code may ask you to select a kit.

A kit is simply the compiler.

Press:

```text
Ctrl + Shift + P
```

Type:

```text
CMake: Select a Kit
```

Choose something like:

```text
GCC x.x.x - x86_64-w64-mingw32
```

If you do not see a kit, run:

```text
CMake: Scan for Kits
```

Then try selecting again.

---

# 9. Build the Simulator

Look at the bottom status bar in VS Code.

You should see CMake controls.

Click the **Build** button.

It may look like a gear/Zahnrad or say:

```text
Build
```

The first build can take several minutes because LVGL and FreeRTOS are large.

Wait until you see something like:

```text
Build finished with exit code 0
```

Exit code `0` means success.

---

# 10. Run the Simulator

After a successful build, click the **Run** button.

It is usually the Play icon:

```text
▶
```

A window should open.

You should see a 240x240 simulator window with the current digital watchface.

Expected UI:

- Time in the center
- Date below the time
- Battery percentage near the top

The time is currently mocked using your PC clock. Later, this will be replaced by the real RTC/BLE time source.

---

# 11. How to Test UI Changes

The workflow is:

1. Edit code, usually:

```text
simulator/src/main.c
```

2. Save the file.
3. Click **Build**.
4. Click **Run**.

If the simulator window is still open, close it before rebuilding.

On Windows, a running `.exe` file can become locked, which may cause build errors.

---

# 12. Mouse as Touch Input

In the simulator:

- Left click = tap
- Click and drag = swipe
- Mouse movement can simulate touch interaction

This is enough for testing menus, watchfaces, buttons, and basic gestures.

However, real finger behavior, touch latency, and screen curvature must later be tested on the physical watch.

---

# 13. Round Screen Safe Zone

The simulator window is square:

```text
240 x 240
```

The real watch display is round:

```text
240 x 240 round
```

This means the corners of the simulator are not visible on the real watch.

When designing UI:

- Keep important text centered.
- Keep buttons inside the circular safe zone.
- Do not place critical information in the corners.
- Background colors/images may extend into corners.
- Battery/status indicators should be placed carefully, for example top-center.

---

# 14. Common Problems and Fixes

## Problem: CMake Cache Path Error

Error example:

```text
The current CMakeCache.txt directory ... is different than the directory ... where CMakeCache.txt was created.
```

Cause:

The project was moved, or an old `build/` folder was copied from another location.

Fix:

Delete the build folder.

In PowerShell, from inside the `simulator` folder:

```powershell
Remove-Item -Recurse -Force .\build
```

Then in VS Code:

```text
Ctrl + Shift + P
CMake: Delete Cache and Reconfigure
```

Then build again.

---

## Problem: No Build Button Visible

Cause:

You may have opened the wrong folder, or the VS Code status bar is hidden.

Fix 1:

Open the folder:

```text
smartwatch/simulator
```

not just:

```text
smartwatch
```

Fix 2:

Show the status bar:

```text
View -> Appearance -> Status Bar
```

or:

```text
Ctrl + Shift + P
View: Toggle Status Bar
```

Fix 3:

Reload VS Code:

```text
Ctrl + Shift + P
Developer: Reload Window
```

---

## Problem: `cannot open source file "stdlib.h"`

This is usually an IntelliSense issue, not a real compiler issue.

Fix:

```text
Ctrl + Shift + P
C/C++: Select IntelliSense Configuration...
```

Choose:

```text
Use gcc.exe
```

or:

```text
C:\msys64\mingw64\bin\gcc.exe
```

If the project builds successfully, you can ignore remaining red squiggles inside third-party library folders such as `lvgl/`.

---

## Problem: `LV_USE_VECTOR_GRAPHIC requires ...`

Error example:

```text
#error "LV_USE_VECTOR_GRAPHIC requires ..."
```

Fix:

Open:

```text
simulator/lv_conf.h
```

Search for:

```c
LV_USE_VECTOR_GRAPHIC
```

Change it to:

```c
#define LV_USE_VECTOR_GRAPHIC 0
```

Save the file.

Then:

```text
CMake: Delete Cache and Reconfigure
```

Build again.

---

## Problem: SDL2 Not Found

Error example:

```text
Could not find SDL2
```

or:

```text
SDL2_DIR
```

Fix:

Open **MSYS2 MINGW64** and run:

```bash
pacman -S --needed mingw-w64-x86_64-sdl2 mingw-w64-x86_64-pkg-config
```

Make sure this folder is in your PATH:

```text
C:\msys64\mingw64\bin
```

Then restart VS Code.

Then delete the CMake cache and reconfigure:

```text
Ctrl + Shift + P
CMake: Delete Cache and Reconfigure
```

---

## Problem: `Filename too long`

Fix:

Run:

```powershell
git config --global core.longpaths true
```

Also move the project out of OneDrive and into a short path such as:

```text
C:\dev\smartwatch
```

---

## Problem: OneDrive Sync Errors

If Git, CMake, or VS Code behaves strangely, OneDrive may be interfering.

Move the repository to:

```text
C:\dev\smartwatch
```

or:

```text
C:\projects\smartwatch
```

Do not keep the active repository inside OneDrive.

---

## Problem: Build Fails Because exe Is Locked

Close the simulator window before rebuilding.

If necessary, open Task Manager and end:

```text
lv_port_pc_vscode.exe
```

or the simulator executable name.

Then build again.

---

# 15. Git Rules for the Team

## Do Not Commit Build Artifacts

These folders must not be committed:

```text
simulator/build/
simulator/bin/
```

They contain machine-specific compiled files and caches.

Your `.gitignore` should ignore them.

---

## If `build/` or `bin/` Appears in Git Status

Run these commands from the repository root:

```powershell
git rm -r --cached simulator/build
git rm -r --cached simulator/bin
```

Then make sure `.gitignore` contains:

```gitignore
build/
bin/
```

Then commit:

```powershell
git add .gitignore
git commit -m "Remove build artifacts from Git tracking"
git push
```

---

# 16. Normal Development Workflow

For UI/software work:

1. Pull latest changes:

```powershell
git pull
```

2. Open:

```text
smartwatch/simulator
```

3. Build the simulator.
4. Run the simulator.
5. Edit UI code.
6. Rebuild and test.
7. Commit only source changes.
8. Push to your branch.

Example:

```powershell
git add simulator/src/main.c
git commit -m "Update digital watchface layout"
git push
```

---

# 17. What Can Be Tested Without Hardware

Using the simulator, you can test:

- Digital watchface
- Analog watchface
- Menu layout
- Screen transitions
- Swipe/tap navigation
- Dark mode / light mode styling
- Tic-Tac-Toe UI
- Timer UI
- Stopwatch UI
- Alarm UI
- Fitness UI using mocked sensor data
- BLE UI states using mocked connection data

You cannot fully test:

- Real touch latency
- Real battery consumption
- Real BLE connection
- Real IMU step counting
- Real magnetometer compass
- RTC wake-up behavior
- Deep sleep behavior
- Physical case fit
- Real round-screen visibility

Those require the physical watch.

---

# 18. Mocking Hardware Data

Since the hardware may not be available to everyone, UI code should not directly depend on real sensors.

Use mock data structures.

Example:

```c
typedef struct {
    uint16_t steps;
    float distance_km;
    uint16_t active_minutes;
} fitness_data_t;
```

Then create a mock function:

```c
fitness_data_t get_mock_fitness_data(void) {
    fitness_data_t data;
    data.steps = 4821;
    data.distance_km = 3.6;
    data.active_minutes = 42;
    return data;
}
```

Later, the hardware team can replace this with real sensor reads from the QMI8658.

The UI should not care whether the data comes from a mock function or real hardware.

---

# 19. Quick Checklist

Each teammate should be able to say yes to all of these:

- [ ] Git is installed.
- [ ] VS Code is installed.
- [ ] C/C++ extension is installed.
- [ ] CMake Tools extension is installed.
- [ ] MSYS2 is installed in `C:\msys64`.
- [ ] MSYS2 MINGW64 was used to install packages.
- [ ] `mingw-w64-x86_64-toolchain` is installed.
- [ ] `mingw-w64-x86_64-cmake` is installed.
- [ ] `mingw-w64-x86_64-make` is installed.
- [ ] `mingw-w64-x86_64-pkg-config` is installed.
- [ ] `mingw-w64-x86_64-sdl2` is installed.
- [ ] `C:\msys64\mingw64\bin` is in PATH.
- [ ] `git config --global core.longpaths true` was run.
- [ ] Repository is cloned outside OneDrive.
- [ ] `simulator/` folder exists inside the repository.
- [ ] VS Code opened the `simulator/` folder.
- [ ] CMake kit is set to GCC/MinGW.
- [ ] Build finishes with exit code 0.
- [ ] Simulator window opens successfully.

---

# 20. Recommended README Link

Add this to the main `README.md`:

```markdown
## Development Setup

To test the UI without physical hardware, use the included LVGL PC simulator.

Setup guide: [SIMULATOR_SETUP.md](SIMULATOR_SETUP.md)
```

Or, if saved inside `docs/`:

```markdown
## Development Setup

To test the UI without physical hardware, use the included LVGL PC simulator.

Setup guide: [docs/SIMULATOR_SETUP.md](docs/SIMULATOR_SETUP.md)
```