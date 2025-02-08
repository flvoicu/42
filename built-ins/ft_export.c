/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 18:55:20 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:12:53 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_split(char **tmp)
{
	int	i;

	i = 0;
	if (!tmp)
		return (i);
	while (tmp[i])
		i++;
	return (i);
}

void	free_split(char **tmp)
{
	int	i;

	if (!tmp)
		return ;
	i = 0;
	while (tmp[i])
		free(tmp[i++]);
	free(tmp);
}

void	set_var(t_token *arg)
{
	int		i;
	int		j;
	int		len;
	char	**tmp;

	i = 0;
	j = 0;
	len = ft_pointer_lend(g_mini.env) + 2;
	tmp = malloc(len * sizeof(char *));
	if (!tmp)
		ft_exit(2);
	while (g_mini.env[j])
	{
		tmp[i++] = g_mini.env[j++];
	}
	tmp[i++] = ft_strdup(arg->str);
    tmp[i] = NULL;
	free(g_mini.env);
	g_mini.env = tmp;
}

void	ft_export(t_cmd *cmd)
{
	t_token	*arg;
	char	**tmp;

	arg = cmd->arg;
	while (arg)
	{
		tmp = ft_split(arg->str, '=');
		if (count_split(tmp) == 2)
			set_var(arg);
		free_split(tmp);
		arg = arg->next;
	}
}
