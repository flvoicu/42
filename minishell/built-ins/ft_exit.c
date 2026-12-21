/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 18:10:25 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:13:07 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_env(char **env)
{
	int	pos;

	pos = 0;
	while (env[pos])
	{
		if (env[pos])
			free(env[pos]);
		pos++;
	}
	free(env);
}

void	ft_exit(int flag)
{
	free_env(g_mini.env);
	free_cmd(&g_mini.cmd);
	if (flag == 1)
	{
		printf("exit\n");
		exit(1);
	}
	else if (flag == 2)
	{
		printf("Malloc Error\n");
		exit(1);
	}
}
