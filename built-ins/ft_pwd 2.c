/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd 2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:35:19 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 14:54:25 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void ft_pwd(char **env,t_command *cmd)
{
    char *value;
    int pos;

    if (cmd->arg)
	{
        write(1,"pwd: too many arguments",23);
		return ;
	}
    value = get_value_env("PWD=",env);
    pos = 0;
    while (value[pos])
    {
        write(1,&value[pos],1);
        pos++;
    }
    write(1,"\n",1);
}