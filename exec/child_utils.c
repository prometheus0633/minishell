/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 16:29:28 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/27 17:56:15 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_files	*get_last_infile_2(t_files *files)
{
	t_files	*node;
	t_files	*last_valid;

	node = files;
	last_valid = NULL;
	while (node)
	{
		if ((node->type == '<' || node->type == 'h')
			&& !(node->filename && !ft_strcmp(node->filename, "/dev/stdin")))
		{
			last_valid = node;
		}
		node = node->next;
	}
	return (last_valid);
}

t_files	*get_last_outfile_2(t_files *files)
{
	t_files	*node;
	t_files	*last_valid;

	node = files;
	last_valid = NULL;
	while (node)
	{
		if ((node->type == '>' || node->type == 'a')
			&& !(node->filename && !ft_strcmp(node->filename, "/dev/stdout")))
		{
			last_valid = node;
		}
		node = node->next;
	}
	return (last_valid);
}

char	**get_path(t_env *env)
{
	char	*str;
	char	**paths;
	t_env	*node;

	str = NULL;
	node = env;
	while (node)
	{
		if (!ft_strcmp("PATH", node->name))
		{
			str = ft_strdup(node->value);
			break ;
		}
		node = node->next;
	}
	if (!str)
		return (0);
	paths = ft_split(str, ':');
	free(str);
	return (paths);
}

char	*search_cmd(char **paths, char *cmd)
{
	int		i;
	char	*command;

	i = 0;
	if (!paths)
		return (NULL);
	while (paths[i])
	{
		command = ft_strdup(paths[i]);
		command = ft_strjoin(command, "/");
		command = ft_strjoin(command, cmd);
		if (!access(command, F_OK))
			return (command);
		free(command);
		i++;
	}
	return (NULL);
}

char	*get_command(char **paths, char *cmd, int *is_dir)
{
	struct stat	pathinfo;

	if (!*cmd)
		return (ft_strdup(""));
	if (ft_strchr(cmd, '/'))
	{
		if (!access(cmd, F_OK))
		{
			stat(cmd, &pathinfo);
			if (S_ISDIR(pathinfo.st_mode))
				*is_dir = -1;
			else if (access(cmd, X_OK) != 0)
				return (ft_strdup(cmd));
			return (ft_strdup(cmd));
		}
		return (NULL);
	}
	return (search_cmd(paths, cmd));
}
