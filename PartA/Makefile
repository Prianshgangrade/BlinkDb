# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -I. -Isrc/StorageEngine -Isrc/REPL  # Include header directories
LDFLAGS = -lreadline -lxxhash  # ✅ Link xxHash

# Directories
SRC_DIR = src
OBJ_DIR = build
BIN = blinkdb

# Check for required libraries	
.PHONY: install_dependencies
install_dependencies:
	@dpkg -s libxxhash-dev &> /dev/null || (echo "libxxhash-dev not found. Installing..."; sudo apt update && sudo apt install -y libxxhash-dev)
	@dpkg -s libreadline-dev &> /dev/null || (echo "libreadline-dev not found. Installing..."; sudo apt update && sudo apt install -y libreadline-dev)

# Find all source files
SRCS = $(wildcard $(SRC_DIR)/StorageEngine/*.cpp) $(wildcard $(SRC_DIR)/REPL/*.cpp) $(SRC_DIR)/main.cpp
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

# Ensure build directories exist
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)/StorageEngine $(OBJ_DIR)/REPL
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure subdirectories are created
$(OBJ_DIR)/StorageEngine:
	mkdir -p $(OBJ_DIR)/StorageEngine

$(OBJ_DIR)/REPL:
	mkdir -p $(OBJ_DIR)/REPL

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Link everything into the final executable
$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)  # ✅ Linking xxHash

# Run the program
run: install_dependencies $(BIN)
	./$(BIN)

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(BIN)
