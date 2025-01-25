/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/15 18:41:33 by flvoicu           #+#    #+#             */
/*   Updated: 2024/06/10 20:27:36 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_strjoin2(char const *s1, char const *s2)
{
	int		pos_s;
	int		str_pos;
	char	*str;

	pos_s = 0;
	str_pos = 0;
	if (s1[0] == '\0' && s2[0] == '\0')
		return (0);
	str = malloc((ft_strlen((char *)s1) + ft_strlen((char *)s2)) + 1);
	if (str == NULL)
		return (NULL);
	while ( s1 && s1[pos_s] != '\0')
	{
		str[str_pos++] = s1[pos_s++];
	}
	pos_s = 0;
	while (s2 && s2[pos_s] != '\0')
	{
		str[str_pos++] = s2[pos_s++];
	}
	str[str_pos] = '\0';
	return (str);
}

int link_list_len(t_token *list)
{
    int lend;

    lend = 0;
    while (list)
    {
        list = list -> next;
        lend++;;
    }
    return(lend);
}

int ft_pointer_lend(char **pointer)
{
    int lend;

    lend = 0;
    while (pointer[lend] != NULL)
        lend++;
    return (lend);
}
