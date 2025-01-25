/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 15:21:57 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 14:54:11 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char *get_env_name(char *str,int *pos)
{
    int lend;
    char *name;
    int pos2;

    lend = *pos;
    while (str[lend] != ' ' && str[lend])
        lend++;;
    lend = lend - *pos;
    name = malloc((lend + 1)* sizeof(char));
    name[lend] = '\0';
    *pos = *pos + 1;
    pos2 = 0;
    while (str[*pos] != ' ' && str[*pos])
    {
        name[pos2] = str[*pos];
        *pos = *pos + 1;
        pos2++;
    }
    name[lend - 1] = '=';
    return (name); 
}

void print_echo(char *str,char **env)
{
    int pos;
    int pos2;
    char *value;
    char *name;

    pos = 0;
    while (str[pos])
    {
        if (str[pos] == '$')
        {
            name = get_env_name(str,&pos);
            value = get_value_env(name,env);
            pos2 = 0;
            while (value && value[pos2])
                write(1,&value[pos2++],1);
        }
        else
        {
            write(1,&str[pos],1);
        }
        pos++;
    }
}


int check_arguments(t_token *tok)
{
    int pos;

    pos = 1;
    if (tok -> value[0] != '-')
        return (0);
    while (tok -> value[pos])
    {
        if (tok -> value[pos] != 'n')
            return (0);
        pos++;
    }
    return (1);
}

void ft_echo(t_command *cmd,char **env)
{
    int flag;
    t_token *cp_tok;
    int lend;

    cp_tok = cmd -> arg;
    flag = 0;
    while (cp_tok)
    {
        if (!check_arguments(cp_tok))
            break;
        flag = 1;
        cp_tok = cp_tok -> next;
    }
    while (cp_tok)
    {
        print_echo(cp_tok -> value,env);
        cp_tok = cp_tok -> next;
        if (cp_tok)
            write(1," ",1);
    }
    if (flag)
        write(1,"%",1);
    write(1,"\n",1);
}