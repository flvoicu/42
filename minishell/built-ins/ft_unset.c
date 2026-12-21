/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 16:46:48 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:12:38 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	del_var(int del)
{
	int		i;
	int		j;
	int		len;
	char	**tmp;

	i = 0;
	j = 0;
	len = ft_pointer_lend(g_mini.env);
	tmp = malloc(len * sizeof(char *));
	if (!tmp)
		ft_exit(2);
	while (g_mini.env[j])
	{
		if (j != del)
			tmp[i++] = g_mini.env[j];
		else
			free(g_mini.env[j]);
		j++;
	}
	tmp[i] = NULL;
	free(g_mini.env);
	g_mini.env = tmp;
}

int	ft_unset(t_cmd *cmd)
{
	t_token	*arg;
	int		i;

	arg = cmd->arg;
	while (arg)
	{
		i = 0;
		while (g_mini.env[i] != NULL && \
		(g_mini.env[i][ft_strlen(arg->str)] != '=' \
		|| ft_strncmp(g_mini.env[i], arg->str, ft_strlen(arg->str)) != 0))
			i++;
		if (g_mini.env[i])
			del_var(i);
		arg = arg->next;
	}
	return (0);
}
