CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = minigit.exe
SRCS   = main.c staging.c commit.c branch.c

all: $(TARGET)

$(TARGET): $(SRCS) minigit.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	"$(CURDIR)/$(TARGET)"

clean:
	-rm -f $(TARGET) || del /Q $(TARGET)

.PHONY: all run clean
