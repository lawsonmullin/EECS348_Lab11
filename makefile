CC = g++
CFLAGS = -Wall -Wextra -std=c++17

all: Lab11

Lab11: Lab11.cpp
	$(CC) $(CFLAGS) Lab11.cpp -o Lab11

clean:
	rm -f Lab11
