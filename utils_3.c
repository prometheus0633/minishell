/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 16:32:32 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:40:12 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_cmds(t_cmd **cmds)
{
	int	i;

	i = 0;
	while (cmds[i])
		i++;
	return (i);
}

void	free_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		free(env->name);
		free(env->value);
		free(env);
		env = tmp;
	}
}

static void	free_files(t_files *files)
{
	t_files	*node;

	while (files)
	{
		node = files;
		if (files->del)
			free(files->del);
		if (files->filename)
			free(files->filename);
		files = files->next;
		free(node);
	}
}

void	free_cmds(t_cmd **commands)
{
	int	i;

	i = 0;
	while (commands[i])
	{
		if (commands[i]->cmd)
			free(commands[i]->cmd);
		if (commands[i]->cmd_args)
			free_double_char(commands[i]->cmd_args);
		if (commands[i]->files)
			free_files(commands[i]->files);
		free(commands[i]);
		i++;
	}
	free(commands);
}
