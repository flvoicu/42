/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 18:55:20 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/20 16:09:32 by flvoicu          ###   ########.fr       */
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

int	check_equal(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
			return (i);
		i++;
	}
	return (-1);
}

void	print_no_args(char	**tmp)
{
	int	i;
	int	j;

	i = 0;
	while (tmp[i])
	{
		printf("declare -x ");
		j = 0;
		while (tmp[i][j])
		{
			printf("%c", tmp[i][j]);
			if (tmp[i][j++] == '=')
				printf("\"");
		}
		printf("\"\n");
		i++;
	}
	free (tmp);
}

void	no_args(int size)
{
	int		i;
	int		j;
	int		cnt;
	char	**tmp;

	i = 0;
	tmp = malloc((size + 1) * sizeof(char *));
	while (g_mini.env[i])
	{
		j = 0;
		cnt = size - 1;
		while (g_mini.env[j])
		{
			if (ft_strcmp(g_mini.env[i], g_mini.env[j++]) < 0)
				cnt--;
		}
		tmp[cnt] = g_mini.env[i++];
	}
	tmp[i] = 0;
	print_no_args(tmp);
}

int	ft_export(t_cmd *cmd)
{
	t_token	*arg;
	int		len;
	char	*tmp;

	arg = cmd->arg;
	if (!arg)
		no_args(count_split(g_mini.env));
	while (arg)
	{
		len = check_equal(arg->str);
		if (len == 0)
			printf("bash: export: `%s': not a valid identifier\n", arg->str);
		if (len > 0)
		{
			tmp = ft_strdup(arg->str);
			tmp[len] = '\0';
			if (ft_getenv(tmp, len))
				update_var(tmp, ft_strdup(arg->str));
			else
				set_var(arg);
			free(tmp);
		}
		arg = arg->next;
	}
	return (0);
}
