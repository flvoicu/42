/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42madrid.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:44:09 by aibanez-          #+#    #+#             */
/*   Updated: 2024/06/10 20:24:40 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL
# define MINISHELL

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <errno.h>
# include <fcntl.h>
# include <stdlib.h>
# include "get_next_line.h"
# include <readline/readline.h>
#include <sys/wait.h>
#include <sys/stat.h>


typedef struct s_pipe
{
	int			in[2];
	int			out[2];
	pid_t		*pid;
}				t_pipe;

typedef struct s_token
{
    char    *value;
    int     type;
	struct s_token	*next;
}	t_token;

typedef struct s_command
{
    char *command;
    t_token *arg;
    t_token *in_file;
    t_token *out_file;
    t_token *tokens;
	struct s_command	*next;
}	t_command;

typedef struct s_minishell
{
    t_command *cmd;
    char    **env;
} t_minishell;


t_token *ft_lstlast(t_token *lst);
void ft_lstadd_back(t_token **lst, t_token *new,int flag);
t_token *tokenizador(char *str,int init,int final,char **env);
int analizador_sintactico(t_command * cmd);
void print_list(t_token *tok);
t_command *parser();
void ft_env(char **env);
int ft_strcmp(const char *s1, const char *s2);
void	ft_putstr_fd(char *s, int fd);
void ft_echo(t_command *cmd,char **env);
char *get_value_env(char *var,char **env);
size_t	ft_strlen(const char *str);
void ft_pwd(char **env,t_command *cmd);
void ft_cd(t_command *cmd,char **env);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
int find_char(char *str,char c);
char	**ft_split(char const *s, char c);
void ft_unset(t_command *cmd,char **env);
int link_list_len(t_token *list);
char	*ft_strjoin2(char const *s1, char const *s2);
int link_list_len(t_token *list);
int ft_pointer_lend(char **pointer);
void ft_export (t_command *cmd);
void free_env(char **env);
int ft_exit(t_minishell *mini, int flag);
char *get_env_name(char *str,int *pos);
void parse_env(t_token *tok, char **env);

int check_double_left_arrow(t_token *tocken,t_command *cmd,int flag);
int check_left_arrow(t_token *tocken,t_command *cmd,int flag);
int check_double_right_arrow(t_token *tocken,t_command *cmd,int flag);
int check_right_arrow(t_token *tocken,t_command *cmd,int flag);

int		ft_com_len(t_command *comm);
char	*ft_strjoin(char const *s1, char const *s2);
int		manage_args(t_pipe *pp, t_minishell *mini);
int		pipex( t_minishell *mini);
char	*check_path(char **name, char **env);

#endif

