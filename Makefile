# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/27 05:14:16 by bchagas-          #+#    #+#              #
#    Updated: 2026/07/11 14:15:07 by brendos-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME        = cub3D

CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# **************************************************************************** #
#                                 DIRECTORIES                                  #
# **************************************************************************** #

SRC_DIR     = src
OBJ_DIR     = objects
INC_DIR     = include
LIB_DIR     = lib

# Ajustado para apontar para a pasta lib/
LIBFT_DIR   = $(LIB_DIR)/libft
MLX_DIR     = $(LIB_DIR)/mlx

# **************************************************************************** #
#                                  LIBRARIES                                   #
# **************************************************************************** #

LIBFT       = $(LIBFT_DIR)/libft.a

MLX_FLAGS   = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

INCLUDES    = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR)

# **************************************************************************** #
#                                   SOURCES                                    #
# **************************************************************************** #

SRCS = \
    $(SRC_DIR)/main.c \
    $(SRC_DIR)/init.c \
    $(SRC_DIR)/render.c \
    $(SRC_DIR)/events.c \
    $(SRC_DIR)/mock.c
    
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# **************************************************************************** #
#                                    COLORS                                    #
# **************************************************************************** #

GREEN   = \033[0;32m
RED     = \033[0;31m
BLUE    = \033[0;34m
RESET   = \033[0m

# **************************************************************************** #
#                                     RULES                                    #
# **************************************************************************** #

all: $(LIBFT) mlx $(NAME)

# Regra para compilar a libft
$(LIBFT):
	@echo "$(BLUE)Compiling Libft...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR)

# Regra para compilar a minilibX (caso não esteja compilada)
mlx:
	@echo "$(BLUE)Compiling MiniLibX...$(RESET)"
	@$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1

# Regra principal do executável
$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✔ $(NAME) compiled successfully!$(RESET)"

# Como gerar os objetos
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

.PHONY: all clean fclean re mlx