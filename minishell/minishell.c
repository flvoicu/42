/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:26:07 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/13 20:21:42 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_minishell	g_mini;

void	handle_signal(int sig)
{
	if (sig == SIGINT)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
}

void	setup_signals(void)
{
	signal(SIGINT, handle_signal);
	signal(SIGQUIT, SIG_IGN);
}

void	choose_cmd(void)
{
	if (g_mini.cmd->cmd && !g_mini.cmd->next)
	{
		if (!ft_strcmp(g_mini.cmd->cmd, "cd"))
			g_mini.status = ft_cd(g_mini.cmd);
		else if (!ft_strcmp(g_mini.cmd->cmd, "export"))
			g_mini.status = ft_export(g_mini.cmd);
		else if (!ft_strcmp(g_mini.cmd->cmd, "unset"))
			g_mini.status = ft_unset(g_mini.cmd);
		else if (!ft_strcmp(g_mini.cmd->cmd, "exit"))
			ft_exit(1);
		else
			pipex();
	}
	else
		pipex();
}

int	main(int argc, char **argv, char **env)
{
	char	*input;

	if (argc > 1)
		return (1);
	(void)argv;
	g_mini.status = 0;
	set_env(env);
	setup_signals();
	while (1)
	{
		input = readline("minishell% ");
		if (!input)
			ft_exit(1);
		add_history(input);
		if (parser(input))
		{
			choose_cmd();
			free_cmd(&g_mini.cmd);
		}
		free(input);
	}
	return (0);
}
