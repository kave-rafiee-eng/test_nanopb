# Compiler
CC = gcc

# Flags
CFLAGS = -Wall -std=c11 -IC:/Users/kave240ad/Desktop/test_nanopb

# Source files
SRCS = main.c pb_common.c pb_encode.c pb_decode.c simple.pb.c

# Output executable
TARGET = pb.exe

# Build rule
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

# Clean rule
clean:
	del $(TARGET)