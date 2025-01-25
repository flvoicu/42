/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/08 19:33:14 by flvoicu           #+#    #+#             */
/*   Updated: 2024/06/10 20:14:21 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
/*
char	**hacer_kk(t_command *comm)
{
	t_token 	*tmp;
	int			lend;
	char		*t;
	char		**c;

	c = malloc(3 * sizeof(char *));
	lend = (link_list_len(comm -> arg));
	tmp = comm->arg;
	c[0] = comm->command;
	c[1] = "";
	c[2] = 0;
	printf("juan2\n");
	while (tmp)
	{
		printf("%s %s \n", c[0], tmp->value);
		t = ft_strjoin2(c[1], tmp->value);
		printf("%s \n", t);
		t = ft_strjoin2(c[1], " ");
					printf("%s \n", t);

		c[1] = t;
		tmp = tmp->next;
	}
	printf("juan3\n");
	return (c);
}*/

char	**hacer_kk(t_command *comm)
{
	t_token 	*tmp;
	int			lend;
	char		*t;
	char		**c;

	lend = (link_list_len(comm -> arg)) + 1;
	c = malloc((lend + 1) * sizeof(char*));
	c[lend] = NULL;
	tmp = comm->arg;
	c[0] = comm ->command;
	lend = 1;
	while (tmp)
	{
		c[lend] = tmp ->value;
		tmp = tmp ->next;
		lend++;
	}
	return (c);
}

static void	manage_com(t_command *comm, t_pipe pp, char **env)
{
	char	*path;
	char	**c;

	c = hacer_kk(comm);
	path = check_path(&comm ->command, env);
	execve(path, c, env);
	write(2, "Error, command not foud: Invalid argument\n", 42);
	exit(127);
}

static void	manage_pipe(t_pipe *pp)
{
	close(pp->in[0]);
	close(pp->in[1]);
	pp->in[0] = pp->out[0];
	pp->in[1] = pp->out[1];
	if (pipe(pp->out) == -1)
	{
		perror("Pipe creation failed");
		exit (1);
	}
}
static void close_pipes(t_pipe *pp)
{
	close (pp->in[0]);
	close (pp->in[1]);
	close (pp->out[0]);
	close (pp->out[1]);
}

static void	heredoc(t_token *file, t_pipe *pp)
{
	char	*input;

	while (1)
	{
		input = readline("> ");
		if (!input || ft_strcmp(input, file->value) == 0)
			break;
		if (*input)
			write(pp->in[1], input, ft_strlen(input));
		free(input);
	}
	if (input)
		free (input);
	dup2(pp->in[0], STDIN_FILENO);
}
static void manage_in(t_command *comm, t_pipe *pp)
{
	int		fd;
	t_token	*file;

	file = comm->in_file;
	while (file)
	{
		if (file->type == 0)
		{
			fd = open(file->value, O_RDONLY);
			if (fd == -1) {
            	exit (1); 
       		}
			dup2(fd, STDIN_FILENO);
			if (fd && file->next)
				close(fd);
			
		}
		else
			heredoc(file, pp);
		file = file -> next;
	}
	//dup2(pp->out[1], STDOUT_FILENO);
}

static void manage_out(t_command *comm, t_pipe *pp)
{
	int		fd;
	t_token	*file;
	t_token *in_file_next;
	mode_t permissions;

	file = comm->out_file;
	permissions = S_IRWXU | S_IRWXG | S_IRWXO;
	while (file)
	{
		if (file ->type  == 0)
			fd = open(file ->value, O_WRONLY | O_CREAT | O_TRUNC,permissions);
		else
			fd = open(file->value, O_WRONLY | O_CREAT | O_APPEND,permissions);
		if (fd == -1) {
            exit (1); 
        }
		if (fd && file->next)
			close(fd);
        file = file->next;
	}
	dup2(fd, STDOUT_FILENO);
	//dup2(pp->in[0], STDIN_FILENO);
	/*if (comm ->next)
	{
		file = ft_lstlast(comm -> out_file);
		in_file_next = malloc(sizeof(t_token));
		in_file_next -> value = file ->value;
		in_file_next -> type = file ->type;
		in_file_next ->next =  NULL;
		if ( comm -> next -> in_file == NULL)
		{
			comm -> next -> in_file = in_file_next;
		}
		else
		{
			ft_lstadd_back(&comm ->next -> in_file,in_file_next,1);
		}
	}*/
}

static void manage_files(t_command *comm, t_pipe *pp)
{
	int	file;

	if (comm->next)
		dup2(pp->out[1], STDOUT_FILENO);
	if (pp->in[0])
		dup2(pp->in[0], STDIN_FILENO);
	if (comm->in_file)
		manage_in(comm, pp);
	if (comm->out_file)
		manage_out(comm, pp);
	close_pipes(pp);
}

int	manage_args(t_pipe *pp, t_minishell *mini)
{
	int			status;
	int			i;
	t_command	*comm;

	i = 0;
	comm = mini->cmd;
	while (comm)
	{
		pp->pid[i] = fork();
		if (pp->pid[i] == 0)
		{
			manage_files(comm, pp);
			manage_com(comm, *pp, mini->env);
		}
		manage_pipe(pp);
		comm = comm->next;
		i++;
		//waitpid(pp->pid[i], &status, 0);
	}
	close(pp->out[0]);
	close(pp->out[1]);
	while (--i >= 0 )
		waitpid(pp->pid[i], &status, 0);
	return (status);
}
