/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_files.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 18:40:21 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/26 15:45:19 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	input_case(t_ofiles *vars)
{
	vars->tmp = open(vars->node->filename, O_RDONLY);
	if (vars->tmp == -1)
	{
		close_files(vars->fds, vars->files_nbr);
		error_files(vars->node->filename);
		vars->fail = -1;
		return (-1);
	}
	else
	{
		vars->fds[vars->files_nbr++] = vars->tmp;
		vars->node->fd = vars->tmp;
	}
	return (0);
}

static int	output_case(t_ofiles *vars)
{
	vars->tmp = open(vars->node->filename, O_TRUNC | O_CREAT | O_RDWR, 0644);
	if (vars->tmp == -1)
	{
		close_files(vars->fds, vars->files_nbr);
		error_files(vars->node->filename);
		vars->fail = -1;
		return (-1);
	}
	else
	{
		vars->fds[vars->files_nbr++] = vars->tmp;
		vars->node->fd = vars->tmp;
	}
	return (0);
}

static int	append_case(t_ofiles *vars)
{
	vars->tmp = open(vars->node->filename, O_CREAT | O_APPEND | O_RDWR, 0644);
	if (vars->tmp == -1)
	{
		close_files(vars->fds, vars->files_nbr);
		error_files(vars->node->filename);
		vars->fail = -1;
		return (-1);
	}
	else
	{
		vars->fds[vars->files_nbr++] = vars->tmp;
		vars->node->fd = vars->tmp;
	}
	return (0);
}

static void	init_sfile(t_ofiles *vars, t_files *files)
{
	vars->i = 0;
	vars->files_nbr = 0;
	vars->fail = 0;
	vars->files_nbr = count_files(files);
	vars->fds = malloc(sizeof(int) * vars->files_nbr);
	vars->i = 0;
	vars->files_nbr = 0;
	vars->node = files;
}

int	open_files(t_files *files)
{
	t_ofiles	vars;

	init_sfile(&vars, files);
	while (vars.node)
	{
		if (vars.node->type == '<' && input_case(&vars) == -1)
			break ;
		else if (vars.node->type == '>' && output_case(&vars) == -1)
			break ;
		else if (vars.node->type == 'a' && append_case(&vars) == -1)
			break ;
		vars.node = vars.node->next;
	}
	free(vars.fds);
	return (vars.fail);
}
