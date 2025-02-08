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

static void	manage_cmd(t_cmd *cmd, char **env)
{
	char		*path;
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
	path = check_path(&cmd->cmd, env);
	if (path)
		execve(path, c, env);
	printf("minishell: command not found: %s\n", cmd->cmd);
	exit(127);
}

static void	manage_files(t_cmd *cmd, t_pipe *pp)
{
	if (cmd->next)
		dup2(pp->out[1], STDOUT_FILENO);
	if (pp->in[0] && !cmd->in_file)
		dup2(pp->in[0], STDIN_FILENO);
	if (cmd->in_file)
		manage_in(cmd, pp);
	if (cmd->out_file)
		manage_out(cmd);
	close_pipes(pp);
}

static void	choose_cmd_pipex(t_cmd *cmd, char **env)
{
	if (!ft_strcmp(cmd->cmd, "echo"))
	{
		ft_echo(cmd);
		exit (0);
	}
	else if (!ft_strcmp(cmd->cmd, "pwd"))
	{
		ft_pwd();
		exit (0);
	}
	else if (!ft_strcmp(cmd->cmd, "env"))
	{
		ft_env();
		exit (0);
	}
	else if (!ft_strcmp(cmd->cmd, "cd"))
	{
		ft_cd(cmd);
		exit (0);
	}
	else
		manage_cmd(cmd, env);
}

static int	manage_args(t_pipe *pp)
{
	int		status;
	int		i;
	t_cmd	*cmd;

	i = 0;
	cmd = g_mini.cmd;
	while (cmd)
	{
		pp->pid[i] = fork();
		if (pp->pid[i] == 0)
		{
			manage_files(cmd, pp);
			choose_cmd_pipex(cmd, g_mini.env);
		}
		manage_pipe(pp);
		cmd = cmd->next;
		i++;
	}
	close(pp->out[0]);
	close(pp->out[1]);
	while (--i >= 0)
		waitpid(pp->pid[i], &status, 0);
	return (status);
}

void	pipex(void)
{
	t_pipe	pp;
	int		num;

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
	num = cmd_len(g_mini.cmd) + 1;
	pp.pid = malloc((num) * sizeof(pid_t));
	manage_args(&pp);
	free(pp.pid);
}
