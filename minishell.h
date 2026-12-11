/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:22:04 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/26 15:53:55 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <termios.h>
# include <sys/wait.h>
# include <unistd.h>

//***************MACROS********************* */

# define SET true
# define GET false

# ifndef ECHOCTL
#  define ECHOCTL 0001000
# endif

//***************STRUCTS******************* */

typedef struct s_main	t_main ;
typedef struct s_exec	t_exec ;

typedef struct s_exquote
{
	char			*skip;
	char			*old;
	char			*tmp;
	int				i;
	int				start;
	int				len;
}					t_exquote;

typedef struct s_redir
{
	int				i;
	int				tmp;
	char			cur;
	char			op;
}					t_redir;

typedef struct s_wc
{
	int				pos_inp; // the position in the input
	int				tok_cnt; // the token counter
	char			*delimiter;
}					t_wc;

typedef struct s_tok // Used during tokenization of the input string
{
	int				pos;
	char			quote;
	char			type;
	char			*string;
	char			*delimiters;
	int				tok_cnt;
}					t_tok;

typedef struct s_help // its used for tokenizer_utils
{
	char	quote;
	char	*string;
	int		i;
}					t_help;

typedef struct s_token
{
	char			type;
	char			*value;
}					t_token;

typedef struct s_env
{
	char			*name;
	char			*value;
	int				flag;
	struct s_env	*next;

}					t_env;

typedef struct s_dollar // for the dollar case in expansion
{
	char	*skip;
	char	**split;
	t_token	**new_tokens;
	int		i;
	int		len;
	int		start;
	int		tok_size;
	int		split_size;
	int		j;
	int		size;
	int		k_split;
	int		token_index;
}					t_dollar;

typedef struct s_exp // the expander
{
	t_env	*env;
	t_token	**tokens;
	int		i;
	int		j;
	char	*new_token;
	char	*string;
	int		new_index;
	t_token	**t_tokens;
	char	*temp;
}					t_exp;

typedef struct s_files
{
	char			*filename;
	char			type;
	char			*del;
	int				fd;
	struct s_files	*next;
	int				open;
	int				expand;
	int				here_doc_fd[2];
}					t_files;

typedef struct s_cmd
{
	char			*cmd;
	char			**cmd_args;
	t_files			*files;
}					t_cmd;

typedef struct s_vars
{
	t_env			*env;
	t_cmd			**cmds;
	t_main			*main;
	t_exec			*args;
}					t_vars;

typedef struct s_ext
{
	int				i;
	t_cmd			**commands;
	int				nbr;
	int				j;
}					t_ext;

typedef struct s_here_doc
{
	int				i;
	char			*str;
	char			*doc_index;
	char			**arr;
	int				pid;
	int				status;
}					t_here_doc;

typedef struct s_exec
{
	int				cmd_nbr;
	int				fd_in;
	int				i;
	int				fd[2];
	int				*pids;
}					t_exec;

typedef struct s_child
{
	char			**paths;
	char			**exec_envs;
	int				is_dir;
	char			*cmd_path;
	t_files			*infile;
	t_files			*outfile;
}					t_child;

typedef struct s_ofiles
{
	int				i;
	t_files			*node;
	int				files_nbr;
	int				*fds;
	int				tmp;
	int				fail;
	char			*expand;
}					t_ofiles;

typedef struct s_main
{
	t_token			**tokens;
	t_cmd			**cmds;
	t_vars			vars;
	char			*input;
	int				size;
	char			*new_input;
}					t_main;

//********************FUNCTIONS*************** */

//----------------EXIT_STATUS--------------//

int					set_exit_stauts(int value, bool set);
int					set_herdoc(int value, bool set);
int					set_readline(int value, bool set);
int					set_child(int value, bool set);

//----------------TOKEINIZER--------------//

void				tokenizer(char *input, t_token **tokens);
void				init_vars(t_wc *vars);
int					delimiter_part(char *input, int *index, int tok_cnt);
int					word_counter(char *input);
int					count_the_rest(char *input, char *delimiters, int *index);
void				skip_spaces_tok(char *input, int *index);
char				*skip_quotes_tok(char *input, int *index, char *delimiters);
t_token				*new_token(char type, char *value);
void				out_pipe(t_tok *vars, char *input, t_token **tokens);
void				append_and_increment(char **string, char c, int *index);
void				append_character(char **string, char c);
char				redir_tok(char **string, char *input, int *index);
char				*others_tok(char *input, int *index, char *delimiters);

//----------------  EXPANDER --------------//

void				expander(t_token ***tokens, t_env *env);
void				expand_variables(t_exp *exp);
void				handle_dollar(t_exp *exp);
char				*get_env(char *string, t_env *env);
void				extract_everything(char *string, t_dollar *vars, int *index,
						t_exp *exp);
void				its_empty(char **new_token_value, t_dollar *vars);
void				its_full(t_dollar *vars, char **new_token_value);
void				dollar_cleaner(t_dollar *vars, t_exp *exp, int token_index,
						int *new_index);
void				inside_quotes(int tok_index, t_exp *exp);

//----------------  EXTRACTION------------//

t_cmd				**extract(t_token **tokens, t_env *env);
char				*clean_cmd(char *str, t_env *env);
char				*tilde_expander(char *string, t_env *env);
char				**append_str(char **arr, char *str);
void				last_outfile(t_files *file_list);
void				last_infile(t_files *file_list);
t_files				*allocate_files(t_token **tokens, int *index,
						t_files *file_list, t_env *env);

//--------------- HERE_DOC---------------//

int					open_heredocs(t_cmd **cmd, t_env *env, t_vars *vars);
void				expand_hdoc(char **str, t_env *env);
void				write_hdoc(char **arr, int fd);
void				hdoc_signal(int sig);

//----------------  EXECUTION   --------------//
void				exec(t_vars *vars);
int					count_cmds(t_cmd **cmds);
int					detect_builtin(char *cmd);
void				exec_builtin(t_vars *vars, int i, t_exec *args);
int					count_files(t_files *files);
int					open_files(t_files *files);
void				close_files(int *files, int size);
void				error_files(char *str);
t_files				*get_last_infile(t_files *files);
t_files				*get_last_outfile(t_files *files);
t_files				*get_last_outfile_2(t_files *files);
t_files				*get_last_infile_2(t_files *files);
char				**get_path(t_env *env);
char				*search_cmd(char **paths, char *cmd);
char				*get_command(char **paths, char *cmd, int *is_dir);
void				child(t_vars *vars, t_cmd *cmd, t_exec *args);
void				dup_util(t_child *child, t_exec *args,
						t_cmd *command, t_vars *vars);
int					check_parent_builtins(t_exec *args, t_vars *vars);
void				exec_parent_builtins(t_exec *args, t_vars *vars);

//----------------   UTILS   -------------//

char				*get_prompt(void);
int					is_space(char c);
int					is_quote(char c);
int					ft_strcmp(const char *s1, const char *s2);
int					if_last_pipe(char *str);
t_token				**dup_tokens(t_token **tokens);
void				free_double_char(char **str);
void				free_double(t_token **str);
void				free_tokens(t_token **tokens);
void				free_env(t_env *env);
void				free_cmds(t_cmd **commands);
char				**get_name_and_value(char *str);
void				skip_empty_and_vars(t_cmd *cmd);
void				error_cmd(char *str, int code);
t_env				*get_pwd_env(t_env *env);
void				free_all(t_main *main, t_exec *args);

//----------------  ENVS      -------------//

t_env				*cpy_env_vars(char **env);
void				increase_shell_lvl(t_env *env);
char				**convert_env(t_env *env);
int					get_env_flag(char *cmd);
void				env_add_back(t_env **node, t_env *data);

//----------------  BUILTINS    -------------//

void				build_env(t_env *env, int fd);
void				build_unset(char **cmd, t_env **env);
void				build_echo(char **cmd_args, int fd);
void				build_exit(char **cmd, t_vars *vars, t_exec *args);
void				build_pwd(t_env *pwd_fail, t_env *env, int fd);
void				build_cd(char **cmd_args, t_env *env);
void				build_export(char **cmd, t_env *env, int fd);

//---------------	SIGNALS		-------------//

void				sig_handler(void);

#endif
