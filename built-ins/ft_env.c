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

void	ft_env(void)
{
	int	pos;

	pos = 0;
	while (g_mini.env[pos] != NULL)
	{
		printf("%s\n", g_mini.env[pos]);
		pos++;
	}
}
