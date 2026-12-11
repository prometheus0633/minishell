/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_unset.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 12:47:05 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/20 16:31:18 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	check_unset_syntax(char *cmd)
{
	int	i;
	int	first;

	first = 1;
	if (!cmd)
		return (0);
	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '$')
		{
			i++;
			continue ;
		}
		if (first)
		{
			if (!ft_isalpha(cmd[i]) && cmd[i] != '_')
				return (0);
			first = 0;
		}
		else if (!ft_isalnum(cmd[i]) && cmd[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	error_unset(char *cmd)
{
	ft_putstr_fd("unset: ", 2);
	ft_putchar_fd('`', 2);
	ft_putstr_fd(cmd, 2);
	ft_putchar_fd('\'', 2);
	ft_putendl_fd(" : not a valid identifier", 2);
	set_exit_stauts(1, SET);
}

void	unset_head(t_env **env)
{
	t_env	*node;

	node = *env;
	free(node->name);
	free(node->value);
	*env = node->next;
	free(node);
}

void	unset_list(t_env **env, char *cmd)
{
	t_env	*tmp;
	t_env	*node;

	if (!env || !*env)
		return ;
	node = *env;
	while (node->next)
	{
		if (!strcmp(cmd, node->next->name))
		{
			tmp = node->next;
			node->next = node->next->next;
			free(tmp->name);
			free(tmp->value);
			free(tmp);
			break ;
		}
		node = node->next;
	}
}

void	build_unset(char **cmd, t_env **env)
{
	int		i;
	t_env	*node;

	i = 1;
	set_exit_stauts(0, SET);
	while (cmd[i])
	{
		node = *env;
		if (!check_unset_syntax(cmd[i]))
			error_unset(cmd[i]);
		if (!ft_strcmp(cmd[i], node->name))
			unset_head(env);
		else
			unset_list(env, cmd[i]);
		i++;
	}
}
