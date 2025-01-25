/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aibanez- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 18:53:05 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/06 18:53:38 by aibanez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char *change_pwv_env(char **env,char *pwd,char *new_route)
{
    char **route1;
    char **route2;
    char *path;
    char *path2;
    char *temp_path;
    int pos1;
    int pos2;

    route1 = ft_split(pwd,'/');
    route2 = ft_split(new_route,'/');
    pos1 = 0;
    path = "";
    while (route2[pos1])
    {
        pos2 = ft_pointer_lend(route1) - 1; 
        if (!ft_strcmp(route2[pos1],".."))
        {
            free(route1[pos2]);
            route1[pos2] = NULL;
            pos2--;
        }
        else if (ft_strcmp(route2[pos1],"."))
        {
            temp_path = path;
            path = ft_strjoin2(path,"/");
            if (!ft_strcmp(path,""))
                free(temp_path);
            temp_path = path;
            path = ft_strjoin2(path,route2[pos1]);
            free(temp_path);
        }
        pos1++;
    }
    pos1 = 0;
    path2 = NULL;
    while(route1[pos1])
    {
        temp_path = path2;
        path2 = ft_strjoin2(path2,"/");
        free(temp_path);
        temp_path = path2;
        path2 = ft_strjoin2(path2,route1[pos1]);
        free(temp_path);
        pos1++;
        exit(1);
    }
    temp_path = path2;
    path2 = ft_strjoin2(path2,path);
    free(temp_path);
    return (path2);
    exit(1);
}


void change_env_paths(t_command *cmd, char **env)
{
    char *pwd;
    char *temp;
    char *old_pwd;
    int pos1;

    pwd = get_value_env("PWD",env);
    if (!pwd)
        return;
    old_pwd = ft_strjoin2("OLDPWD=",pwd);
    pos1 = 0;
    while (env[pos1] && ft_strncmp(env[pos1],"OLDPWD",find_char(env[pos1],'=')) != 0)
		pos1++;
    free(env[pos1]);
    env[pos1] = old_pwd;
    pos1 = 0;
    while (env[pos1] && ft_strncmp(env[pos1],"PWD",find_char(env[pos1],'=')) != 0)
		pos1++;
    temp = pwd;
    pwd = change_pwv_env(env,pwd,cmd -> arg -> value);
    exit(1);
    //free(temp);
    temp = pwd;
    pwd = ft_strjoin2("PWD=",pwd);
    free(temp);
    free(env[pos1]);
    env[pos1] = pwd;
}

void change_absolut_path(t_command *cmd, char **env)
{
    char *pwd;
    char *temp;
    char *old_pwd;
    int pos1;

    pwd = get_value_env("PWD",env);
    if (!pwd)
        return;
    old_pwd = ft_strjoin2("OLDPWD=",pwd);
    pos1 = 0;
    while (env[pos1] && ft_strncmp(env[pos1],"OLDPWD",find_char(env[pos1],'=')) != 0)
		pos1++;
    free(env[pos1]);
    env[pos1] = old_pwd;
    pos1 = 0;
    while (env[pos1] && ft_strncmp(env[pos1],"PWD",find_char(env[pos1],'=')) != 0)
		pos1++;
    temp = pwd;
    pwd = cmd ->arg ->value;
    //free(temp);
    pwd = ft_strjoin2("PWD=",pwd);
    free(env[pos1]);
    env[pos1] = pwd;
}
void ft_cd(t_command *cmd,char **env)
{
    if (link_list_len(cmd -> arg) == 0)
        chdir(get_value_env("HOME",env));
    else if (link_list_len(cmd -> arg) != 1)
    {
        write(1,"cd: string not in pwd: ",23);
        ft_putstr_fd(cmd -> arg -> value,1);
        write (1,"\n",1);
        return;
    }
    else if (chdir(cmd -> arg -> value) == -1)
    {
        write(1,"cd: no such file or directory: ",31);
        ft_putstr_fd(cmd -> arg -> value,1);
        write(1,"\n",1);
        return;
    }
    else if( cmd ->arg ->value[0] != '/')
        change_env_paths(cmd,env);
    else
        change_absolut_path(cmd,env);
}