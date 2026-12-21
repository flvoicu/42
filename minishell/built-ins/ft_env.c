/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:39:17 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:12:17 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_env(t_cmd *cmd)
{
	int	pos;

	pos = 0;
	if (cmd->arg)
	{
		write(2, "env: '", 7);
		write(2, cmd->arg->str, ft_strlen(cmd->arg->str));
		write(2, "': No such file or directory\n", 30);
		return (127);
	}
	while (g_mini.env[pos] != NULL)
	{
		printf("%s\n", g_mini.env[pos]);
		pos++;
	}
	return (0);
}
