/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:35:19 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/10 20:20:03 by flvoicu          ###   ########.fr       */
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
   //9////////// value = get_value_env("PWD=", env);
    pos = 0;
    while (value[pos])
    {
        write(1,&value[pos],1);
        pos++;
    }
    write(1,"\n",1);
}