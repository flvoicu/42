/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/07 16:46:48 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 14:54:35 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void ft_unset(t_command *cmd,char **env)
{
    int pos1;
    t_token *tok;

    tok = cmd -> arg;
    while (tok)
    {
        pos1 = 0;
        while (env[pos1] && ft_strncmp(env[pos1],tok -> value,find_char(env[pos1],'=')) != 0)
		    pos1++;
        if (env[pos1] == NULL)
            return ;
        pos1++;
        while (env[pos1])
        {
            env[pos1-1] = env[pos1];
            pos1++;
        }
        tok = tok -> next;
    }
}