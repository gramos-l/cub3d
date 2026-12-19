NAME        := cub3D

CC          := cc
CFLAGS      := -Wall -Wextra -Werror -O2
RM          := rm -rf

SRC_DIR     := src
OBJ_DIR     := obj
INC         := -Iincludes

UNAME       := $(shell uname -s)

ifeq ($(UNAME), Darwin)
MLX_DIR     := lib/mlx_macos
MLX_LINK    := -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
OS_SRC      := $(SRC_DIR)/engine/destroy_macos.c
else
MLX_DIR     := lib/mlx_linux
MLX_LINK    := -L$(MLX_DIR) -lmlx -lXext -lX11
OS_SRC      := $(SRC_DIR)/engine/destroy_linux.c
endif

INC         += -I$(MLX_DIR)

SRCS        := $(SRC_DIR)/main.c \
               $(SRC_DIR)/parsing/parse_scene.c \
               $(SRC_DIR)/parsing/parse_file.c \
               $(SRC_DIR)/parsing/parse_elements.c \
               $(SRC_DIR)/parsing/parse_color.c \
               $(SRC_DIR)/parsing/parse_map.c \
               $(SRC_DIR)/parsing/validate_map.c \
               $(SRC_DIR)/engine/init.c \
               $(SRC_DIR)/engine/hooks.c \
               $(SRC_DIR)/engine/move.c \
               $(SRC_DIR)/engine/raycast.c \
               $(SRC_DIR)/engine/render.c \
               $(SRC_DIR)/engine/draw_wall.c \
               $(SRC_DIR)/utils/ft_utils.c \
               $(SRC_DIR)/utils/ft_utils2.c \
               $(SRC_DIR)/utils/ft_utils3.c \
               $(SRC_DIR)/utils/error.c \
               $(OS_SRC)

OBJS        := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS) | mlx
	$(CC) $(CFLAGS) $(OBJS) $(MLX_LINK) -lm -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c includes/cub3d.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

mlx:
	$(MAKE) -C $(MLX_DIR)

clean:
	$(RM) $(OBJ_DIR)
	-$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	$(RM) $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus mlx
