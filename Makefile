# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/03/11 09:10:49 by idakhlao          #+#    #+#              #
#    Updated: 2024/04/11 10:38:47 by idakhlao         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

SRCS = src/main.c src/map_check.c src/map_init.c src/flood_fill.c src/game_init.c \
		src/movement.c src/exit.c 
OBJS = ${SRCS:.c=.o}
CFLAGS = -Wall -Wextra -Werror -g3
MLX_FLAGS = -lXext -lX11
PRINTF = ./printf/libftprintf.a
LIBFT = ./libft/libft.a
MINILIB = minilibx-linux/libmlx_Linux.a
CC = cc
RM = rm -f

all : $(NAME) 

.c.o:
	cc $(CFLAGS) -c -o $@ $< 

$(NAME): start $(OBJS)
	$(CC) $(CFLAGS) $(MLX_FLAGS) $(OBJS) -o $(NAME) $(MINILIB) $(PRINTF) $(LIBFT)

start :
	make -C minilibx-linux
	make -C printf all
	make -C libft all

clean :
	${RM} ${OBJS}
	make -C minilibx-linux clean
	make -C printf clean
	make -C libft clean

fclean : clean
	${RM} ${NAME}
	make -C printf fclean
	make -C libft fclean


re : fclean all

.PHONY = make clean fclean re