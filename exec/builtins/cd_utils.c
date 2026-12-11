/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 19:34:01 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:46:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static void	cd_error_1(char *cmd)
{
	ft_putstr_fd("minishell: cd ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": ", 2);
	perror("");
	set_exit_stauts(1, SET);
	free(cmd);
}

static void	cd_error_2(char *tmp, t_env *env)
{
	ft_putstr_fd("minishell: cd ", 2);
	ft_putstr_fd(tmp, 2);
	ft_putstr_fd(": ", 2);
	perror("");
	tmp = ft_strjoin(tmp, "/.");
	change_oldpwd(env);
	oldpwd_failed(env, tmp);
	set_exit_stauts(1, SET);
	free(tmp);
}

static int	cd_alone_helper(t_env *env)
{
	t_env	*node;

	node = env;
	while (node)
	{
		if (!ft_strcmp(node->name, "HOME"))
		{
			if (chdir(node->value))
			{
				error_cmd("failed to change die\n", 1);
				return (1);
			}
			change_oldpwd(env);
			change_pwd(env);
			set_exit_stauts(0, SET);
			return (1);
		}
		node = node->next;
	}
	if (!node)
	{
		error_cmd("cd : HOME not set.\n", 1);
		return (1);
	}
	return (0);
}

int	cd_helper(char *tmp, t_env *env, int flag)
{
	if (flag && access(tmp, F_OK))
	{
		cd_error_2(tmp, env);
		return (1);
	}
	else
	{
		if (chdir(tmp))
		{
			cd_error_1(tmp);
			return (1);
		}
	}
	return (0);
}

int	cd_alone(char **cmd_args, t_env *env)
{
	t_env	*node;
	int		len;

	len = args_counter(cmd_args);
	if (len == 1)
	{
		node = env;
		if (cd_alone_helper(node))
			return (1);
		if (!node)
		{
			error_cmd("cd : HOME not set.\n", 1);
			return (1);
		}
	}
	return (0);
}
