/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 12:15:14 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	insert_var(char **str, int *num, char *var)
{
	int		i;
	char	*tmp;
	char	*s;
	int		tot;

	i = 0;
	tot = num[1] - num[0];
	s = *str;
	tmp = malloc(ft_strlen(s) + ft_strlen(var) - tot + 1);
	if (!tmp)
		ft_exit(1);
	while (*s != '$')
		tmp[i++] = *s++;
	s += tot + 1;
	while (*var)
		tmp[i++] = *var++;
	while (*s)
		tmp[i++] = *s++;
	tmp[i] = '\0';
	free(*str);
	*str = tmp;
}

void	clean_quotes(char **str, int cnt)
{
	int		i;
	int		j;
	int		quot[2];
	char	*tmp;

	i = 0;
	j = 0;
	quot[0] = 0;
	quot[1] = 0;
	tmp = malloc(strlen(*str) - cnt + 2);
	if (!tmp)
		ft_exit(1);
	while ((*str)[i])
	{
		if ((*str)[i] == '\'' && !quot[1])
			quot[0] = !quot[0];
		else if ((*str)[i] == '\"' && !quot[0])
			quot[1] = !quot[1];
		else
			tmp[j++] = (*str)[i];
		i++;
	}
	tmp[j] = '\0';
	free(*str);
	*str = tmp;
}

void	check_vars(t_parser *vars)
{
	int		var[2];
	int		quot[2];
	char	*value;
	int		cnt;

	var[1] = 0;
	quot[0] = 1;
	quot[1] = 0;
	cnt = 0;
	while ((*vars->target)[var[1]])
	{
		cnt += check_str_quots(quot, (*vars->target)[var[1]]);
		if ((*vars->target)[var[1]] == '$' && quot[1] != S_QUOT)
		{
			var[0] = ++var[1];
			while ((*vars->target)[var[1]] && \
			!check_char(" $\"\'", (*vars->target)[var[1]]))
				var[1]++;
			cnt += check_str_quots(quot, (*vars->target)[var[1]]);
			value = ft_getenv(*vars->target + var[0], var[1] - var[0]);
			insert_var(vars->target, var, value);
		}
		var[1]++;
	}
	clean_quotes(vars->target, cnt);
}
