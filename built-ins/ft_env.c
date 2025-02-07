/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:39:17 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 13:14:06 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_env(void)
{
	int	pos;

	pos = 0;
	while (mini.env[pos] != NULL)
	{
		printf("%s\n", mini.env[pos]);
		pos++;
	}
}
