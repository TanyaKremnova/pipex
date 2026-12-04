RED = \033[0;31m
GREEN = \033[1;32m
YELLOW = \033[0;33m
RESET = \033[0m

NAME = pipex
CC = cc
CFLAGS = -Wall -Wextra -Werror -g3
#-fsanitize=address,leak,undefined

HEADERS = -I./include

SRC_DIR = src
OBJ_DIR = obj

SRC = main.c \
	$(SRC_DIR)/ft_pipex.c \
	$(SRC_DIR)/kids.c \
	$(SRC_DIR)/kids_util.c \
	$(SRC_DIR)/get_absolute_path.c \
	$(SRC_DIR)/exiterr.c \
	$(SRC_DIR)/free_arr.c

OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)

LIBFT_PATH = ./libft
LIBFT = $(LIBFT_PATH)/libft.a

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(HEADERS) $(LIBFT) -o $(NAME)
	@echo "$(GREEN)✓ Project $(NAME) created.$(RESET)"

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@ $(HEADERS)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_PATH)

clean:
	@rm -rf $(OBJ_DIR)
	@$(MAKE) clean -C $(LIBFT_PATH)
	@echo "Object files cleaned."

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) fclean -C $(LIBFT_PATH)
	@echo "$(YELLOW)✓ Project $(NAME) and all files cleaned.$(RESET)"

re: fclean all

.PHONY: all clean fclean re