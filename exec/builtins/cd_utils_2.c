/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 11:41:38 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/22 17:52:22 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static void	pwd_failed(t_env *env, char *str)
{
	t_env	*node;
	char	*pwd;
	t_env	*new;

	node = env;
	while (node)
		node = node->next;
	if (!node)
	{
		pwd = ft_strdup(str);
		new = malloc(sizeof(t_env));
		new->name = ft_strdup("PWD");
		new->value = ft_strdup(pwd);
		new->flag = 1;
		new->next = NULL;
		env_add_back(&env, new);
		free(pwd);
		return ;
	}
}

void	oldpwd_failed(t_env *env, char *str)
{
	t_env	*node;
	char	*pwd;
	char	*tmp;

	node = env;
	while (node)
	{
		if (!ft_strcmp(node->name, "PWD"))
		{
			pwd = ft_strdup(str);
			tmp = node->value;
			node->value = ft_strdup(pwd);
			free(tmp);
			free(pwd);
			return ;
		}
		node = node->next;
	}
	if (!node)
		pwd_failed(env, str);
}

void	build_cd_2(char *tmp, char **cmd_args, t_env *env, int flag)
{
	tmp = ft_strdup(cmd_args[1]);
	if (cmd_args[1][0] == '.' && (!cmd_args[1][1] || (!ft_strcmp("./",
					cmd_args[1]))))
	{
		if (get_pwd_env(env))
		{
			flag = 1;
			free(tmp);
			tmp = ft_strdup(get_pwd_env(env)->value);
		}
	}
	if (cd_helper(tmp, env, flag))
		return ;
	(change_oldpwd(env), change_pwd(env), free(tmp));
	set_exit_stauts(0, SET);
}
