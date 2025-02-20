/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 15:21:57 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/13 12:47:12 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_echo(t_cmd *cmd)
{
	char	*end;
	t_token	*tmp;
	int		i;

	tmp = cmd->arg;
	end = "\n";
	i = 0;
	if (tmp && ft_strcmp(tmp->str, "-n") == 0)
	{
		end = "";
		tmp = tmp->next;
	}
	while (tmp && tmp->str)
	{
		if (i)
			printf(" ");
		printf("%s", tmp->str);
		tmp = tmp->next;
		i++;
	}
	printf("%s", end);
	return (0);
}
