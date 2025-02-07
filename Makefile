# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/04/18 12:43:06 by flvoicu           #+#    #+#              #
#    Updated: 2025/02/06 18:56:40 by flvoicu          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

SRC =	./utils/ft_split.c\
		./utils/minishell_utils.c\
		./utils/cmd_utils.c\
		./utils/token_utils.c\
		./utils/utils.c\
\
		./parse/parser_utils.c\
		./parse/args_utils.c\
		./parse/parser.c\
\
		./exec/check_path.c\
		./exec/pipex_utils.c\
		./exec/pipex.c\
\
		./built-ins/ft_env.c\
		./built-ins/ft_pwd.c\
		./built-ins/ft_echo.c\
		./built-ins/ft_unset.c\
		./built-ins/ft_export.c\
		./built-ins/ft_cd.c\
		./built-ins/ft_exit.c\
\
		./minishell.c

OBJ = $(SRC:.c=.o)

OBJ_BONUS = $(SRC_BONUS:.c=.o)

CFLAGS := -Wall -Wextra -Werror -fsanitize=address -g 
RM = rm -f
CC := cc

all: $(NAME)

$(NAME): $(OBJ)
		$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -lreadline

clean:
	$(RM) $(OBJ) $(OBJ_BONUS) 

fclean: clean
	$(RM) $(NAME) 

re: fclean all
