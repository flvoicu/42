/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/15 18:41:33 by flvoicu           #+#    #+#             */
/*   Updated: 2025/01/25 14:56:14 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_com_len(t_command *comm)
{
	t_command	*com;
	int			i;

	com = comm;
	i = 0;
	while (com)
	{
		i++;
		com = com->next;
	}
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*a;
	char	*tmp;

	if (!s1)
		return ((char *)s2);
	if (!s2)
		return ((char *)s1);
	a = malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (a == NULL)
		return (a);
	tmp = a;
	while (*s1)
	{
		*tmp = *s1;
		tmp++;
		s1++;
	}
	while (*s2)
	{
		*tmp = *s2;
		tmp++;
		s2++;
	}
	*tmp = '\0';
	return (a);
}

size_t	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}