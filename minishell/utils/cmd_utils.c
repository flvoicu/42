/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 12:18:27 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_cmd	*init_cmd(void)
{
	t_cmd	*tmp;

	tmp = malloc(sizeof(t_cmd));
	if (!tmp)
		ft_exit(1);
	tmp->cmd = 0;
	tmp->arg = 0;
	tmp->in_file = 0;
	tmp->out_file = 0;
	tmp->next = 0;
	return (tmp);
}

int	cmd_len(t_cmd *cmd)
{
	int		i;
	t_cmd	*tmp;

	i = 0;
	tmp = cmd;
	while (tmp->next)
	{
		tmp = tmp->next;
		i++;
	}
	return (i);
}

void	free_cmd(t_cmd **cmd)
{
	t_cmd	*tmp;
	t_cmd	*tmp2;

	tmp = *cmd;
	while (tmp)
	{
		tmp2 = tmp;
		tmp = tmp->next;
		if (tmp2->cmd)
			free(tmp2->cmd);
		if (tmp2->in_file)
			free_token(tmp2->in_file);
		if (tmp2->out_file)
			free_token(tmp2->out_file);
		if (tmp2->arg)
			free_token(tmp2->arg);
		free(tmp2);
	}
	*cmd = NULL;
}
