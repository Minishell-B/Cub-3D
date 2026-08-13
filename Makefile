# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/27 05:14:16 by bchagas-          #+#    #+#              #
#    Updated: 2026/08/09 17:10:00 by brendos-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = cub3D

MAND_STAMP  = .mandatory
BONUS_STAMP = .bonus

CC          = cc
CFLAGS      = -Wall -Wextra -Werror


SRC_DIR     = src
OBJ_DIR     = objects
OBJ_DIR_B   = objects_bonus
INC_DIR     = include
LIB_DIR     = lib

LIBFT_DIR   = $(LIB_DIR)/libft
MLX_DIR     = $(LIB_DIR)/mlx



LIBFT       = $(LIBFT_DIR)/libft.a
MLX_LIB     = $(MLX_DIR)/libmlx_Linux.a

MLX_FLAGS   = -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -lz

INCLUDES    = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(MLX_DIR)

HEADERS     = $(INC_DIR)/cub3d.h



SRCS = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/init.c \
	$(SRC_DIR)/render.c \
	$(SRC_DIR)/events.c \
	$(SRC_DIR)/clean.c \
	$(SRC_DIR)/textures.c \
	$(SRC_DIR)/raycast/raycast.c \
	$(SRC_DIR)/raycast/dda.c \
	$(SRC_DIR)/raycast/wall.c \
	$(SRC_DIR)/player/movement.c \
	$(SRC_DIR)/player/rotation.c \
	$(SRC_DIR)/parse/parse_scene.c \
	$(SRC_DIR)/parse/parse_texture.c \
	$(SRC_DIR)/parse/parse_color.c \
	$(SRC_DIR)/parse/parse_map.c \
	$(SRC_DIR)/parse/validate_map.c \
	$(SRC_DIR)/parse/player_init.c \
	$(SRC_DIR)/parse/parse_utils.c

SRCS_MAND = $(SRC_DIR)/no_bonus.c


SRCS_BONUS = \
	$(SRC_DIR)/bonus/minimap_bonus.c \
	$(SRC_DIR)/bonus/doors_bonus.c \
	$(SRC_DIR)/bonus/mouse_bonus.c

OBJS   = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o) \
         $(SRCS_MAND:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

OBJS_B = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR_B)/%.o) \
         $(SRCS_BONUS:$(SRC_DIR)/%.c=$(OBJ_DIR_B)/%.o)


GREEN   = \033[0;32m
RED     = \033[0;31m
BLUE    = \033[0;34m
RESET   = \033[0m


all: $(MAND_STAMP)

$(LIBFT):
	@echo "$(BLUE)Compiling Libft...$(RESET)"
	@$(MAKE) -s -C $(LIBFT_DIR)

$(MLX_LIB):
	@echo "$(BLUE)Compiling MiniLibX...$(RESET)"
	@$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1


$(MAND_STAMP): $(LIBFT) $(MLX_LIB) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@rm -f $(BONUS_STAMP)
	@touch $(MAND_STAMP)
	@echo "$(GREEN)✔ $(NAME) compiled successfully!$(RESET)"


bonus: $(BONUS_STAMP)

$(BONUS_STAMP): $(LIBFT) $(MLX_LIB) $(OBJS_B)
	@$(CC) $(CFLAGS) $(OBJS_B) $(LIBFT) $(MLX_FLAGS) -o $(NAME)
	@rm -f $(MAND_STAMP)
	@touch $(BONUS_STAMP)
	@echo "$(GREEN)✔ $(NAME) (bonus) compiled successfully!$(RESET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR_B)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

norm:
	@norminette $(SRC_DIR) $(INC_DIR) $(LIBFT_DIR)

clean:
	@rm -rf $(OBJ_DIR) $(OBJ_DIR_B)
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	@echo "$(RED)Objects removed.$(RESET)"

fclean: clean
	@rm -f $(NAME) $(MAND_STAMP) $(BONUS_STAMP)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	@echo "$(RED)Executable removed.$(RESET)"

re: fclean all

.PHONY: all bonus norm clean fclean re
