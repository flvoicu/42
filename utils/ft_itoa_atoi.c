/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa_atoi.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/24 16:55:34 by flvoicu           #+#    #+#             */
/*   Updated: 2025/02/13 23:01:44 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_char(char *str, char c)
{
	while (*str)
	{
		if (*str == c)
			return (1);
		str++;
	}
	return (0);
}

int	ft_atoi(const char *str)
{
	int		neg;
	int		val;
	char	*s;

	neg = 1;
	val = 0;
	s = (char *)str;
	while (*s == ' ' || (*str >= 9 && *s <= 13))
		s++;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			neg = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		val = val * 10 + *s - '0';
		s++;
	}
	val *= neg;
	return (val);
}

static int	len(int n)
{
	int	i;

	i = 0;
	if (n == 0)
		i++;
	while (n > 0 || n < 0)
	{
		i++;
		n /= 10;
	}
	return (i);
}

static char	*fill(int i, char *p, int n)
{
	int	neg;

	neg = 1;
	if (n < 0)
	{
		*p = '-';
		neg = -1;
		i++;
	}
	p[i] = '\0';
	while (i-- > 1)
	{
		if (p[i] != '-')
			p[i] = (n % 10) * neg + '0';
		n /= 10;
	}
	if (neg > 0)
		p[i] = (n % 10) * neg + '0';
	return (p);
}

char	*ft_itoa(int n)
{
	char	*p;
	int		i;

	i = len(n);
	if (n < 0)
		p = malloc ((i + 2) * sizeof(char));
	else
		p = malloc ((i + 1) * sizeof(char));
	if (p == NULL)
		return (0);
	return (fill(i, p, n));
}
