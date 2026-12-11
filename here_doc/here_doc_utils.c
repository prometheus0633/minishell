/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 00:37:07 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 18:20:43 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	hdoc_signal(int sig)
{
	if (sig == SIGINT)
		exit(130);
}

void	write_hdoc(char **arr, int fd)
{
	int	i;
	int	res;

	i = 0;
	while (arr[i])
	{
		res = write(fd, arr[i], ft_strlen(arr[i]));
		if (res == -1)
		{
			error_cmd("can't write in a pip.\n", 1);
			return ;
		}
		write(fd, "\n,", 1);
		i++;
	}
}
