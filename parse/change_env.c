/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_env.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aibanez- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 11:38:43 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 11:38:49 by aibanez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../minishell.h"

void change_value(char *value, char *env_value, int lend,char *new_value)
{
    int pos;
    int pos2;
    int pos3;
    int flag;

    pos = 0;
    pos2 = 0;
    flag = 1;
    while (pos < lend)
    {
        if (value[pos] == '$' && flag)
        {
            flag = 0;
            pos3 = 0;
            while (env_value[pos3])
                new_value[pos2++] = env_value[pos3++];
            while(value[pos] != ' ' && value[pos])
                pos++;
        }
        else
            new_value[pos2++] = value[pos++];
    }
    //printf("%s",new_value);
}
char *change_env_value(t_token *tok, char **env)
{
    int pos;
    int pos2;
    char *new_value;
    char *env_value;
    char *env_name;
    int lend;
    
    pos = 0;
    while ( tok -> value[pos] != '$' && tok -> value[pos])
        pos++;
    env_name = get_env_name(tok -> value, &pos);
    env_value = get_value_env(env_name,env);
    if ( env_value == NULL )
        return(NULL);
    lend = ft_strlen(tok -> value)  - ft_strlen(env_name) + ft_strlen(env_value);
    new_value = malloc((lend + 1) * sizeof(char));
    if (new_value == NULL)
        return (NULL);
    new_value[lend] = '\0';
    change_value(tok -> value, env_value, lend,new_value);
    return (new_value);
}   

void parse_env(t_token *tok, char **env)
{
    int pos;
    char *new_value;

    pos = 0;
    new_value = NULL;
    //printf("%s\n",tok -> value);
    while (tok -> value[pos])
    {
        printf("%s",)
        if (tok -> value[pos] == '$' && tok -> value[pos])
        {
            new_value = change_env_value(tok,env);
        }
        if (new_value != NULL)
        {
            //free( tok -> value );

            tok -> value = new_value;
            printf("%s\n",tok->value);
        }
        pos++;
    }
}

