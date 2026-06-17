CC = gcc
SRC = main.c mat.c
TARGET = main
FLAGS = -Wall -Wextra -fsanitize=address

al:
	$(CC) $(SRC) -o $(TARGET) $(FLAGS) 
run:
	./$(TARGET)
