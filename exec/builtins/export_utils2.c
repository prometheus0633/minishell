/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 18:10:15 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/23 21:43:24 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

void	export_only(t_env *env, int fd)
{
	char	**arr;
	int		i;

	arr = get_env_tab(env, &i);
	sort_by_ascii(arr, i);
	i = 0;
	while (arr[i])
	{
		print_tool(env, arr[i], fd);
		i++;
		continue ;
	}
	free_double_char(arr);
}

void	print_err_export(char *name)
{
	ft_putstr_fd("export: ", 2);
	ft_putchar_fd('`', 2);
	ft_putstr_fd(name, 2);
	ft_putchar_fd('\'', 2);
	ft_putendl_fd(" : not a valid identifer", 2);
	set_exit_stauts(1, SET);
}

char	*trim_plus(char const *s1, char const *set)
{
	size_t	i;

	i = 0;
	if (!s1)
		return (0);
	if (!set)
		return ((char *)s1);
	while (s1[i] && s1[i] != '+')
		i++;
	if (s1[i] && s1[i + 1] && s1[i + 1] != '=')
	{
		print_err_export((char *)s1);
		return (NULL);
	}
	return (ft_substr(s1, 0, i));
}

void	join_process(char *name, t_env *env, char *value, int flag)
{
	t_env	*node;
	t_env	*last;

	node = env;
	while (node)
	{
		if (!ft_strcmp(name, node->name))
		{
			node->value = ft_strjoin(node->value, value);
			node->flag = 1;
			break ;
		}
		node = node->next;
	}
	if (!node)
	{
		last = malloc(sizeof(t_env));
		last->name = ft_strdup(name);
		last->value = ft_strdup(value);
		last->flag = flag;
		last->next = NULL;
		env_add_back(&env, last);
	}
}

void	print_cases(char *name, char *value, int fd, int flag)
{
	if (flag == 1)
	{
		ft_putstr_fd("declare -x ", fd);
		ft_putstr_fd(name, fd);
		ft_putchar_fd('=', fd);
		ft_putchar_fd('\"', fd);
		ft_putstr_fd(value, fd);
		ft_putendl_fd("\"", fd);
	}
	if (flag == 2)
	{
		ft_putstr_fd("declare -x ", fd);
		ft_putstr_fd(name, fd);
		ft_putchar_fd('=', fd);
		ft_putchar_fd('\"', fd);
		ft_putendl_fd("\"", fd);
	}
	if (flag == 3)
	{
		ft_putstr_fd("declare -x ", fd);
		ft_putendl_fd(name, fd);
	}
}
