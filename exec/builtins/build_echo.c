/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_echo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 11:01:51 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/20 16:29:40 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	check_n_syntax(char **args, int *flag)
{
	int	i;
	int	j;

	i = 1;
	while (args[i])
	{
		j = 0;
		if (args[i][j] == '-')
		{
			j++;
			while (args[i][j] == 'n')
				j++;
			if (args[i][j] == '\0')
			{
				*flag = 0;
				i++;
				continue ;
			}
		}
		break ;
	}
	return (i);
}

void	build_echo(char **cmd_args, int fd)
{
	int		i;
	char	*str;
	int		flag;

	flag = 1;
	i = 1;
	if (args_counter(cmd_args) == 1)
	{
		write(fd, "\n", 1);
		return ;
	}
	if (!strncmp(cmd_args[i], "-n", 2))
		i = check_n_syntax(cmd_args, &flag);
	while (cmd_args[i])
	{
		str = ft_strdup(cmd_args[i]);
		ft_putstr_fd(str, fd);
		i++;
		if (cmd_args[i])
			write(fd, " ", 1);
		free(str);
	}
	if (flag)
		write(fd, "\n", 1);
	set_exit_stauts(0, SET);
}
