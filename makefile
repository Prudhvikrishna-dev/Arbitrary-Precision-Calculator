
CC = gcc
CFLAGS = -Wall -Wextra

SRC = main.c addition.c subtraction.c multiplication.c division.c create_list.c apc_utils.c 

TARGET = APC.out

$(TARGET): $(SRC) apc.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
