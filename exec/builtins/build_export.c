/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 17:01:33 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/23 21:09:32 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	join_export(t_env *env, char *cmd, char **new)
{
	t_env	*node;
	char	*tmp;

	node = env;
	if (check_sign(cmd))
	{
		tmp = new[0];
		new[0] = trim_plus(tmp, "+");
		free(tmp);
		if (!new[0])
			return (1);
		if (!check_export_syntax(new[0]))
		{
			print_err_export(new[0]);
			return (1);
		}
		if (new[1] == 0)
			join_process(new[0], node, new[1], 0);
		else
			join_process(new[0], node, new[1], 1);
		return (1);
	}
	return (0);
}

int	export_exist(t_env *env, char *cmd, char **new)
{
	t_env	*node;
	char	*tmp;

	node = env;
	while (node)
	{
		if (!check_export_syntax(new[0]))
		{
			print_err_export(new[0]);
			return (1);
		}
		else if (!ft_strcmp(new[0], node->name))
		{
			if (!get_env_flag(cmd))
				return (1);
			tmp = node->value;
			node->value = ft_strdup(new[1]);
			node->flag = get_env_flag(cmd);
			free(tmp);
			return (1);
		}
		node = node->next;
	}
	return (0);
}

void	export_not_exist(char *cmd, t_env *env, char **new)
{
	t_env	*last;

	last = malloc(sizeof(t_env));
	last->name = ft_strdup(new[0]);
	last->value = ft_strdup(new[1]);
	last->flag = get_env_flag(cmd);
	last->next = NULL;
	env_add_back(&env, last);
}

int	exporter(char *cmd, t_env *env, char **new)
{
	if (join_export(env, cmd, new))
		return (1);
	if (export_exist(env, cmd, new))
		return (1);
	return (0);
}

void	build_export(char **cmd, t_env *env, int fd)
{
	int		i;
	char	**new;

	if (args_counter(cmd) == 1)
	{
		export_only(env, fd);
		return ;
	}
	i = 1;
	set_exit_stauts(0, SET);
	while (cmd[i])
	{
		new = get_name_and_value(cmd[i]);
		if (!exporter(cmd[i], env, new))
			export_not_exist(cmd[i], env, new);
		free_double_char(new);
		i++;
	}
}
