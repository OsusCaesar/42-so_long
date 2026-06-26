# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/06 11:43:17 by jferrand          #+#    #+#              #
#    Updated: 2025/08/06 13:33:08 by jferrand         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# SO_LONG
NAME = so_long
NAME_ARGS = [map_name].ber

# Source files
SRC_DIR = srcs/
SRC_FILES = main.c accessibility.c parsing.c utils.c utils2.c move.c init.c graphics.c graphics2.c
SRC = $(addprefix $(SRC_DIR), $(SRC_FILES))

# Object files
OBJ_DIR = objs/
OBJ := $(addprefix $(OBJ_DIR), $(SRC_FILES:%.c=%.o))

# Includes and libraries
#	Header files
INC_DIR = includes/

#	Libft
LIBFT_DIR = libft/
LIBFT = $(addprefix $(LIBFT_DIR), libft.a)

#	MLX
MLX_DIR = minilibx-linux
MLX_LINK = https://github.com/42paris/minilibx-linux.git
MLX_MAKE = $(MAKE) -s -C $(MLX_DIR) 2>/dev/null

# Compiling setup
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
CPPFLAGS = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR)

# Font styles
DEFAULT = \033[0m
WHITE = \033[1;37m
GREEN = \033[0;92m
YELLOW = \033[0;93m
CYAN = \033[0;96m
UNDERLINE = \033[4m
BOLD = \033[1m

all:
	@echo "$(CYAN)$(BOLD)Welcome to $(NAME)!$(DEFAULT)"
	@echo "$(CYAN)$(BOLD)We are about to compile everything for you, this may take a while.$(DEFAULT)"
	@$(MAKE) --no-print-directory $(NAME)

# Clones MLX git
$(MLX_DIR):
	@echo "$(YELLOW)$(BOLD)Getting MLX library from: $(UNDERLINE)$(MLX_LINK)$(DEFAULT)"
	@git clone -q $(MLX_LINK) $(MLX_DIR)
	@echo "$(GREEN)$(BOLD)MLX cloned to $(MLX_DIR)!$(DEFAULT)"

# Compiles the libft
$(LIBFT):
	@echo "$(YELLOW)$(BOLD)Compiling libft...$(DEFAULT)"
	@$(MAKE) -s -C libft/
	@echo "$(GREEN)$(BOLD)Libft compiled!$(DEFAULT)"

# Compiles mlx and then links
$(NAME): $(LIBFT) $(MLX_DIR) $(OBJ)
	@echo "$(GREEN)$(BOLD)All sources compiled!$(DEFAULT)"
	@echo "$(YELLOW)$(BOLD)Compiling MLX...$(DEFAULT)"
	@$(MLX_MAKE)
	@echo "$(GREEN)$(BOLD)MLX compiled!$(DEFAULT)"
	@echo "$(YELLOW)$(BOLD)Linking $@...$(DEFAULT)"
	@$(CC) $(OBJ) -Llibft -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -o $@
	@echo "$(GREEN)$(BOLD)SUCCESS! You can now use './$@ $(NAME_ARGS)'$(DEFAULT)"

# Compiles the .c files into .o files
$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(OBJ_DIR)
	@echo "$(YELLOW)$(BOLD)Compiling $<...$(DEFAULT)"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(YELLOW)$(BOLD)Erasing objects...$(DEFAULT)"
	@rm -rf $(OBJ_DIR)
	@echo "$(YELLOW)$(BOLD)Cleaning libft...$(DEFAULT)"
	@$(MAKE) -s clean -C libft/
	@echo "$(YELLOW)$(BOLD)Cleaning MLX...$(DEFAULT)"
	@$(MLX_MAKE) clean || true
	@echo "$(GREEN)$(BOLD)Cleaned!$(DEFAULT)"

fclean: clean
	@echo "$(YELLOW)$(BOLD)Erasing $(MLX_DIR)...$(DEFAULT)"
	@rm -rf $(NAME) $(MLX_DIR)
	@echo "$(YELLOW)$(BOLD)Erasing libft.a...$(DEFAULT)"
	@$(MAKE) -s fclean -C libft/
	@echo "$(GREEN)$(BOLD)Everything fully cleaned!$(DEFAULT)"

re: fclean all

.PHONY: all clean fclean re
