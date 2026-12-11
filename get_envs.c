/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_envs.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:34:58 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 18:57:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_flag(char **res, char *str, int len)
{
	char	*tmp;

	res[1] = ft_strdup(&str[len + 1]);
	tmp = res[1];
	res[1] = ft_strtrim(tmp, "'\"");
	free(tmp);
}

int	get_env_flag(char *cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '=')
			return (1);
		i++;
	}
	return (0);
}

char	**get_name_and_value(char *str)
{
	char	**res;
	int		len;
	int		flag;

	len = 0;
	flag = 0;
	res = malloc(sizeof(char *) * 3);
	if (!res)
		return (NULL);
	while (str[len])
	{
		if (str[len] == '=' && ft_strcmp(&str[len], ""))
		{
			flag = 1;
			break ;
		}
		len++;
	}
	res[0] = ft_substr(str, 0, len);
	if (flag)
		handle_flag(res, str, len);
	else
		res[1] = ft_strdup("");
	res[2] = NULL;
	return (res);
}

void	env_add_back(t_env **node, t_env *data)
{
	t_env	*temp;

	if (*node)
	{
		temp = *node;
		while (temp->next)
			temp = temp->next;
		temp->next = data;
	}
	else
		*node = data;
}

t_env	*cpy_env_vars(char **env)
{
	t_env	*new;
	t_env	*node;
	char	**tmp;
	int		i;

	new = NULL;
	i = 0;
	while (env[i])
	{
		node = malloc(sizeof(t_env));
		tmp = get_name_and_value(env[i]);
		node->name = ft_strdup(tmp[0]);
		node->value = ft_strdup(tmp[1]);
		node->flag = get_env_flag(env[i]);
		free_double_char(tmp);
		node->next = NULL;
		env_add_back(&new, node);
		i++;
	}
	return (new);
}
