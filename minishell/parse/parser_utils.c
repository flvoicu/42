/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/14 10:52:21 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_vars(t_parser *vars, char	**input)
{
	g_mini.cmd = init_cmd();
	vars->i = 0;
	vars->str = *input;
	vars->cmd = g_mini.cmd;
	vars->target = 0;
	vars->start = 0;
	vars->quot[0] = 1;
	vars->quot[1] = 0;
	vars->file_type = 0;
}

void	check_input_quots(t_parser *vars)
{
	if (vars->quot[0] == -1)
		return ;
	if (vars->str[vars->i] == '<')
	{
		if (vars->str[vars->i + 1] == '<')
		{
			vars->file_type = HEREDOC;
			vars->i++;
		}
		else
			vars->file_type = INPUT;
	}
	if (vars->str[vars->i] == '>')
	{
		if (vars->str[vars->i + 1] == '>')
		{
			vars->file_type = APPEND;
			vars->i++;
		}
		else
			vars->file_type = TRUNCATE;
	}
	if (vars->i - vars->start == 1 && check_char("<>", vars->str[vars->i]))
		vars->start = vars->i;
}

int	check_str_quots(int	*quot, char c)
{
	int	i;

	i = 0;
	if (quot[1] != D_QUOT && c == '\'')
	{
		i++;
		quot[0] *= -1;
		if (quot[0] == 1)
			quot[1] = 0;
		else
			quot[1] = S_QUOT;
	}
	if (quot[1] != S_QUOT && c == '\"')
	{
		i++;
		quot[0] *= -1;
		if (quot[0] == 1)
			quot[1] = 0;
		else
			quot[1] = D_QUOT;
	}
	return (i);
}

void	manage_line(t_parser vars)
{
	if (vars.quot[1] == -1)
	{
		if (vars.i == 0 && vars.str[vars.i] == '\0')
			free_cmd(&g_mini.cmd);
		else
		{
			printf("minishell: syntax error near unexpected token `");
			if (vars.str[vars.i])
				printf("%c'\n", vars.str[vars.i]);
			else
				printf("newline'\n");
			free_cmd(&g_mini.cmd);
		}
	}
}

void	check_line(t_parser vars)
{
	while (vars.str[vars.i] == ' ')
		vars.i++;
	if (vars.str[vars.i] == '|' || !vars.str[vars.i])
		vars.quot[1] = -1;
	while (vars.str[vars.i] && vars.quot[1] != -1)
	{
		check_str_quots(vars.quot, vars.str[vars.i]);
		if (vars.quot[0] && check_char("<>|", vars.str[vars.i++]))
		{
			if (check_char("<>", vars.str[vars.i]) && \
			vars.str[vars.i] == vars.str[vars.i - 1])
				vars.i++;
			while (vars.str[vars.i] == ' ')
				vars.i++;
			if (!vars.str[vars.i] || check_char("<>|", vars.str[vars.i]))
				vars.quot[1] = -1;
		}
	}
	manage_line(vars);
}
