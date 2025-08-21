CC = gcc
CFLAGS = -g

SRC_DIR = c
INC_DIR = h
BUILD_DIR = o
BIN_DIR = .

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

TARGET = $(BIN_DIR)/program


all: $(TARGET)


$(TARGET): $(OBJS) | $(BIN_DIR)
	@echo "Building $@..."
	@$(CC) $(CFLAGS) $^ -o $@


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@


$(BUILD_DIR) $(BIN_DIR):
	@mkdir -p $@

clean:
	@echo "Cleaning..."
	@rm -rf $(OBJS) $(TARGET) $(BUILD_DIR) $(BIN_DIR)
valgrind:
	valgrind --leak-check=full --show-leak-kinds=all $(TARGET)
