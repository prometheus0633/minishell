/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parent_builtins.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:02:12 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/26 15:47:01 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	exec_parent_export(t_vars *vars, int i)
{
	t_files	*outfile;
	int		fd_out;

	fd_out = STDOUT_FILENO;
	if (open_files(vars->cmds[0]->files))
		return ;
	outfile = get_last_outfile_2(vars->cmds[i]->files);
	if (outfile && outfile->fd != -1)
		fd_out = outfile->fd;
	if (outfile && outfile->fd == -1)
	{
		perror(outfile->filename);
		return ;
	}
	else if (!strcmp(vars->cmds[i]->cmd, "export"))
		build_export(vars->cmds[i]->cmd_args, vars->env, fd_out);
	if (outfile && outfile->fd != -1)
		close(fd_out);
}

void	exec_parent_builtins(t_exec *args, t_vars *vars)
{
	if (!ft_strcmp(vars->cmds[0]->cmd, "cd"))
		build_cd(vars->cmds[0]->cmd_args, vars->env);
	else if (!ft_strcmp(vars->cmds[0]->cmd, "exit"))
		build_exit(vars->cmds[0]->cmd_args, vars, args);
	else if (!ft_strcmp(vars->cmds[0]->cmd, "unset"))
		build_unset(vars->cmds[0]->cmd_args, &vars->env);
	else if (!ft_strcmp(vars->cmds[0]->cmd, "export"))
		exec_parent_export(vars, 0);
}

int	check_parent_builtins(t_exec *args, t_vars *vars)
{
	char	*cmd;

	if (args->cmd_nbr != 1 || !vars->cmds[0]->cmd)
		return (0);
	cmd = vars->cmds[0]->cmd;
	return (!ft_strcmp(cmd, "cd") || !ft_strcmp(cmd, "exit") || !ft_strcmp(cmd,
			"unset") || !ft_strcmp(cmd, "export"));
}
