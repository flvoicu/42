/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analizador_sintactico.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/30 21:03:18 by aibanez-          #+#    #+#             */
/*   Updated: 2025/01/25 15:27:47 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int ft_error(t_token * tocken)
{
    ft_putstr_fd("Error near to: ",1);
    ft_putstr_fd(tocken -> value,1);
    ft_putstr_fd("\n",1);
    return (0);
}

t_token *ft_lstlast(t_token *lst)
{
    t_token *nodo;

    nodo = lst;
    while (nodo->next != NULL)
        nodo = nodo->next;
    return (nodo);
}

void ft_lstadd_back(t_token **lst, t_token *new,int flag)
{
    t_token *nodo;
    t_token *tok;

    tok = malloc(sizeof(t_token));
    if (!tok)
        return;
    tok -> value = new -> value;
    tok -> type = flag;
    if (!lst || !new)
        return;
    if (*lst)
    {
        nodo = ft_lstlast(*lst);
        nodo->next = tok;
    }
    else
    {
        *lst = tok;
    }
}

int check_value(t_token *tocken,t_command *cmd, int flag)
{
    if (tocken == NULL && flag == 0)
        return (1);
    else if (tocken == NULL && flag != 0)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 1)
    {
        cmd -> command = tocken -> value;
        return(check_value(tocken -> next,cmd,0));
    }
    else if (tocken -> type == 5 && flag == 0)
    {
        ft_lstadd_back(&cmd -> arg,tocken,0);
        return(check_value(tocken -> next,cmd,0));
    }
    else if (flag == 0 && tocken -> type == 1)
        return (check_left_arrow (tocken -> next,cmd,1));
    else if (tocken -> type == 2  && flag == 0)
        return (check_right_arrow(tocken -> next,cmd,1));
    else if (flag == 0 && tocken -> type == 4 )
        return (check_double_left_arrow (tocken -> next,cmd,1));
    else if (tocken -> type == 3  && flag == 0)
        return (check_double_right_arrow(tocken -> next,cmd,1));
    else
        return (ft_error(tocken));
}

int check_double_left_arrow(t_token *tocken,t_command *cmd,int flag)
{
    if (tocken == NULL)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 2 )
    {
        ft_lstadd_back(&cmd -> in_file,tocken,1);
        return (check_value(tocken -> next,cmd,1) );
    }
    else if (tocken -> type == 5 )
    {
        ft_lstadd_back(&cmd -> in_file,tocken,1);
        return (check_value(tocken -> next,cmd,0));
    }
    else
        return (ft_error(tocken));
}

int check_left_arrow(t_token *tocken,t_command *cmd,int flag)
{
    if (tocken == NULL)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 2 )
    {
        ft_lstadd_back(&cmd -> in_file,tocken,0);
        return (check_value(tocken -> next,cmd,1) );
    }
    else if (tocken -> type == 5 )
    {
        ft_lstadd_back(&cmd -> in_file,tocken,0);
        return (check_value(tocken -> next,cmd,0));
    }
    else
        return (ft_error(tocken));
}

int check_double_right_arrow(t_token *tocken,t_command *cmd,int flag)
{
    if (tocken == NULL)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 2 && cmd -> command == NULL )
    {
        ft_lstadd_back(&cmd -> out_file,tocken,1);
        return (check_value(tocken -> next , cmd, 1));
    }
    else if (tocken -> type == 5 )
    {
        ft_lstadd_back(&cmd -> out_file,tocken,1);
        return (check_value(tocken -> next , cmd, 0));
    }
    else
        return (ft_error(tocken));
}

int check_right_arrow(t_token *tocken,t_command *cmd,int flag)
{
    if (tocken == NULL)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 2 && cmd -> command == NULL)
    {
        ft_lstadd_back(&cmd -> out_file,tocken,0);
        return (check_value(tocken -> next , cmd, 1));
    }
    else if (tocken -> type == 5 )
    {
        ft_lstadd_back(&cmd -> out_file,tocken,0);
        return (check_value(tocken -> next , cmd, 0));
    }
    else
        return (ft_error(tocken));
}

int analizar(t_token *tocken,t_command *cmd)
{
    t_token * cp_token;

    cp_token = tocken;
    if (tocken -> type == 1)
        return (check_right_arrow(cp_token -> next,cmd,2));
    if (tocken -> type == 5)
    {
        cmd -> command = tocken -> value;
        return (check_value(cp_token -> next,cmd,0));
    }
    else
        return (ft_error(tocken));
}

int analizador_sintactico(t_command * cmd)
{
    t_command * cp_cmd;

    cp_cmd = cmd;
    while (cp_cmd)
    {
        if (!analizar(cp_cmd -> tokens,cp_cmd))
            return (0);
        cp_cmd = cp_cmd -> next;
    }
    return (1);
}