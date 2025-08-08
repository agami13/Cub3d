# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ybouaoud <ybouaoud@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/16 11:43:16 by amouhand          #+#    #+#              #
#    Updated: 2025/05/01 15:48:43 by ybouaoud         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


SRC = src/main.c utils/init.c src/parsing.c utils/further_split.c utils/utils.c\
		src/validating_map.c utils/clean.c utils/user_input.c src/raycast.c src/raycast_utils.c \
		src/texture_utils.c src/draw_map.c src/movement_utils.c  utils/parsing_utils.c \
		utils/parsing_utils2.c utils/parsing_utils3.c utils/parsing_utils4.c  utils/clean2.c \
		src/more_utils.c \

NAME = cub3D

LIBFT = libft/libft.a

OBJ = $(SRC:.c=.o)

CC = cc

CFLAGS = -Wall -Wextra -Werror -g -O3

MLX = -Lminilibx-linux -lmlx_Linux -lX11 -lXext

MATH = -lm

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) $(MATH) -o $(NAME)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(LIBFT):
	@make -s -C libft/

clean:
	@make -s -C libft clean
	@rm -rf $(OBJ)

fclean: clean
	@make -s -C libft fclean
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re

.SECONDARY: $(OBJ)