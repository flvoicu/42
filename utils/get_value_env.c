/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_value_env.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:37:27 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 14:54:37 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int find_char(char *str,char c)
{
	int pos;

	pos = 0;
	while (str[pos] != c)
		pos++;
	return(pos);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	pos;

	pos = 0;
	while (pos < n && (s1[pos] != '\0' || s2[pos] != '\0'))
	{
		if (s1[pos] != s2[pos])
			return ((unsigned char)s1[pos] - (unsigned char)s2[pos]);
		pos++;
	}
	if (pos != n)
		return(1);
	return (0);
}


char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	int		haystack_pos;
	int		needle_pos;
	char	*cpy_haystack;
	int		cpy_haystack_pos;

	haystack_pos = 0;
	cpy_haystack = (char *)haystack;
	if (*needle != '\0')
	{
		while (haystack[haystack_pos] != '\0' && (size_t)haystack_pos < len)
		{
			cpy_haystack_pos = haystack_pos;
			needle_pos = 0;
			while (haystack[cpy_haystack_pos] == needle[needle_pos]
				&& (size_t)cpy_haystack_pos++ < len)
			{
				if (needle[needle_pos + 1] == '\0')
					return (&cpy_haystack[haystack_pos]);
				needle_pos++;
			}
			haystack_pos++;
		}
		return (NULL);
	}
	return (&cpy_haystack[haystack_pos]);
}

char *get_value_env(char *var,char **env)
{
    int		pos1;
    int 	pos2;

	pos1 = 0;
	while (env[pos1] && ft_strncmp(env[pos1],var,find_char(env[pos1],'=')) != 0)
		pos1++;
	if (!env[pos1])
		return (NULL);
	pos2 = 0;
    while (env[pos1][pos2] != '=')
        pos2++;
    pos2++;
    return (&env[pos1][pos2]);
}