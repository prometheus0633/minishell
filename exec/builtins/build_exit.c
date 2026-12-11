/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 16:25:55 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/25 14:48:28 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

int	check_valid(char **cmd)
{
	int	i;

	i = 0;
	while (cmd[1][i] && (cmd[1][i] == 32 || cmd[1][i] == '\t'))
		i++;
	if (cmd[1][i] == '-' || cmd[1][i] == '+')
		i++;
	while (cmd[1][i])
	{
		if (!ft_isdigit(cmd[1][i]))
			return (0);
		i++;
	}
	return (1);
}

int	check_args(char **str)
{
	if (args_counter(str) > 2)
	{
		ft_putstr_fd("exit\n", 1);
		ft_putstr_fd("exit: too many arguments\n", 2);
		return (0);
	}
	return (1);
}

int	get_exit_status(int nbr)
{
	if (nbr < 0)
		return (256 + (nbr % 256));
	return (nbr % 256);
}

void	build_exit(char **cmd, t_vars *vars, t_exec *args)
{
	int	n;

	if (args_counter(cmd) == 1)
	{
		(ft_putstr_fd("exit\n", 1), free_all(vars->main, args));
		exit(set_exit_stauts(0, GET));
	}
	if (!check_valid(cmd))
	{
		ft_putstr_fd("exit\n", 1);
		ft_putstr_fd("exit: mumeric argument required\n", 2);
		set_exit_stauts(2, SET);
		free_all(vars->main, args);
		exit(set_exit_stauts(0, GET));
	}
	if (!check_args(cmd))
	{
		set_exit_stauts(1, SET);
		return ;
	}
	n = ft_atoi(cmd[1]);
	set_exit_stauts(get_exit_status(n), SET);
	free_all(vars->main, args);
	ft_putstr_fd("exit\n", 1);
	exit(set_exit_stauts(0, GET));
}
