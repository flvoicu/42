/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/01 18:06:02 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 15:27:30 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	**just_for_free(char **array, int j)
{
	while (j >= 0)
	{
		free(array[j]);
		j--;
	}
	free (array);
	return (NULL);
}

static int	count_words(const char *str, char c)
{
	int	cont;
	int	state;
	int	pos;

	pos = 0;
	cont = 0;
	state = 0;
	while (str[pos] != '\0')
	{
		if (str[pos] != c && state == 0)
		{
			state = 1;
			cont++;
		}
		else if (str[pos] == c)
			state = 0;
		pos++;
	}
	return (cont);
}

static char	**set_num_letters(char *s, char **str, char c, int word_count)
{
	int	count;
	int	state;
	int	pos;
	int	str_pos;

	pos = 0;
	str_pos = 0;
	while (s[pos] != '\0' && str_pos != word_count)
	{
		count = 0;
		state = 0;
		while (s[pos] != '\0' && state == 0)
		{
			if (s[pos] != c && state == 0)
				count++;
			if (s[pos] == c && count != 0)
				state = 1;
			pos++;
		}
		str[str_pos] = malloc(count + 1);
		if (!str[str_pos])
			return (just_for_free(str, str_pos));
		str_pos++;
	}
	return (str);
}

static char	**set_words(char **str, char*s, char c, int word_count)
{
	int	str_pos1;
	int	str_pos2;
	int	state;

	str_pos1 = 0;
	str_pos2 = 0;
	state = 0;
	while (*s != '\0')
	{
		if (*s != c)
		{
			str[str_pos1][str_pos2++] = *s;
			state = 1;
		}
		else if (*s == c && state-- == 1)
		{
			str[str_pos1++][str_pos2] = '\0';
			str_pos2 = 0;
		}
		s++;
	}
	if (*(s - 1) != c && word_count != 0)
		str[str_pos1][str_pos2] = '\0';
	return (str);
}

char	**ft_split(char const *s, char c)
{
	char	**str;
	int		word_count;
	int		pos;
	int		s_pos;

	if (!s)
		return (0);
	pos = 0;
	s_pos = 0;
	word_count = count_words((char *)s, c);
	str = malloc((word_count + 1) * sizeof(char *));
	if (!str)
		return (NULL);
	if (!(set_num_letters((char *)s, str, c, word_count)))
		return (NULL);
	str = set_words(str, (char *)s, c, word_count);
	str[word_count] = 0;
	return (str);
}
