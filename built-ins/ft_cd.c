/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:53:05 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/08 13:08:05 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	manage_chdir(char *var)
{
	char	*cwd;

	if (chdir(var) == -1)
	{
		printf("cd: %s: %s\n", var, strerror(errno));
		return (1);
	}
	else
	{
		update_var("OLDPWD", ft_strjoin("OLDPWD=", ft_getenv("PWD", 0)));
		cwd = getcwd(NULL, 0);
		if (!cwd)
			perror("getcwd");
		else
		{
			update_var("PWD", ft_strjoin("PWD=", cwd));
			free (cwd);
		}
	}
	return (0);
}

int	ft_cd(t_cmd *cmd)
{
	char	*tmp;

	if (cmd->arg)
		return (manage_chdir(cmd->arg->str));
	else
	{
		tmp = ft_getenv("HOME", 0);
		if (!tmp)
			printf("cd: HOME not set");
		else
			return (manage_chdir(tmp));
	}
	return (1);
}
