CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -I/usr/local/include

# All your source files
SRC     = game.c logic.c ui.c
OBJ     = $(SRC:.c=.o)

# Libraries needed for raylib on Linux
LIBS    = -L/usr/local/lib -lraylib -lm -lpthread -ldl -lrt -lX11

TARGET  = game

all: $(TARGET)
	@rm -f *.o

$(TARGET): $(OBJ)
	@$(CC) $(OBJ) -o $(TARGET) $(LIBS)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ) $(TARGET)
