/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_cd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 19:32:08 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/25 09:40:35 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static void	pwd_helper(t_env *env)
{
	t_env	*node;
	char	*pwd;
	t_env	*new;

	node = env;
	while (node)
		node = node->next;
	if (!node)
	{
		pwd = getcwd(NULL, 0);
		if (pwd)
		{
			new = malloc(sizeof(t_env));
			new->name = ft_strdup("PWD");
			new->value = ft_strdup(pwd);
			new->flag = 1;
			new->next = NULL;
			env_add_back(&env, new);
			return ;
		}
	}
}

static void	oldpwd_helper(t_env *env)
{
	t_env	*node;
	t_env	*pwd;
	t_env	*new;

	node = env;
	while (node)
		node = node->next;
	if (!node)
	{
		pwd = get_pwd_env(env);
		if (pwd)
		{
			new = malloc(sizeof(t_env));
			new->name = ft_strdup("OLDPWD");
			new->value = ft_strdup(pwd->value);
			new->flag = 1;
			new->next = NULL;
			env_add_back(&env, new);
			return ;
		}
	}
}

void	change_pwd(t_env *env)
{
	t_env	*node;
	char	*pwd;
	char	*tmp;

	node = env;
	while (node)
	{
		if (!ft_strcmp(node->name, "PWD"))
		{
			pwd = getcwd(NULL, 0);
			if (pwd)
			{
				tmp = node->value;
				node->value = ft_strdup(pwd);
				free(tmp);
				free(pwd);
				return ;
			}
		}
		node = node->next;
	}
	if (!node)
		pwd_helper(env);
}

void	change_oldpwd(t_env *env)
{
	t_env	*node;
	t_env	*pwd;
	char	*tmp;

	node = env;
	while (node)
	{
		if (!ft_strcmp(node->name, "OLDPWD"))
		{
			pwd = get_pwd_env(env);
			if (pwd)
			{
				tmp = node->value;
				node->value = ft_strdup(pwd->value);
				free(tmp);
				return ;
			}
		}
		node = node->next;
	}
	if (!node)
		oldpwd_helper(env);
}

void	build_cd(char **cmd_args, t_env *env)
{
	int		flag;
	char	*tmp;

	flag = 0;
	tmp = NULL;
	if (args_counter(cmd_args) > 2)
	{
		ft_putstr_fd("minishell:cd: too many arguments\n", 2);
		set_exit_stauts(1, SET);
		return ;
	}
	if (cd_alone(cmd_args, env))
		return ;
	else
		build_cd_2(tmp, cmd_args, env, flag);
}
