# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bchagas- <bchagas-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/27 05:14:16 by bchagas-          #+#    #+#              #
#    Updated: 2026/06/27 05:14:17 by bchagas-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME		= cub3d

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

# **************************************************************************** #
#                                 DIRECTORIES                                  #
# **************************************************************************** #

SRC_DIR		= src
OBJ_DIR		= objects
INC_DIR		= include

LIBFT_DIR	= $(INC_DIR)/libft
MLX_DIR		= $(INC_DIR)/minilibx-linux

# **************************************************************************** #
#                                  LIBRARIES                                   #
# **************************************************************************** #

LIBFT		= $(LIBFT_DIR)/libft.a

MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

INCLUDES	= -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR)

# **************************************************************************** #
#                                   SOURCES                                    #
# **************************************************************************** #

SRCS = \
	$(SRC_DIR)/main.c \
	\
	$(SRC_DIR)/mlx/hooks.c \
	$(SRC_DIR)/mlx/window.c \
	\
	$(SRC_DIR)/parse/parse.c \
	$(SRC_DIR)/parse/parse_map.c \
	$(SRC_DIR)/parse/parse_color.c \
	$(SRC_DIR)/parse/parse_texture.c \
	$(SRC_DIR)/parse/parse_utils.c \
	\
	$(SRC_DIR)/player/movement.c \
	$(SRC_DIR)/player/rotation.c \
	$(SRC_DIR)/player/collision.c \
	\
	$(SRC_DIR)/raycast/raycast.c \
	$(SRC_DIR)/raycast/dda.c \
	$(SRC_DIR)/raycast/wall.c \
	\
	$(SRC_DIR)/render/draw.c \
	$(SRC_DIR)/render/texture.c \
	\
	$(SRC_DIR)/utils/error.c \
	$(SRC_DIR)/utils/free.c \
	$(SRC_DIR)/utils/utils.c
	
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# **************************************************************************** #
#                                    COLORS                                    #
# **************************************************************************** #

GREEN	= \033[0;32m
RED		= \033[0;31m
BLUE	= \033[0;34m
RESET	= \033[0m

# **************************************************************************** #
#                                     RULES                                    #
# **************************************************************************** #

all: $(LIBFT) $(NAME)

$(LIBFT):
	@echo "$(BLUE)Compiling Libft...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✔ $(NAME) compiled successfully!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/cub3d.h
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@echo "$(RED)Objects removed.$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@echo "$(RED)Executable removed.$(RESET)"

re: fclean all

.PHONY: all clean fclean re