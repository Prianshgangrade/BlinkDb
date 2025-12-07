# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2 -I. -I../PartA -I../PartA/StorageEngine
LDFLAGS = -lreadline -lxxhash

# Output binary
BIN = blinkdb_server

# Source files
SRCS = src/main.cpp \
       src/Integration/BlinkDBServer.cpp \
       src/Network/ConnectionPool.cpp \
       src/Network/RespParser.cpp \
       src/Network/TcpServer.cpp \
       ../PartA/src/StorageEngine/BlinkStore.cpp \
       ../PartA/src/StorageEngine/SSTableManager.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Check for required libraries
.PHONY: install_dependencies
install_dependencies:
	@dpkg -s libxxhash-dev &> /dev/null || (echo "libxxhash-dev not found. Installing..."; sudo apt update && sudo apt install -y libxxhash-dev)
	@dpkg -s libreadline-dev &> /dev/null || (echo "libreadline-dev not found. Installing..."; sudo apt update && sudo apt install -y libreadline-dev)

# Build target
$(BIN): $(SRCS)
	$(MAKE) install_dependencies
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# Run the server
run: $(BIN)
	./$(BIN)

# Clean build files
clean:
	rm -f $(BIN) $(OBJS)
