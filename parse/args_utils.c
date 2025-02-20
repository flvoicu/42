/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/17 18:01:58 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	read_heredoc(char	**target)
{
	char	*input;
	char	*tmp;
	char	*aux;

	tmp = ft_strdup("");
	while (1)
	{
		input = readline("> ");
		if (!input)
			break ;
		if (ft_strcmp(input, *target) == 0)
		{
			free (input);
			break ;
		}
		aux = ft_strjoin(tmp, input);
		free(tmp);
		tmp = ft_strjoin(aux, "\n");
		free(aux);
		free(input);
	}
	free (*target);
	*target = tmp;
}

void	insert_var(char **str, int *num, char *var)
{
	int		i;
	int		v;
	char	*tmp;
	char	*s;
	int		tot;

	i = 0;
	tot = num[1] - num[0];
	s = *str;
	tmp = malloc(ft_strlen(s) + ft_strlen(var) - tot + 1);
	if (!tmp)
		ft_exit(2);
	while (*s != '$')
		tmp[i++] = *s++;
	s += tot + 1;
	v = 0;
	while (var[v])
		tmp[i++] = var[v++];
	while (*s)
		tmp[i++] = *s++;
	tmp[i] = '\0';
	free(*str);
	*str = tmp;
}

static void	clean_quotes(char **str, int cnt)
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
		ft_exit(2);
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

static char	*get_value(t_parser *vars, int *var)
{
	char	*value;


	while ((*vars->target)[var[1]] && \
	!check_char(" $?\"\'", (*vars->target)[var[1]]))
		var[1]++;
	if ((*vars->target)[var[1]] == '?' && var[0] == var[1])
	{
		var[1]++;
		value = ft_itoa(g_mini.status);
	}
	else
		value = ft_strdup(ft_getenv(*vars->target + var[0], var[1] - var[0]));
	if (!value)
		value = ft_strdup("");
	return (value);
}

void	check_vars(t_parser *vars)
{
	int		var[3];
	int		quot[2];
	char	*value;

	var[1] = -1;
	quot[0] = 1;
	quot[1] = 0;
	var[2] = 0;
	while ((*vars->target)[++var[1]])
	{
		var[2] += check_str_quots(quot, (*vars->target)[var[1]]);
		if ((*vars->target)[var[1]] == '$' && quot[1] != S_QUOT)
		{
			var[0] = ++var[1];
			value = get_value(vars, var);
			var[2] += check_str_quots(quot, (*vars->target)[var[1]]);
			insert_var(vars->target, var, value);
			var[1] = var[0] + ft_strlen(value) - 2;
			free (value);
		}
	}
	if (var[2])
		clean_quotes(vars->target, var[2]);
}
