/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/15 18:41:33 by flvoicu           #+#    #+#             */
/*   Updated: 2025/02/17 17:31:17 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	update_var(char *var, char *data)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(var);
	while (g_mini.env[i] && \
	(g_mini.env[i][len] != '=' || \
	ft_strncmp(g_mini.env[i], var, len) != 0))
		i++;
	if (!g_mini.env[i])
		return ;
	free(g_mini.env[i]);
	g_mini.env[i] = data;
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
		tmp[i++] = g_mini.env[j++];
	tmp[i++] = ft_strdup(arg->str);
	tmp[i] = NULL;
	free(g_mini.env);
	g_mini.env = tmp;
}

char	*ft_getenv(char *var, int len)
{
	int	i;

	i = 0;
	if (!len)
		len = ft_strlen(var);
	while (g_mini.env[i] && (int)ft_strlen(g_mini.env[i]) >= len && \
	(g_mini.env[i][len] != '=' || \
	ft_strncmp(g_mini.env[i], var, len) != 0))
		i++;
	if (!g_mini.env[i])
		return (0);
	return (g_mini.env[i] + len + 1);
}

void	set_env(char **env)
{
	int		i;
	int		len;
	char	*tmp;
	char	*num;

	i = 0;
	len = ft_pointer_lend(env) + 1;
	g_mini.env = malloc(len * sizeof(char *));
	while (env[i])
	{
		tmp = ft_strdup(env[i]);
		if (!tmp)
			free_error(g_mini.env, i);
		if (ft_strncmp(tmp, "SHLVL=", 6) == 0)
		{
			len = ft_atoi(tmp + 6);
			free (tmp);
			num = ft_itoa(++len);
			tmp = ft_strjoin("SHLVL=", num);
			free (num);
		}
		g_mini.env[i++] = tmp;
	}
	g_mini.env[i] = NULL;
}

int	ft_pointer_lend(char **pointer)
{
	int	lend;

	lend = 0;
	while (pointer[lend] != NULL)
		lend++;
	return (lend);
}
