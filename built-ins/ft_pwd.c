/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:35:19 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:14:46 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	ft_pwd(void)
{
	int	i;

	i = 0;
	while (g_mini.env[i] != NULL && ft_strncmp(g_mini.env[i], "PWD=", 4) != 0)
		i++;
	if (g_mini.env[i])
		printf("%s\n", g_mini.env[i] + 4);
}
