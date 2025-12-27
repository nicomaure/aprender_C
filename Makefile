CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude
SRC_DIR = src
OBJ_DIR = build
TARGET = practica

# Find all .cpp files in src/
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
# Define objects based on source files
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
# Add main.o explicitly if main.cpp is in the root (which it is for now, but we might move it)
# The plan said main.cpp stays in root initially or moves to src? 
# "Menú Principal Mejorado [MODIFY] main.cpp" - keeping it in root is fine, but cleaner in src.
# Let's assume we will move main.cpp to src/main.cpp to check the pattern, 
# OR we handle main.cpp separately. 
# Let's keep main.cpp in root for simplicity of access for the user, but for the makefile it's better if everything is structured.
# Let's include root main.cpp in sources if we decide to keep it there.
# FOR NOW: main.cpp is in root.
SRCS_ROOT = main.cpp
OBJS_ROOT = $(OBJ_DIR)/main.o

all: create_dirs $(TARGET)

$(TARGET): $(OBJS) $(OBJS_ROOT)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

create_dirs:
	@mkdir -p $(OBJ_DIR)
	@mkdir -p data

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all clean create_dirs
