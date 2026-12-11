/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_files_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 18:45:47 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:45:41 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	error_files(char *str)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(str, 2);
	write(2, ": ", 3);
	set_exit_stauts(1, SET);
}

void	close_files(int *files, int size)
{
	int	i;

	i = 0;
	while (i < size - 1)
	{
		close(files[size]);
		i++;
	}
}

int	count_files(t_files *files)
{
	int	i;

	i = 0;
	while (files)
	{
		i++;
		files = files->next;
	}
	return (i);
}
