/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/20 16:09:11 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	fill_target(int *nums, t_parser *vars)
{
	int	i;

	i = 0;
	*vars->target = malloc(nums[2] + 2);
	if (!*vars->target)
		ft_exit (2);
	while (nums[0] <= nums[1])
		(*vars->target)[i++] = vars->str[nums[0]++];
	(*vars->target)[i] = '\0';
	check_vars(vars);
	if (vars->file_type == HEREDOC)
		read_heredoc(vars->target);
	vars->file_type = 0;
}

static void	check_target(t_parser *vars)
{
	int	nums[3];

	nums[1] = vars->i;
	while (vars->str[nums[1]++] == ' ')
		if (vars->str[nums[1]] == '|')
			return ;
	nums[0] = vars->start;
	nums[1] = vars->i - 1;
	while (vars->str[nums[0]] && check_char("<>| ", vars->str[nums[0]]))
		nums[0]++;
	while (nums[1] >= 0 && check_char("<>| ", vars->str[nums[1]]))
		nums[1]--;
	nums[2] = nums[1] - nums[0];
	if (nums[2] >= 0)
		fill_target(nums, vars);
	vars->start = vars->i;
	if (vars->str[vars->i] == '|')
	{
		if (!vars->cmd->cmd)
			ft_exit (0);
		vars->cmd->next = init_cmd();
		vars->cmd = vars->cmd->next;
	}
}

static void	init_target(t_parser *vars)
{
	t_token	*tmp;

	tmp = 0;
	if (vars->cmd->cmd)
		tmp = get_last_token(&vars->cmd->arg);
	if (vars->file_type == INPUT || vars->file_type == HEREDOC)
		tmp = get_last_token(&vars->cmd->in_file);
	if (vars->file_type == APPEND || vars->file_type == TRUNCATE)
		tmp = get_last_token(&vars->cmd->out_file);
	if (tmp)
	{
		if (tmp->str)
		{
			tmp->next = init_token();
			tmp = tmp->next;
		}
		vars->target = &tmp->str;
		tmp->file_type = vars->file_type;
		return ;
	}
	vars->target = &vars->cmd->cmd;
}

static void	read_quots(t_parser *vars)
{
	char	*input;
	char	*tmp;

	while (vars->quot[0] == -1)
	{
		input = readline("> ");
		if (input)
		{
			tmp = ft_strjoin(*vars->target, "\n");
			free (*vars->target);
			*vars->target = tmp;
			tmp = input;
			while (*tmp)
				check_str_quots(vars->quot, *tmp++);
			tmp = ft_strjoin(*vars->target, input);
			free (*vars->target);
			*vars->target = tmp;
			free(input);
		}
	}
	check_vars(vars);
}

int	parser(char	*input)
{
	t_parser	vars;

	init_vars(&vars, &input);
	check_line(vars);
	if (!g_mini.cmd)
		return (0);
	while (vars.str[vars.i])
	{
		while (vars.start == vars.i && vars.str[vars.i] == ' ')
			vars.i = ++vars.start;
		check_str_quots(vars.quot, vars.str[vars.i]);
		if (vars.quot[0] == 1 && check_char("<>| ", vars.str[vars.i]))
			check_target(&vars);
		check_input_quots(&vars);
		if (vars.quot[0] == 1 && vars.start == vars.i)
			init_target(&vars);
		vars.i++;
	}
	check_target(&vars);
	if (vars.quot[0] == -1)
		read_quots(&vars);
	return (1);
}
