/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flvoicu <flvoicu@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 13:44:09 by aibanez-          #+#    #+#             */
/*   Updated: 2025/02/17 17:29:16 by flvoicu          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define INPUT 2
# define TRUNCATE 3
# define APPEND 4
# define HEREDOC 5

# define S_QUOT 6
# define D_QUOT 7

# include <string.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <errno.h>
# include <fcntl.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/wait.h>
# include <sys/stat.h>

typedef struct s_pipe
{
	int			in[2];
	int			out[2];
	pid_t		pid;
}				t_pipe;

typedef struct s_token
{
	char			*str;
	int				file_type;
	struct s_token	*next;
}				t_token;

typedef struct s_cmd
{
	char			*cmd;
	t_token			*arg;
	t_token			*in_file;
	t_token			*out_file;
	struct s_cmd	*next;
}				t_cmd;

typedef struct s_parser
{
	char		*str;
	char		**target;
// [0] = -1 | 1 (open || close) && [1] (single || double)
	int			quot[2];
	int			i;
	int			start;
	int			file_type;
	t_cmd		*cmd;
}				t_parser;

typedef struct s_minishell
{
	t_cmd	*cmd;
	char	**env;
	int		last_child;
	int		status;
}				t_minishell;

extern t_minishell	g_mini;

// built-ins
int		ft_env(t_cmd *cmd);
int		ft_pwd(void);
int		ft_export(t_cmd *cmd);
int		ft_unset(t_cmd *cmd);
int		ft_echo(t_cmd *cmd);
int		ft_cd(t_cmd *cmd);
void		ft_exit(int flag);

// mini_utils
void	set_var(t_token *arg);
void	update_var(char *var, char *data);
char	*ft_getenv(char *var, int len);
int		ft_pointer_lend(char **pointer);
void	set_env(char **env);

// itoa atoi
int		check_char(char *str, char c);
char	*ft_itoa(int n);
int		ft_atoi(const char *str);

// utils
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
int		ft_strcmp(const char *s1, const char *s2);
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s1);

// token_utils 
t_token	*init_token(void);
int		token_len(t_token *list);
t_token	*get_last_token(t_token **token);
void	free_token(t_token	*tmp);

// ft_split
char	**ft_split(char const *s, char c);
void	free_error(char **array, int j);

// cmd_utils
t_cmd	*init_cmd(void);
int		cmd_len(t_cmd *cmd);
void	free_cmd(t_cmd **cmd);

// parser
int		parser(char *input);

// parser_utils
void	init_vars(t_parser *vars, char **input);
void	check_input_quots(t_parser *vars);
int		check_str_quots(int *quot, char c);

// args_utils
void	check_vars(t_parser *vars);
void	read_heredoc(char	**target);
void	insert_var(char **str, int *num, char *var);
void	check_line(t_parser vars);

// pipex
void	pipex(void);

// pipex_utils
void	manage_in(t_cmd *cmd, t_pipe *pp);
void	close_pipes(t_pipe *pp);
void	manage_pipe(t_pipe *pp);
void	manage_out(t_cmd *cmd);

// check_path
char	*check_path(char **name, char **env);

#endif
