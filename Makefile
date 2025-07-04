CC = cc
CFLAGS = -Wall -Wextra -Werror -g
NAME = cub3d

FT_PRINTF_DIR = lib/ftprintf
FT_PRINTF_ERROR_DIR = lib/ft_printf_error
GNL_DIR = lib/get_next_line
LIBFT_DIR = lib/libft
MLX_DIR = lib/mlx_lib

SRC_DIR = src
OBJ_DIR = obj
INCS = -I includes
MLX_FLAGS = -Lmlx -lmlx -L/usr/X11/lib -lXext -lX11

PARSER_DIR = $(SRC_DIR)/parsing
UTILS_DIR = $(SRC_DIR)/utils

SRC_FILES = cub3d.c
UTILS_FILES = 

SRC = $(addprefix $(SRC_DIR)/, $(SRC_FILES)) \
	   $(addprefix $(UTILS_DIR)/, $(UTILS_FILES))

OBJS = $(addprefix $(OBJ_DIR)/, $(patsubst %.c, %.o, $(subst $(SRC_DIR)/,,$(SRC))))

LIBS = -L$(FT_PRINTF_DIR) -lftprintf \
       -L$(FT_PRINTF_ERROR_DIR) -lftprintferror \
       -L$(GNL_DIR) -lftgnl \
       -L$(LIBFT_DIR) -lft \
	   -L$(MLX_DIR) -lmlx

GREEN = \033[0;92m
BLUE = \033[0;94m
CYAN = \033[0;96m
YELLOW = \033[0;93m

all: $(FT_PRINTF_DIR)/libftprintf.a $(FT_PRINTF_ERROR_DIR)/libftprintferror.a $(GNL_DIR)/libgnl.a $(MLX_DIR)/libmlx.a $(LIBFT_DIR)/libft.a $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) $(CLIBS) -o $(NAME)
	@echo "$(GREEN) Compilation of $(NAME) completed!$(BLUE)"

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

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCS) -c $< -o $@
	@echo "$(CYAN)Compiled: $<$(BLUE)"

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
