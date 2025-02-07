/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/15 18:41:33 by flvoicu           #+#    #+#             */
/*   Updated: 2025/02/07 12:20:10 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	update_var(char *var, char *data)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(var);
	while (mini.env[i] && \
	(mini.env[i][len] != '=' || \
	ft_strncmp(mini.env[i], var, len) != 0))
		i++;
	if (!mini.env[i])
		return ;
	free(mini.env[i]);
	mini.env[i] = data;
}

char	*ft_getenv(char *var, int len)
{
	int	i;

	i = 0;
	if (!len)
		len = ft_strlen(var);
	while (mini.env[i] && \
	(mini.env[i][len] != '=' || \
	ft_strncmp(mini.env[i], var, len) != 0))
		i++;
	if (!mini.env[i])
		return (0);
	return (mini.env[i] + len + 1);
}

void	set_env(char **env)
{
	int		i;
	int		len;
	char	*tmp;

	i = 0;
	len = ft_pointer_lend(env) + 1;
	mini.env = malloc(len * sizeof(char *));
	while (env[i])
	{
		tmp = ft_strdup(env[i]);
		if (!tmp)
			free_error(mini.env, i);
		else
			mini.env[i++] = tmp;
	}
	mini.env[i] = NULL;
}

int	ft_pointer_lend(char **pointer)
{
	int	lend;

	lend = 0;
	while (pointer[lend] != NULL)
		lend++;
	return (lend);
}
