# ================================= COLORS =================================== #
GREEN		= \033[0;92m
BLUE		= \033[0;94m
CYAN		= \033[0;96m
YELLOW		= \033[0;93m

# ================================ COMPILER ================================== #
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g
NAME		= cub3D

# ================================ LIBRARIES ================================= #
FT_PRINTF_DIR		= lib/ftprintf
FT_PRINTF_ERROR_DIR	= lib/ft_printf_error
GNL_DIR				= lib/get_next_line
LIBFT_DIR			= lib/libft
MLX_DIR				= lib/mlx_lib

# ============================== DIRECTORIES =============================== #
SRC_DIR				= src
OBJ_DIR				= obj
PARSING_DIR			= $(SRC_DIR)/parsing
GAME_DIR			= $(SRC_DIR)/game
GAME_INIT_DIR		= $(GAME_DIR)/init
GAME_RENDER_DIR		= $(GAME_DIR)/render
GAME_HOOKS_DIR		= $(GAME_DIR)/hooks
GAME_UTILS_DIR		= $(GAME_DIR)/utils
UTILS_DIR			= $(SRC_DIR)/utils

# =============================== INCLUDES =============================== #
INCS		= -I includes -I $(MLX_DIR)
MLX_FLAGS	= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

# =============================== LIBRARIES =============================== #
LIBS		= -L$(FT_PRINTF_DIR) -lftprintf \
			  -L$(FT_PRINTF_ERROR_DIR) -lftprintferror \
			  -L$(GNL_DIR) -lftgnl \
			  -L$(LIBFT_DIR) -lft \
			  -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

# ================================= SOURCE FILES ============================= #
SRC_FILES			= cub3d.c

PARSING_FILES		= parsing.c \
					  parse_maps.c \
					  parse_params.c \
					  parsing_utils.c \
					  parse_check_maps.c \
					  parse_closed_maps.c \
					  parse_closed_maps2.c \
					  parse_init_player.c

GAME_INIT_FILES		= init_mlx.c \
					  init_game.c 

GAME_RENDER_FILES	= render.c \
					  draw_map.c \
					  draw_map2.c \
					  draw_utils.c \
					  movement.c \
					  raycasting.c \
					  raycasting_3d.c \
					  raycasting_3d_utils.c \
					  draw_3d.c \
					  draw_3d_utils.c

GAME_HOOKS_FILES	= hooks.c

GAME_UTILS_FILES	= exit.c

UTILS_FILES			=

# ================================= FILE PATHS =============================== #
SRC					= $(addprefix $(SRC_DIR)/, $(SRC_FILES)) \
					  $(addprefix $(PARSING_DIR)/, $(PARSING_FILES)) \
					  $(addprefix $(GAME_INIT_DIR)/, $(GAME_INIT_FILES)) \
					  $(addprefix $(GAME_RENDER_DIR)/, $(GAME_RENDER_FILES)) \
					  $(addprefix $(GAME_HOOKS_DIR)/, $(GAME_HOOKS_FILES)) \
					  $(addprefix $(GAME_UTILS_DIR)/, $(GAME_UTILS_FILES)) \
					  $(addprefix $(GAME_DIR)/, $(GAME_FILES)) \
					  $(addprefix $(UTILS_DIR)/, $(UTILS_FILES))

OBJS				= $(addprefix $(OBJ_DIR)/, $(patsubst %.c, %.o, $(subst $(SRC_DIR)/,,$(SRC))))

# ================================== RULES =================================== #

all: $(FT_PRINTF_DIR)/libftprintf.a $(FT_PRINTF_ERROR_DIR)/libftprintferror.a $(GNL_DIR)/libgnl.a $(MLX_DIR)/libmlx.a $(LIBFT_DIR)/libft.a $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)
	@echo "$(GREEN) Compilation of $(NAME) completed!$(BLUE)"

# ============================== OBJECT FILES =============================== #
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCS) -c $< -o $@
	@echo "$(CYAN)Compiled: $<$(BLUE)"

# ============================= LIBRARY RULES ============================== #
$(FT_PRINTF_DIR)/libftprintf.a:
	@make -C $(FT_PRINTF_DIR) --no-print-directory

$(FT_PRINTF_ERROR_DIR)/libftprintferror.a:
	@make -C $(FT_PRINTF_ERROR_DIR) --no-print-directory

$(GNL_DIR)/libgnl.a:
	@make -C $(GNL_DIR) --no-print-directory

$(LIBFT_DIR)/libft.a:
	@make -C $(LIBFT_DIR) --no-print-directory

$(MLX_DIR)/libmlx.a:
	@make -C $(MLX_DIR) --no-print-directory

# ============================== CLEAN RULES =============================== #
clean:
	@rm -rf $(OBJ_DIR)
	@make -C $(FT_PRINTF_DIR) clean --no-print-directory
	@make -C $(FT_PRINTF_ERROR_DIR) clean --no-print-directory
	@make -C $(GNL_DIR) clean --no-print-directory
	@make -C $(LIBFT_DIR) clean --no-print-directory
	@make -C $(MLX_DIR) clean --no-print-directory
	@echo "$(YELLOW)Cleaned object files.$(BLUE)"

fclean: clean
	@rm -f $(NAME)
	@make -C $(FT_PRINTF_DIR) fclean --no-print-directory
	@make -C $(FT_PRINTF_ERROR_DIR) fclean --no-print-directory
	@make -C $(GNL_DIR) fclean --no-print-directory
	@make -C $(LIBFT_DIR) fclean --no-print-directory
	@make -C $(MLX_DIR) fclean --no-print-directory
	@echo "$(YELLOW)Removed $(NAME) and compiled files.$(BLUE)"

re: fclean all

.PHONY: all clean fclean re
