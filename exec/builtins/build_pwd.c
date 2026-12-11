/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_pwd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 17:55:23 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/27 17:11:24 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

void	build_pwd(t_env *pwd_fail, t_env *env, int fd)
{
	char	*pwd;

	pwd = getcwd(NULL, 0);
	(void)*env;
	if (!pwd && pwd_fail)
		pwd = ft_strdup(pwd_fail->value);
	if (pwd)
	{
		ft_putstr_fd(pwd, fd);
		write(fd, "\n", 1);
		if (pwd_fail)
		{
			free(pwd_fail->value);
			pwd_fail->value = ft_strdup(pwd);
		}
		free(pwd);
		set_exit_stauts(0, SET);
	}
	else
		error_cmd("getcwd : failed to get current directory .\n", 2);
}
