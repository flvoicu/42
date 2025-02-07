/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 12:20:39 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*init_token(void)
{
	t_token	*tmp;

	tmp = malloc(sizeof(t_token));
	if (!tmp)
		ft_exit(1);
	tmp->str = 0;
	tmp->file_type = 0;
	tmp->next = 0;
	return (tmp);
}

int	token_len(t_token *list)
{
	int	lend;

	lend = 0;
	while (list)
	{
		list = list->next;
		lend++;
	}
	return (lend);
}

t_token	*get_last_token(t_token **token)
{
	t_token	*tmp;

	if (!*token)
	{
		*token = init_token();
		return (*token);
	}
	tmp = *token;
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}

void	free_token(t_token *tmp)
{
	if (tmp->str)
		free(tmp->str);
	free(tmp);
}
