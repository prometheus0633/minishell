/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envs_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 12:00:51 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/16 16:31:08 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	increase_shell_lvl(t_env *env)
{
	t_env	*node;
	char	*tmp;
	int		n;

	node = env;
	while (node)
	{
		if (!ft_strncmp("SHLVL", node->name, 6))
		{
			tmp = node->value;
			n = ft_atoi(node->value);
			node->value = ft_itoa(n + 1);
			free(tmp);
			return ;
		}
		node = node->next;
	}
}

static void	convert_helper(t_env *env, char **list)
{
	t_env	*node;
	char	*name;
	char	*value;
	int		i;

	node = env;
	i = 0;
	while (node)
	{
		name = ft_strdup(node->name);
		value = ft_strdup(node->value);
		name = ft_strjoin(name, "=");
		list[i] = ft_strjoin(name, value);
		free(value);
		i++;
		node = node->next;
	}
	list[i] = 0;
}

char	**convert_env(t_env *env)
{
	char	**list;
	t_env	*node;
	int		i;

	node = env;
	i = 0;
	while (node)
	{
		i++;
		node = node->next;
	}
	list = malloc(sizeof(char *) * (i + 1));
	convert_helper(env, list);
	return (list);
}
