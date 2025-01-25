/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizador.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:46:38 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/10 20:18:13 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int pass_space(char *str, int *pos)
{
    while (str[*pos])
    {
        if (str[*pos] != ' ' && str[*pos] != '\n')
        {
            return (*pos);
        }
        (*pos)++;
    }
    return (0);
}

int especial_lend(char *str,int pos, int final)
{
    if (pos + 1 < final && ((str[pos] == '<' && str[pos+1] == '<') || (str[pos] == '>' && str[pos+1] == '>')))
        return (2);
    else
        return (1);
}
int get_len(char *str,int pos,int final,t_token *tok)
{
    int lend;
    int quo;
    int flag;

    quo = 0;
    lend = 0;
    if (str[pos] == '>' || str[pos] == '<' || str[pos] == '|')
        return(especial_lend(str,pos,final));
    if (str[pos] == '"')
    {
        quo = 1;
        pos++;
    }
    while (pos < final && str[pos]  &&((str[pos] != ' ' && !quo) || quo))
    {
        pos++;
        lend++;
        if (!quo && (str[pos] == '>' || str[pos] == '<' || str[pos] == '|'))
            return (lend);
        if (str[pos] == '"')
          return (lend);
    }
    if (quo)
    {
        write(1,"open quote\n",12);
        return(0);
    }
    return (lend);
}

char *get_value(char *str,int *pos,int final,t_token *tok)
{
    int quo;
    int lend;
    char *str2;
    int pos2;

    quo = 0;
    lend = get_len(str,*pos,final,tok);
    if (lend == 0)
        return (NULL);
    str2 = malloc(lend+1 * sizeof(char));
    str2[lend] = '\0';
    if (str2 == NULL)
        return (NULL);
    pos2 = 0;
    if (str[*pos] == '"')
        (*pos)++;
    while (pos2 < lend && pos2 < final)
    {
        str2[pos2] = str[*pos];
        (*pos)++;
        pos2++;
    }
    if (str[*pos] == '"')
        (*pos)++;
    return (str2);
}

int ft_strcmp(const char *s1, const char *s2)
{ 
    size_t i;
     i = 0;
    while (s1[i] == s2[i])
    { 
        if (s1[i] == '\0' && s2[i] == '\0')
            return (0);
        i++;
    }
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int choose_types( t_token *nodo)
{
    if (!ft_strcmp("<",nodo->value))
        return (1);
    if (!ft_strcmp(">",nodo->value))
        return (2);
    if (!ft_strcmp(">>",nodo->value))
        return (3);
    if (!ft_strcmp("<<",nodo->value))
        return (4);
    else
        return (5);
}

int get_type(t_token *list)
{
    t_token *nodo;
    int prev;

    nodo = list;
    prev = -1;
    while (nodo)
    {

        nodo->type = choose_types(nodo);
        nodo = nodo -> next;
    }
    return (0);
}

t_token *get_token(int *pos,char *str,int final, char **env)
{
    t_token *tok;
    int pos2;
    int lend;

    tok = malloc(sizeof(t_token));
    if (tok == NULL)
        return (NULL);
    tok->value = get_value(str,pos,final,tok);
    parse_env(tok, env);
    tok -> next = NULL;
    if (tok -> value == NULL)
        return (NULL);
    return (tok);
}

void print_list(t_token *tok)
{
    while (tok)
    {
        printf("value: %s, type: %i\n",tok->value,tok->type);
        tok= tok->next;
    }
}

t_token *tokenizador(char *str,int init,int final,char **env)
{
    int state;
    t_token *tok;
    t_token *prev;
    t_token *l_tok;

    pass_space(str,&init);
    state = 0;
    prev = NULL;
    while (init < final)
    {
        tok = get_token(&init,str,final,env);
        if (tok && tok ->value == NULL)
            return (NULL);
        pass_space(str,&init);
        if (tok == NULL)
            return (0);
        if (!state)
            l_tok = tok;
        if (prev)
            prev ->next = tok;
        prev = tok;
        state = 1;
    }
    get_type(l_tok);
    return (l_tok);
}