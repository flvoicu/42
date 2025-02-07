/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:26:07 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 13:21:49 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_minishell	mini;

void	choose_cmd(void)
{
	if (!ft_strcmp(mini.cmd->cmd, "cd") && !mini.cmd->next)
		ft_cd(mini.cmd);
	else if (!ft_strcmp(mini.cmd->cmd, "export") && !mini.cmd->next)
		ft_export(mini.cmd);
	else if (!ft_strcmp(mini.cmd->cmd, "unset") && !mini.cmd->next)
		ft_unset(mini.cmd);
	else if (!ft_strcmp(mini.cmd->cmd, "exit") && !mini.cmd->next)
		ft_exit(1);
	else
		pipex();
}

int	main(int argc, char **argv, char **env)
{
	char	*input;

	if (argc > 1)
		return (1);
	(void)argv;
	set_env(env);
	while (1)
	{
		input = readline("minishell% ");
		if (!input)
		{
			ft_exit(1);
		}
		add_history(input);
		if (parser(input))
		{
			if (mini.cmd->cmd)
				choose_cmd();
			free_cmd(&mini.cmd);
		}
		free(input);
	}
	return (0);
}
