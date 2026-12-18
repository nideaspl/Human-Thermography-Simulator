# Human Thermography Simulator

**An interactive 3D human-body thermal visualisation built with C++, OpenGL and GLSL.**

This project explores how computer graphics can be used to visualise simulated temperature distributions across a human model. It combines vertex-colour-based heat mapping, real-time shader rendering, interactive camera controls and a dynamic day–night sky.

Originally developed as a Computer Graphics coursework project, the application has since been adapted into a human thermography visualisation experiment.

<p align="center">
  <img src="images/Demo%20of%20Human%20Thermalgraphics.png" alt="Human thermography simulator running under a starry night sky" width="900">
</p>

<p align="center"><em>The human model remains vividly visible against the night sky, with cooler and warmer regions represented by false colours.</em></p>

## Features

- **Interactive thermal visualisation** — increase or decrease simulated body temperature in real time.
- **Vertex-colour heat mapping** — use grayscale weights painted onto the human mesh in Blender to specify relative heat values.
- **Custom GLSL thermal shader** — map normalised heat values to a smooth blue–cyan–green–yellow–red false-colour palette.
- **View-dependent edge enhancement** — accentuate the model silhouette using the angle between surface normals and the viewing direction.
- **Dynamic environment** — preserve the original procedural sky, sunrise, sunset and star rendering, with a full day–night cycle lasting approximately 60 seconds.
- **Two camera modes** — switch between a free-moving camera and an orbit camera for close inspection of the body model.

## From Computer Graphics to Thermography

The original coursework featured a real-time 3D outdoor landscape with dynamic lighting, an animated scene and interactive camera navigation.

<p align="center">
  <img src="images/Orginal%20Coursework%20Screenshot.png" alt="Original computer graphics coursework scene" width="850">
</p>

<p align="center"><em>Original Computer Graphics coursework before the thermography extension.</em></p>

Rather than starting from scratch, I reused the rendering architecture and camera system, replaced the original scene geometry with a human model, and extended the fragment shader to support a thermal visualisation mode.

## Thermal Rendering Pipeline

### 1. Prepare the human mesh in Blender

Relative heat values are painted into the model's grayscale vertex colours. This provides an artist-defined spatial distribution that can be adjusted independently from the rendering code.

<p align="center">
  <img src="images/Using%20Blender%20to%20Draw%20Color%20Weights.png" alt="Painting vertex colour weights on a human model in Blender" width="850">
</p>

<p align="center"><em>Preparing grayscale vertex-colour weights in Blender.</em></p>

The application loads the mesh from `assets/human_gray_scale.obj` using the custom OBJ loader.

### 2. Compute and map simulated heat

The GLSL fragment shader reads the vertex colour's red channel as the original heat value, remaps it into a range controlled by the adjustable base temperature, and applies a view-dependent edge enhancement.

The resulting normalised value is passed to the thermal colour function:

| Relative heat | Visualisation colour |
|---|---|
| Coolest | Blue |
| Cool | Cyan |
| Intermediate | Green |
| Warm | Yellow |
| Hottest | Red |

The colour palette is interpolated smoothly between these ranges.

### 3. Render the model and environment

The human body uses the thermal colour branch of the fragment shader rather than ordinary scene lighting. This makes the model retain its vivid colours even when the environment transitions into darkness.

A separate sky shader renders the changing background. The contrast between the colourful human silhouette and the night sky is a deliberately artistic aspect of the project.

```mermaid
flowchart LR
    A["Blender human mesh<br/>Grayscale vertex colours"] --> B["OBJ loader"]
    B --> C["OpenGL vertex buffer"]
    C --> D["GLSL fragment shader"]
    E["Interactive base temperature"] --> D
    F["Surface normals and camera direction"] --> D
    D --> G["False-colour heat map"]
    H["Procedural sky shader<br/>Day–night cycle"] --> I["Final rendered scene"]
    G --> I
```

## Controls

| Input | Action |
|---|---|
| `1` (hold) | Increase simulated base temperature |
| `2` (hold) | Decrease simulated base temperature |
| `Tab` | Toggle between Model Viewer and Fly-through camera modes |
| `W` / `A` / `S` / `D` | Move in Fly-through mode |
| Arrow keys | Orbit the model or rotate the Fly-through camera |
| Left mouse drag | Rotate the camera or orbit around the model |
| Mouse wheel | Move closer/farther from the model or move along the camera's view direction |
| `Esc` | Exit the application |

The temperature control operates on a normalised parameter in the range 0–1, rather than a calibrated measurement in degrees Celsius.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Application logic and rendering pipeline |
| OpenGL | Real-time 3D graphics |
| GLSL 3.30 | Thermal colour mapping, lighting and sky shaders |
| GLFW | Window management and keyboard/mouse interactions |
| GLAD | OpenGL function loading |
| GLM | Vector and matrix mathematics |
| Blender | Human mesh preparation and vertex-colour painting |
| Visual Studio | Windows development environment |

## Repository Structure

```text
Human-Thermography-Simulator/
├── assets/                  # 3D models and rendering assets
│   └── human_gray_scale.obj # Human mesh with grayscale vertex colours
├── images/                  # Demo and development screenshots
├── external/                # External dependencies
├── cw.cpp                   # Main application and render loop
├── cw.sln                   # Visual Studio solution
├── cw.vcxproj               # Visual Studio project
├── mvp.vert                 # Scene vertex shader
├── col.frag                 # Thermal colour mapping and scene shading
├── sky.vert                 # Sky vertex shader
├── sky.frag                 # Dynamic sky rendering
├── OBJLoader.h              # OBJ model loading
├── FlyThroughCamera.h       # Free-moving camera
├── ModelViewerCamera.h      # Orbit camera
└── README.md
```

*Selected files and directories; not an exhaustive tree.*

## Getting Started

The repository includes a Visual Studio solution for the Windows-based development setup.

1. Clone the repository:

   ```bash
   git clone https://github.com/nideaspl/Human-Thermography-Simulator.git
   cd Human-Thermography-Simulator
   ```

2. Open `cw.sln` in Visual Studio with the Desktop development with C++ workload.
3. Select an x64 configuration and check that the GLFW, GLAD and GLM include/library paths resolve on your machine.
4. Ensure the working directory points to the repository root, so the shaders and assets can be found through their relative paths.
5. Build and run the project. Use `1` and `2` to explore different thermal appearances.

## Scope and Future Work

This is a **computer graphics and thermography-inspired visualisation prototype**, not a clinically calibrated thermal camera or a validated physiological heat-transfer model. The temperature distributions are artist-defined, and the visualisation is intentionally stylised.

Possible future extensions include:

- Importing real thermal-image data or measured temperature distributions.
- Incorporating a quantitative heat-transfer model.
- Adding a temperature legend and region-specific adjustments.
- Extending the system towards interactive biomedical visualisation.

## Author

**Xinyi Chen** — Computer Science and Artificial Intelligence graduate, currently pursuing an MRes in Medical Robotics and Image-Guided Intervention at Imperial College London.

This project is an extension of the author's undergraduate Computer Graphics coursework at the University of Nottingham.
