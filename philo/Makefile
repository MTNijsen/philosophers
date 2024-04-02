
NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
CFLAGS += -fsanitize=address
#CFLAGS += -fsanitize=thread

LIB = -lpthread

SRC = \
		./src/clean_up.c \
		./src/philo_init.c \
		./src/philo_logic.c \
		./src/philo_utils.c \
		./src/ft_strtoui.c \
		./src/main.c \
		./src/monitor.c

OBJ = $(SRC:.c=.o)

.c.o:
	@$(CC) $(CFLAGS) $< -o $@

$(NAME): $(LIBFT) $(SRC)
		$(CC) $(SRC) $(CFLAGS) $(LIB) -o $(NAME)

all: $(NAME)

clean:
		@rm -rf $(OBJ)

fclean: clean
		@rm -rf $(NAME)

re:	fclean all

.PHONY: all clean fclean re