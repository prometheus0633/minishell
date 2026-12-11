/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 11:30:22 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:35:52 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	last_infile(t_files *file_list)
{
	t_files	*node;
	t_files	*res;

	res = NULL;
	node = file_list;
	while (node)
	{
		if (node->type == '<')
		{
			if (res)
				res->open = -1;
			res = node;
		}
		node = node->next;
	}
}

void	last_outfile(t_files *file_list)
{
	t_files	*node;
	t_files	*res;

	res = NULL;
	node = file_list;
	while (node)
	{
		if (node->type == 'a' || node->type == '>')
		{
			if (res)
				res->open = -1;
			res = node;
		}
		node = node->next;
	}
}
