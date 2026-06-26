SRC = $(addprefix ft_, $(addsuffix .c, isalpha isdigit isalnum isascii isprint strlen memset bzero memcpy memmove strlcpy strlcat toupper tolower strchr strrchr strncmp memchr memcmp strnstr atoi calloc strdup substr strjoin strtrim split itoa putchar_fd putendl_fd putnbr_fd putstr_fd striteri strmapi))

OBJS := $(SRC:%.c=%.o)

BONUS_SRC = $(addsuffix _bonus.c, ft_lstnew ft_lstadd_back ft_lstadd_front ft_lstclear ft_lstdelone ft_lstiter ft_lstlast ft_lstmap ft_lstsize get_next_line)

BONUS_OBJS := $(BONUS_SRC:%.c=%.o)

NAME = libft.a

CC = cc

CFLAGS = -Wall -Wextra -Werror -fPIE

OBJS_ALL = $(OBJS) $(BONUS_OBJS)

all: $(NAME)

$(NAME): $(OBJS_ALL)
	ar rcs $(NAME) $(OBJS_ALL)

%.o: %.c
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	rm -f $(OBJS_ALL)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
