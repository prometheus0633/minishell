/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 12:05:48 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/23 22:06:17 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	print_envs(t_env *env, int fd)
{
	while (env)
	{
		if (env->flag)
		{
			ft_putstr_fd(env->name, fd);
			ft_putstr_fd("=", fd);
			ft_putstr_fd(env->value, fd);
			ft_putstr_fd("\n", fd);
		}
		env = env->next;
	}
}

void	build_env(t_env *env, int fd)
{
	t_env	*node;

	node = env;
	while (node)
	{
		if (!ft_strcmp("PATH", node->name))
			break ;
		node = node->next;
	}
	if (!node)
	{
		ft_putstr_fd("minishell: env: No such file or directory\n", 2);
		set_exit_stauts(127, SET);
		return ;
	}
	print_envs(env, fd);
}
