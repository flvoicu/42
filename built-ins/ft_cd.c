/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:53:05 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/07 12:24:25 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	manage_chdir(char *var)
{
	char	*tmp;
	char	*cwd;

	if (chdir(var) == -1)
		printf("cd: %s: %s\n", var, strerror(errno));
	else
	{
		tmp = ft_strjoin("OLDPWD=", getenv("PWD"));
		update_var("OLDPWD", tmp);
		cwd = getcwd(NULL, 0);
		if (!cwd)
			perror("getcwd");
		else
		{
			tmp = ft_strjoin("PWD=", cwd);
			free (cwd);
			update_var("PWD", tmp);
		}
	}
}

void	ft_cd(t_cmd *cmd)
{
	char	*tmp;

	if (cmd->arg)
		manage_chdir(cmd->arg->str);
	else
	{
		tmp = ft_getenv("HOME", 0);
		if (!tmp)
			printf("cd: HOME not set");
		else
			manage_chdir(tmp);
	}
}
