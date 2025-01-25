# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/04/18 12:43:06 by flvoicu           #+#    #+#              #
#    Updated: 2025/01/25 15:34:35 by flvoicu          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

SRC =	./utils/ft_split.c\
		./utils/minishell_utils.c\
		./utils/get_value_env.c\
		./utils/utils.c\
\
		./built-ins/ft_cd.c\
		./built-ins/ft_echo.c\
		./built-ins/ft_env.c\
		./built-ins/ft_exit.c\
		./built-ins/ft_pwd.c\
		./built-ins/ft_unset.c\
\
		./parse/analizador_sintactico.c\
		./parse/parser.c\
		./parse/tokenizador.c\
		./parse/change_env.c\
\
		./exec/check_path.c\
		./exec/command_exec.c\
		./exec/pipex.c\
\
		./minishell.c

OBJ = $(SRC:.c=.o)

OBJ_BONUS = $(SRC_BONUS:.c=.o)

CFLAGS := #-Wall -Wextra -Werror
RM = rm -f
CC := gcc

all: $(NAME)

$(NAME): $(OBJ)
		$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -lreadline

clean:
	$(RM) $(OBJ) $(OBJ_BONUS) 

fclean: clean
	$(RM) $(NAME) 

re: fclean all
