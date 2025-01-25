/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   analizador_sintactico.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/30 21:03:18 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/10 20:25:15 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int ft_error(t_token * tocken)
{
    ft_putstr_fd("Error near to: ",1);
    if (tocken == NULL)
    {
        write(1,"'\\n'\n",6);
        return (0);
    }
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
    tok -> value = ft_strjoin2(new->value,"");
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
    if (tocken == NULL && (flag == 0 || flag == -1))
        return (1);
    else if (tocken == NULL && flag != 0)
        return (ft_error(tocken));
    else if (tocken -> type == 5 && flag == 1)
    {
        cmd -> command = ft_strjoin2(tocken -> value, "");
        return(check_value(tocken -> next,cmd,0));
    }
    else if (tocken -> type == 5 && flag == 0)
    {
        ft_lstadd_back(&cmd -> arg,tocken,0);
        return(check_value(tocken -> next,cmd,0));
    }
    else if ((flag == 0 || flag == -1) && tocken -> type == 1 )
        return (check_left_arrow (tocken -> next,cmd,1));
    else if (tocken -> type == 2  && (flag == 0 || flag == -1))
        return (check_right_arrow(tocken -> next,cmd,1));
    else if ((flag == 0 || flag == -1) && tocken -> type == 4 )
        return (check_double_left_arrow (tocken -> next,cmd,1));
    else if (tocken -> type == 3  && (flag == 0 || flag == -1))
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
        return (check_value(tocken -> next,cmd,-1));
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
        return (check_value(tocken -> next,cmd,-1));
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
        return (check_value(tocken -> next , cmd, -1));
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
        return (check_value(tocken -> next , cmd, -1));
    }
    else
        return (ft_error(tocken));
}

int analizar(t_token *tocken,t_command *cmd)
{
    t_token * cp_token;

    cp_token = tocken;
    if (tocken -> type == 1)
        return (check_left_arrow(cp_token -> next,cmd,2));
    if (tocken -> type == 5)
    {
        cmd -> command = ft_strjoin2(tocken -> value, "");
        return (check_value(cp_token -> next,cmd,0));
    }
    else
        return (ft_error(tocken));
}

int analizador_sintactico(t_command * cmd)
{
    t_command * comm;
    t_token *file;
    t_token *in_file_next;

    comm = cmd;
    while (comm)
    {
        if (!analizar(comm -> tokens,comm))
        {
            return (0);
        }
        comm = comm -> next;
    }
    comm = cmd;
    while (comm)
    {
        if (comm ->out_file && comm ->next)
        {
		        file = ft_lstlast(comm -> out_file);
		        in_file_next = malloc(sizeof(t_token));
		        in_file_next -> value = ft_strjoin2( file ->value,"");
		        in_file_next -> type = file ->type;
		        in_file_next ->next =  NULL;
		        if ( comm -> next -> in_file == NULL)
		        {
			        comm -> next -> in_file = in_file_next;
		        }
		        else
		        {
			        ft_lstadd_back(&comm ->next -> in_file,in_file_next,1);
		        }
        }
        comm = comm -> next;
    }
    return (1);
}