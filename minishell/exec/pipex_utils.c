/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmdand_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 19:33:14 by flvoicu           #+#    #+#             */
/*   Updated: 2025/01/25 19:02:13 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	heredoc(t_token *file, t_pipe *pp)
{
	close(pp->in[0]);
	close(pp->in[1]);
	if (pipe(pp->in) == -1)
	{
		perror("Pipe creation failed");
		ft_exit(0);
	}
	write(pp->in[1], file->str, ft_strlen(file->str));
	dup2(pp->in[0], STDIN_FILENO);
}

void	manage_in(t_cmd *cmd, t_pipe *pp)
{
	int		fd;
	t_token	*file;

	file = cmd->in_file;
	while (file)
	{
		if (file->file_type == INPUT)
		{
			fd = open(file->str, O_RDONLY);
			if (fd == -1)
			{
				printf("minishell: %s: no such file or directory\n", \
				file->str);
				exit(1);
			}
			dup2(fd, STDIN_FILENO);
			close(fd);
		}
		else
			heredoc(file, pp);
		file = file->next;
	}
}

void	manage_pipe(t_pipe *pp)
{
	close(pp->in[0]);
	close(pp->in[1]);
	pp->in[0] = pp->out[0];
	pp->in[1] = pp->out[1];
	if (pipe(pp->out) == -1)
	{
		perror("Pipe creation failed");
		ft_exit(1);
	}
}

void	close_pipes(t_pipe *pp)
{
	close (pp->in[0]);
	close (pp->in[1]);
	close (pp->out[0]);
	close (pp->out[1]);
}

void	manage_out(t_cmd *cmd)
{
	int		fd;
	t_token	*file;

	file = cmd->out_file;
	while (file)
	{
		if (file->file_type == TRUNCATE)
			fd = open(file->str, O_WRONLY | O_CREAT | O_TRUNC, 0777);
		else
			fd = open(file->str, O_WRONLY | O_CREAT | O_APPEND, 0777);
		if (fd == -1)
			printf("minishell: %s: no such file or directory\n", file->str);
		dup2(fd, STDOUT_FILENO);
		close(fd);
		file = file->next;
	}
}
