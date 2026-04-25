SRCS=src/main.c 
RAYLIB= lib/libraylib.a -lGL -lm -lpthread -ldl -lrt -lX11
INCLUDE= -Iinclude
NAME=steal_da_horse

all:
	gcc $(SRCS) $(INCLUDE) $(RAYLIB) -o $(NAME)

re:
	clean
	all

clean:
	rm $(NAME)
