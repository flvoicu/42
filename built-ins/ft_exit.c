/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aibanez- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 18:10:25 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/19 18:10:27 by aibanez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void free_env(char **env)
{
    int pos;

    pos = 0;
    while (env[pos])
    {
        if (env[pos])
            free(env[pos]);
        pos++;
    }
    free(env);
}

void free_link_list(t_token *tok)
{
    if (!tok)
        return;
    free_link_list(tok -> next);
    if (tok ->value)
        free (tok ->value);
    tok -> value = NULL;
    free(tok);
}

void  free_command(t_command *cmd)
{
    if (!cmd)
        return;
    if (cmd ->command)
        free(cmd ->command);
    free_command(cmd -> next);
    free_link_list(cmd -> in_file);
    free_link_list(cmd -> out_file);
    free_link_list(cmd ->arg);
    free_link_list(cmd -> tokens);
    free(cmd);
}

int ft_exit(t_minishell *mini, int flag)
{
    if (flag != -1)
        free_env(mini ->env);
    free_command(mini ->cmd);
    if (flag == 1)
    {
        write(1,"Exit minishell\n",16);
        exit(1);
    }
    else if (flag == 2)
    {
        write(1,"Malloc Error\n",14);
        exit(1);
    }
    mini -> cmd = NULL;
}