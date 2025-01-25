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


int	pipex(t_minishell *mini)
{
	t_pipe	pp;
	int		status;
	int		num;
	
	if (pipe(pp.out) == -1)
	{
		perror("Pipe creation failed");
		exit (1);
	}
	num = ft_com_len(mini->cmd);
	pp.pid = malloc((num - 1) * sizeof(pid_t));

	status = manage_args(&pp, mini);
	free(pp.pid);
	//exit (WEXITSTATUS(status));
}
