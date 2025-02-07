/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 18:10:25 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 12:22:14 by flvoicu          ###   ########.fr       */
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
	free_env(mini.env);
	free_cmd(&mini.cmd);
	if (flag == 1)
	{
		write(1, "Exit minishell\n", 16);
		exit(1);
	}
	else if (flag == 2)
	{
		write(1, "Malloc Error\n", 14);
		exit(1);
	}
}
