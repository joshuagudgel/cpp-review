# C++ Remote Development Environment

This project is configured to run inside a **Docker Dev Container** using **CMake** for build automation. This ensures environment consistency across different workstations.

## Prerequisites
* [Docker Desktop](https://www.docker.com/products/docker-desktop/)
* [VS Code](https://code.visualstudio.com/)
* [Dev Containers Extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)

## Getting Started

### 1. Launch the Container
1. Open this folder in VS Code.
2. When prompted with "Reopen in Container," click **Reopen**.
3. If no prompt appears, press `Ctrl+Shift+P` (or `Cmd+Shift+P`) and select **Dev Containers: Reopen in Container**.

### 2. Configure the Build
Once the container is running:
1. Open the **CMake Tools** tab on the left sidebar (or click "No Kit Selected" in the bottom status bar).
2. Select your compiler (e.g., `GCC 11.x` or `Clang 14.x`).
3. The extension will automatically run the configuration step.

### 3. Build and Run
* **To Build:** Press `F7` or click **Build** in the status bar.
* **To Run:** Press `Shift+F5` or click the **Play** icon in the status bar.
* **To Debug:** Press `F5` to start a debugging session with GDB.

## Manual Command Line Build
If you prefer using the terminal inside the container:

```bash
# Generate build files
cmake -S . -B build -G Ninja

# Compile
cmake --build build

# Execute
./build/bin/hello-world
```

## 4. Execution Steps (Detailed Breakdown)

### Step 1: Environment Activation
When you open the project, VS Code detects the `.devcontainer` folder. By "Reopening in Container," VS Code mounts your local source code into the Linux environment defined in your `Dockerfile`. This ensures that `hello-world.cpp` is compiled using the specific version of GCC/Clang installed in the container, not your host machine's compiler.

### Step 2: The CMake Configuration
When CMake runs, it reads the `CMakeLists.txt` files.
* **The Root File:** Sets the C++ standard (C++20) and defines the output directory for binaries.
* **The Src File:** Tells the compiler to take `hello-world.cpp` and create an executable named `HelloWorld`.

### Step 3: Compiling and Running
1.  **Build:** Behind the scenes, `ninja` (the build tool installed in your Dockerfile) coordinates the compilation. It only recompiles files that have changed, which is essential for scaling to large systems.
2.  **Output:** The binary is placed in `build/bin/`.
3.  **Run:** The VS Code "Play" button simply executes that binary and pipes the output "Hello, World! Remote environment is active." to your integrated terminal.

### Step 4: Debugging (Optional but Recommended)
Because the `devcontainer.json` includes the C++ Extension Pack, you can set a breakpoint by clicking to the left of the line numbers in `hello-world.cpp`. Pressing `F5` will launch the debugger, allowing you to inspect variables and step through code directly within the container.