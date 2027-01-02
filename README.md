# Echo Game Engine

A simple OpenGL game engine built with C++, GLFW, GLAD, GLM, ImGui, and Assimp.

## Features

- 3D rendering with OpenGL
- Camera system with WASD movement and mouse look
- Texture loading support
- 3D model loading via Assimp (OBJ, FBX, GLTF, and more)
- ImGui debug overlay (toggle with F1)
- Mesh and GameObject system
- Scene management

## Prerequisites

### Windows
- **CMake** 3.15 or higher
  - Download: https://cmake.org/download/
- **Visual Studio 2022** (with C++ Desktop Development)
  - Download: https://visualstudio.microsoft.com/downloads/
  - During installation, select "Desktop development with C++"

## Dependencies

All dependencies are included in the repository under `external/`:
- **GLAD** - OpenGL loader
- **GLFW** - Windowing and input handling
- **GLM** - Mathematics library for graphics
- **ImGui** - Immediate mode GUI library
- **stb** - Image loading (stb_image)
- **Assimp** - 3D model importing (pre-built, v6.0.6)

## Quick Start

### Clone the Repository

```bash
git clone https://github.com/PokerFacem8/echo_game_engine.git
cd echo_game_engine/EchoEngine
```

### Build the Project

**Windows (Visual Studio):**
```bash
cmake -S . -B build
cmake --build build --config Debug
```

### Run the Application

**Windows:**
```bash
.\build\bin\Debug\EchoEngine.exe
```

## Controls

- **W/A/S/D** - Move camera forward/left/backward/right
- **Mouse** - Look around (first-person camera)
- **F1** - Toggle ImGui debug overlay
- **ESC** - Exit application

## Project Structure

```
echo_game_engine/
├── EchoEngine/
│   ├── CMakeLists.txt              # Build configuration
│   ├── src/
│   │   ├── main.cpp                # Entry point
│   │   ├── assets/                 # Textures
│   │   │   ├── container.jpg
│   │   │   └── awesomeface.png
│   │   └── renderer/
│   │       ├── core/               # Core engine systems
│   │       │   ├── window.cpp/h    # Window, input, ImGui lifecycle
│   │       │   └── camera.h        # First-person camera
│   │       ├── shaders/            # Shader source and GLSL files
│   │       │   ├── shader.cpp/h
│   │       │   ├── vertexShader.txt
│   │       │   └── fragmentShader.txt
│   │       ├── mesh.cpp/h          # Mesh geometry
│   │       ├── texture.cpp/h       # Texture loading
│   │       ├── renderer.cpp/h      # Rendering pipeline
│   │       ├── scene.h             # Scene container
│   │       └── game_object.h       # GameObject definition
│   ├── external/                   # Third-party libraries
│   │   ├── glad/                   # OpenGL loader
│   │   ├── glfw/                   # Window library
│   │   ├── glm/                    # Math library
│   │   ├── imgui/                  # GUI library
│   │   ├── stb/                    # stb_image
│   │   └── assimp/                 # 3D model importer (pre-built)
│   │       ├── include/assimp/     # Public headers
│   │       └── lib/                # libassimp.a
│   └── build/                      # Build output (generated)
├── .vscode/                        # VS Code configuration
└── README.md
```

## Building from Source

### Requirements

- C++17 compatible compiler
- CMake 3.15+
- OpenGL 3.3+ support

### Build Configuration

- **Debug build:** `cmake --build build --config Debug`
- **Release build:** `cmake --build build --config Release`

## License

See [LICENSE](LICENSE) file for details.

## Credits

Built with:
- [GLFW](https://www.glfw.org/) - Window management
- [GLAD](https://glad.dav1d.de/) - OpenGL loading
- [GLM](https://github.com/g-truc/glm) - Mathematics
- [ImGui](https://github.com/ocornut/imgui) - GUI system
- [stb_image](https://github.com/nothings/stb) - Image loading
- [Assimp](https://github.com/assimp/assimp) - 3D model importing
