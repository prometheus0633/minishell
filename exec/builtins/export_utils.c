/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 17:52:38 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 20:14:27 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	check_export_syntax(char *cmd)
{
	int	i;

	i = 0;
	if (!ft_isalpha(cmd[i]) && cmd[i] != '_')
		return (0);
	i++;
	while (cmd[i])
	{
		if (ft_isalnum(cmd[i]) || cmd[i] == '_')
			i++;
		else
			return (0);
	}
	return (1);
}

void	sort_by_ascii(char **str, int nbr_env)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < nbr_env - 1)
	{
		j = i + 1;
		while (j < nbr_env)
		{
			if (ft_strcmp(str[i], str[j]) > 0)
			{
				tmp = str[i];
				str[i] = str[j];
				str[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	get_env_tab_2(t_env *node, char **arr, int i, int *index)
{
	i = 0;
	while (node)
	{
		if (!ft_strcmp(node->name, "_"))
		{
			node = node->next;
			continue ;
		}
		arr[i] = malloc(sizeof(char) * (ft_strlen(node->name) + 1));
		ft_strlcpy(arr[i], node->name, (ft_strlen(node->name) + 1));
		node = node->next;
		i++;
	}
	arr[i] = NULL;
	*index = i;
}

char	**get_env_tab(t_env *env, int *index)
{
	int		i;
	char	**arr;
	t_env	*node;

	i = 0;
	node = env;
	while (node)
	{
		i++;
		node = node->next;
	}
	arr = malloc(sizeof(char *) * (i));
	node = env;
	get_env_tab_2(node, arr, i, index);
	return (arr);
}

void	print_tool(t_env *env, char *arr, int fd)
{
	t_env	*node;

	node = env;
	while (node && ft_strcmp(node->name, arr))
		node = node->next;
	if (!ft_strcmp(node->name, arr))
	{
		if (ft_strcmp(node->value, "") && node->flag)
			print_cases(node->name, node->value, fd, 1);
		else if (node->flag && !ft_strcmp(node->value, ""))
			print_cases(node->name, node->value, fd, 2);
		else if (!ft_strcmp(node->value, "") && !node->flag)
			print_cases(node->name, node->value, fd, 3);
	}
}
