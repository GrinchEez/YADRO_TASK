CC = gcc

CFLAGS = -std=c99 -Wall -Wextra -Werror -Iinc

SRC = src/main.c \
      src/rgbw_driver.c \
      src/i2c_mock.c

TARGET = rgbw_driver

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)