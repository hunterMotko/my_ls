NAME = my_ls
CC = gcc
CFLAGS = -Wall -Wextra -Werror
DBUG_FLAGS = -g3 -fsanitize=address
SRCS = main.c list.c utils.c
HEADS = list.h utils.h

.PHONY: build debug fclean

build: $(SRCS) $(HEADS)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

debug:
	$(CC) $(CFLAGS) $(DBUG_FLAGS) $(SRCS) -o $(NAME)

fclean:
	rm -f $(NAME)

