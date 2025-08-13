A* Pathfinding Visualizer in C++
This is a simple, interactive application built in C++ and SFML that visualizes the A* (A-star) pathfinding algorithm. Users can place a start node, an end node, and draw obstacles on a grid to see the algorithm find the shortest path in real-time.
Features
Live Visualization: Watch the A* algorithm work! The application visualizes the "open set" (nodes being considered) and the "closed set" (nodes already evaluated) as it searches for the goal.
Interactive Grid: Easily draw and erase obstacles directly on the grid with your mouse.
Dynamic Start/End Points: Set the start and end points anywhere on the grid using simple key presses.
Clear Controls: Simple and intuitive keyboard and mouse controls for a smooth user experience.
Reset and Clear: Instantly reset the search or clear the entire board to start a new simulation.
Controls
Action
Control
Draw Obstacles
Left-Click and Drag
Erase Obstacles
Right-Click and Drag
Set Start Point
Hover mouse and press S
Set End Point
Hover mouse and press E
Run/Reset Search
Spacebar
Clear Everything
C

Prerequisites
Before you can build and run this project, you need to have the following installed on your system:
A C++ Compiler: A modern C++ compiler that supports C++17 (e.g., GCC, Clang, MSVC).
CMake: Version 3.10 or higher.
SFML Library: Version 2.5 or higher. You can download it from the official SFML website.
How to Build and Run
This project uses CMake to manage the build process.
Clone the Repository:
git clone <your-repository-url>
cd <repository-directory>


Configure CMake:
Before running CMake, you may need to edit the CMakeLists.txt file and set the SFML_DIR variable to the path where you installed the SFML library on your machine.
# In CMakeLists.txt, change this line:
set(SFML_DIR "path/to/your/sfml/lib/cmake/SFML") 


Create a Build Directory:
It's standard practice to build the project in a separate directory.
mkdir build
cd build


Run CMake and Compile:
Generate the build files and then compile the project.
# Generate build files
cmake ..

# Compile the project
cmake --build .

On Linux or macOS, you can also just run make after cmake ...
Run the Application:
The executable will be created inside the build directory.
./AStarVisualizer

Note: Make sure the arial.ttf font file is in the same directory as the executable, or the on-screen instructions will not appear.
