/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 11:00:40 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/23 23:42:19 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "../../minishell.h"

//----------------- UTILS ------------------
int		args_counter(char **args);
t_env	*get_pwd_env(t_env *env);
int		check_sign(char *cmd);
void	error_cmd(char *str, int code);

//------------------ ECHO ------------------
void	build_echo(char **cmd_args, int fd);

//------------------ ENV -------------------

void	build_env(t_env *env, int fd);

//------------------ UNSET -------------------
void	build_unset(char **cmd, t_env **env);

//------------------ EXIT --------------------
void	build_exit(char **cmd, t_vars *vars, t_exec *args);

//------------------ EXPORT -------------------
void	build_export(char **cmd, t_env *env, int fd);
void	export_only(t_env *env, int fd);
void	print_cases(char *name, char *value, int fd, int flag);
char	*trim_plus(char const *s1, char const *set);
int		check_export_syntax(char *cmd);
void	print_err_export(char *name);
void	join_process(char *name, t_env *env, char *value, int flag);
char	**get_env_tab(t_env *env, int *index);
void	print_tool(t_env *env, char *arr, int fd);
void	sort_by_ascii(char **str, int nbr_env);

//------------------ CD -----------------------

void	build_cd(char **cmd_args, t_env *env);
void	change_oldpwd(t_env *env);
void	change_pwd(t_env *env);
int		cd_alone(char **cmd_args, t_env *env);
int		cd_helper(char *tmp, t_env *env, int flag);
void	oldpwd_failed(t_env *env, char *str);
void	build_cd_2(char *tmp, char **cmd_args, t_env *env, int flag);

#endif
