CC=g++
CFLAGS= -Wall -Werror -Wextra
LFLAGS=-o

SOURCES=./src/cli.cpp ./src/json.cpp ./src/main.cpp ./src/task.cpp ./src/utils.cpp
OBJ_DIR=object
OBJECTS=$(patsubst ./src/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))
EXECUTABLE=tracker-cli.exe

all: $(SOURCES) $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(LFLAGS) $@ $^

$(OBJ_DIR)/%.o: ./src/%.cpp | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(EXECUTABLE)

run: $(EXECUTABLE)
	./$(EXECUTABLE)\.