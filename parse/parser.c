/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/10 20:17:29 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"
#include "get_next_line.h"

t_command *create_struct(void)
{
    t_command *cmd;

    cmd = malloc(sizeof(t_command));
    if (!cmd)
        return (NULL);
    cmd -> next = NULL;
    cmd -> command = NULL;
    cmd -> arg = NULL;
    cmd -> in_file = NULL; 
    cmd -> out_file = NULL; 
    return (cmd);
}


t_command *get_command(char *str,int init,int final,char **env)
{
    int pos;
    int type;
    char *value;
    t_command *cmd;

    if (str[final-1] == '\n')
        final--;
    cmd = create_struct();
    if (!cmd)
        return (NULL);
    pos = init;
    cmd -> tokens = tokenizador(str,init,final,env);
    return (cmd);
}

t_command *parser(char **env)
{
    char *str;
    int pos1;
    int pos2;
    int quo;
    t_command *cmd;
    t_command *prev_cmd;
    t_command *next_cmd;

    str  = get_next_line(0);
    if (str[0] == '\n')
        return (0);
    cmd = NULL;
    prev_cmd = NULL;
    pos1 = 0;
    quo = 0;
    while (str[pos1] )
    {
        pos2 = pos1;
        while (!(str[pos2] == '|' && quo == 0 )&& str[pos2])
        {
            if (quo && str[pos2] == '"')
                quo = 0;
            else if (!quo && str[pos2] == '"')
                quo = 1;
            pos2++;
        }
        next_cmd = get_command(str,pos1,pos2,env);
        if (next_cmd -> tokens == NULL)
            return NULL;
        if (cmd == NULL)
            cmd = next_cmd;
        if (prev_cmd)
            prev_cmd -> next = next_cmd;
        prev_cmd = next_cmd;
        if (str[pos2])
            pos1 = pos2+1;
        else
            pos1 = pos2;
    }
    if (!analizador_sintactico(cmd))
        return (NULL);
    free(str);
    return (cmd);
}