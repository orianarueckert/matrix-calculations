CC = gcc 
CFLAGS = -Wall -Wextra -std=c99
EXECUTABLE = math_matrix
SRC = math_matrix.c functions.c

$(EXECUTABLE): $(SRC)
	$(CC) $(CLAFGS) -o $@ $^

clean:
	rm -f $(EXECUTABLE)
