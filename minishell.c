/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aibanez- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 14:26:07 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/05 14:26:09 by aibanez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	cont;

	cont = 0;
	if (dstsize == 0)
		return (ft_strlen((char *)src));
	while (cont < (dstsize - 1) && src[cont] != '\0')
	{
		dst[cont] = src[cont];
		cont++;
	}
	dst[cont] = '\0';
	return (ft_strlen((char *)src));
}

char **cp_env(char **env)
{
    int lend;
    int pos1;
    char **new_env;

    lend = ft_pointer_lend(env);
    new_env = malloc((lend + 1) * sizeof(char *));
    new_env[lend] = NULL;
    pos1 = 0;
    while (pos1 < lend)
    {
        new_env[pos1] = malloc((ft_strlen(env[pos1]) + 1) * sizeof(char));
        ft_strlcpy(new_env[pos1],env[pos1],ft_strlen(env[pos1])+1);
        pos1++;
    }
    return (new_env);
}

void pritn_struct(t_command *comm)
{
    printf("comando: \n");
    printf("%s\n",comm -> command);
    printf("infiles:\n");
    print_list(comm ->out_file);
    
}
int main (int argc, char **argv,char  **envp)
{
    int pos;
    t_minishell mini;

    pos = 0;
    mini.env = cp_env(envp);
    //while (1)
    //{
        write(1,"minishell % ",13);
        mini.cmd = parser(mini.env);
        printf("aaaaaa\n");

        pritn_struct(mini.cmd);
        /*if ( mini.cmd)
        {
            //printf("%p\n",mini.cmd -> next);
            */if (mini.cmd && !ft_strcmp(mini.cmd  -> command, "cd"))
                ft_cd(mini.cmd,mini.env);/*
            else if (mini.cmd && !ft_strcmp(mini.cmd -> command, "env"))
                ft_env(mini.env);
            else if (mini.cmd && !ft_strcmp(mini.cmd -> command,"unset"))
                ft_unset(mini.cmd,mini.env);
            else if (mini.cmd && !ft_strcmp(mini.cmd -> command,"exit"))
                ft_exit(&mini,1);
            else*/
                pipex(&mini);
        //}
        //ft_exit(&mini,-1);
        //pos++;
    //}
    ft_exit(&mini,1);
}