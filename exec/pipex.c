/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/28 19:56:05 by flvoicu           #+#    #+#             */
/*   Updated: 2024/04/08 19:22:27 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	manage_cmd(t_cmd *cmd, char *path)
{
	char		**c;
	t_token		*tmp;
	int			lend;

	lend = (token_len(cmd->arg)) + 2;
	c = malloc((lend) * sizeof(char *));
	if (!c)
		ft_exit(2);
	c[0] = cmd->cmd;
	tmp = cmd->arg;
	lend = 1;
	while (tmp)
	{
		c[lend++] = tmp->str;
		tmp = tmp->next;
	}
	c[lend] = NULL;
	if (execve(path, c, g_mini.env) == -1)
	{	
		write(2,"minishell: command not found: ", 31);
		write(2, cmd->cmd, ft_strlen(cmd->cmd));
		write(2, "\n", 1);
		exit(127);
	}
}

static void	manage_files(t_cmd *cmd, t_pipe *pp)
{
	if (cmd->in_file)
		manage_in(cmd, pp);
	if (cmd->out_file)
		manage_out(cmd);
	if (cmd->next && !cmd->out_file)
		dup2(pp->out[1], STDOUT_FILENO);
	if (!cmd->in_file && cmd != g_mini.cmd)
		dup2(pp->in[0], STDIN_FILENO);
	close_pipes(pp);
}

static void	choose_cmd_pipex(t_cmd *cmd)
{
	if (!ft_strcmp(cmd->cmd, "echo"))
		exit (ft_echo(cmd));
	else if (!ft_strcmp(cmd->cmd, "pwd"))
		exit (ft_pwd());
	else if (!ft_strcmp(cmd->cmd, "env"))
		exit (ft_env(cmd));
	else if (!ft_strcmp(cmd->cmd, "cd"))
		exit (ft_cd(cmd));
	else
		manage_cmd(cmd, check_path(&cmd->cmd, g_mini.env));
}

static void	manage_args(t_pipe *pp, t_cmd *cmd)
{
	int		status;

	while (cmd)
	{
		pp->pid = fork();
		if (pp->pid == 0)
		{
			manage_files(cmd, pp);
			choose_cmd_pipex(cmd);
		}
		manage_pipe(pp);
		cmd = cmd->next;
	}
	close_pipes(pp);
	g_mini.last_child = pp->pid;
	while (pp->pid > 0)
	{
		pp->pid = waitpid(-1, &status, 0);
		if (pp->pid == g_mini.last_child)
			g_mini.status = WEXITSTATUS(status);
	}
}

void	pipex(void)
{
	t_pipe	pp;

	if (pipe(pp.out) == -1)
	{
		perror("Pipe creation failed");
		ft_exit(2);
	}
	if (pipe(pp.in) == -1)
	{
		perror("Pipe creation failed");
		ft_exit(2);
	}
	manage_args(&pp, g_mini.cmd);
}
