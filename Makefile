NAME = fractol
COMP = cc
FLAG = -Wall -Wextra -Werror -I ./

MLX_DIR = /home/imirzaev/CommonCore/fractol/minilibx-linux
MLX_LIB = -L$(MLX_DIR) -lmlx -L/usr/lib -lXext -lX11

FILES = fractol.c \
	fractol_utils.c \
	handlers.c \
	img.c \
	init.c \
	math.c \

OBJ = ${FILES:.c=.o}

all: ${NAME}

${NAME}: ${OBJ}
	$(COMP) ${OBJ} $(MLX_LIB) -o ${NAME}

%.o: %.c
	$(COMP) ${FLAG} -c -o $@ $<

clean:
	rm -f ${OBJ}

fclean: clean
	rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re
