CXX = g++
CXXFLAGS = -std=c++11 -Wall

INCLUDES = -I./extern/glm-0.9.5.1 \
           -I./extern/freeglut-2.8.1/include \
           -I./extern/glew-1.10.0/include \
		   -I./extern/SOIL/src \
		   -I./src

LIBS = -framework OpenGL -framework GLUT 

# Source and target
SOURCES = src/TargetShooting.cpp src/CubeMesh.cpp src/QuadMesh.cpp src/BoothModel.cpp src/DuckModel.cpp src/GunModel.cpp src/Bullet.cpp src/WaterModel.cpp src/ScoreDisplay.cpp src/TextureLoader.cpp src/ShaderUtils.cpp extern/glew-1.10.0/src/glew.c
TARGET = main

# Default build
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) $(LIBS) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

