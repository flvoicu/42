/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 15:21:57 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 12:59:55 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_echo(t_cmd *cmd)
{
	char	*end;
	t_token	*tmp;

	tmp = cmd->arg;
	end = "\n";
	if (tmp && ft_strcmp(tmp->str, "-n") == 0)
	{
		end = "";
		tmp = tmp->next;
	}
	while (tmp)
	{
		printf("%s", tmp->str);
		tmp = tmp->next;
	}
	printf("%s", end);
}
