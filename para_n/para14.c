/*
MAKE FILES FOR MORE FILES COMPILATION 

make [rule]

in rule{
    build: gcc sdf.c sdfs.c -o program
}

CC = gcc
CFLAGS = -g

build:
	$(CC) main.c source.c -o program











CC = gcc
CFLAGS = -Wall -g          переменные

SOURCES = main.c source.c
OBJS = main.o source.o

TARGET = program

build: $(OBJS) зависит от файла, если не найдет файл то ищет комакнды
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

main.o:
	gcc main.c -c -o main.o
                                 вот и команды
source.o:
	gcc source.c -c 

Но теперь у нас все зависит от слов, сделаем зависимость от расширения для компиляции и линковки


CC = gcc
CFLAGS = -Wall -g

SOURCES = main.c source.c
OBJS = main.o source.o

TARGET = program


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c
	gcc main.c -c -o main.o

source.o: source.c
	gcc source.c -c -o source.o

%.o: %.c

%@ puts target
$^ puts all zavivsimosti
$< puts first zavisimost



CC = gcc
CFLAGS = -Wall -g

SOURCES = main.c source.c
OBJS = main.o source.o

TARGET = program


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@




itog!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
CC = gcc
CFLAGS = -g

SRC_DIR = source
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

TARGET = $(BIN_DIR)/program


all: $(TARGET)


$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@


$(BUILD_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJS) $(TARGET)










С выебонами
CC = gcc
CFLAGS = -g

SRC_DIR = source
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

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
	
*/