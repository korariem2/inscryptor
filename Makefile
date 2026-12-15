##
## EPITECH PROJECT, 2026
## inscryptor
## File description:
## build, tests and cleanup
##

NAME		=	inscryptor
TEST_NAME	=	unit_tests

CC		=	gcc
CFLAGS		=	-std=c11 -Wall -Wextra -Werror -Iinclude -Ilib/cjson
DEPFLAGS	=	-MMD -MP

SRC_UI_LOGIC	=	src/ui/app.c src/ui/app-input.c src/ui/app-saves.c \
			src/ui/battle-input.c \
			src/ui/deck-input.c src/ui/inventory-input.c \
			src/ui/text-entry.c src/ui/catalog.c src/ui/events-input.c \
			src/ui/stock-input.c src/ui/stock-prompts.c
SRC_LIB		=	$(wildcard src/core/*.c) $(wildcard src/io/*.c) \
			$(SRC_UI_LOGIC)
SRC_CURSES	=	$(filter-out $(SRC_UI_LOGIC), $(wildcard src/ui/*.c))
SRC		=	src/main.c $(SRC_LIB) $(SRC_CURSES)
OBJ		=	$(SRC:.c=.o)
DEP		=	$(OBJ:.o=.d)
TEST_SRC	=	$(wildcard tests/*.c)

CJSON_OBJ	=	lib/cjson/cJSON.o

all:	$(NAME)

%.o:	%.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(NAME):	$(OBJ) $(CJSON_OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CJSON_OBJ) -lncurses

# Vendored code: warnings shown but not turned into errors.
$(CJSON_OBJ):	lib/cjson/cJSON.c lib/cjson/cJSON.h
	$(CC) -std=c11 -Wall -Wextra -c $< -o $@

tests_run:	$(NAME) $(CJSON_OBJ)
	$(CC) $(CFLAGS) -o $(TEST_NAME) $(SRC_LIB) $(TEST_SRC) \
		$(CJSON_OBJ) -lcriterion
	./$(TEST_NAME)
	bash tests/test-git-guard.sh
	bash tests/test-cli.sh

clean:
	rm -f $(OBJ) $(DEP) $(CJSON_OBJ)

fclean:	clean
	rm -f $(NAME) $(TEST_NAME)

re:	fclean all

-include $(DEP)

.PHONY:	all tests_run clean fclean re
