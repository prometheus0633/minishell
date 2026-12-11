/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 11:04:15 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/20 16:30:16 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	args_counter(char **args)
{
	int	i;

	i = 0;
	while (args[i])
		i++;
	return (i);
}

t_env	*get_pwd_env(t_env *env)
{
	t_env	*node;

	node = env;
	while (node)
	{
		if (!ft_strcmp(node->name, "PWD"))
			return (node);
		node = node->next;
	}
	return (NULL);
}

void	error_cmd(char *str, int code)
{
	write(2, str, ft_strlen(str));
	set_exit_stauts(code, SET);
}

int	check_sign(char *cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '+')
		{
			if (cmd[i + 1] == '=')
				return (1);
		}
		i++;
	}
	return (0);
}
