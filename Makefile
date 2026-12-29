CC = cc
RM = rm -rf

SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

CFLAGS = -Wall -Wextra -Werror -isystem $(INC_DIR)
RAYFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC_FILES = draw.c \
			init.c \
			get_rect.c \
			update.c \
			pond_collision.c \
			menu.c \
			keys.c \
			wake.c

SRC = main.c $(addprefix $(SRC_DIR)/,$(SRC_FILES))
OBJS = $(SRC:%.c=$(OBJ_DIR)/%.o)
HEADER = $(INC_DIR)/include.h $(INC_DIR)/gui_menu.h $(INC_DIR)/keys.h

NAME = Fishmous

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(OBJS) -o $(NAME) $(RAYFLAGS)
	@printf "\033[32m✅ $(NAME) compilé avec succès !\033[0m\n"

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "\033[31m🧹 Objets supprimés\033[0m\n"
	@$(RM) $(OBJ_DIR)

fclean: clean
	@$(RM) $(NAME)
	@printf "\033[31m🗑️  ./$(NAME) supprimé\033[0m\n"

re: fclean all

.PHONY: all clean fclean re