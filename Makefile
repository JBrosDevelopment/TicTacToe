CC = gcc
TARGET = TicTacToe
SRC = main.c

all: $(TARGET)

run: $(TARGET)
	.\$(TARGET)

$(TARGET): $(SRC)
	$(CC) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
