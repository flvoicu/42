/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aibanez- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:39:17 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/05 14:39:19 by aibanez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


void	ft_putstr_fd(char *s, int fd)
{
	int	pos;

	pos = 0;
	while (s[pos] != '\0')
	{
		write(fd, &s[pos++], 1);
	}
}

void ft_env(char **env)
{
    int pos;

    pos = 0;
    while (env[pos])
    {
        ft_putstr_fd(env[pos],1);
        write(1,"\n",1);
        pos++;
    }
}