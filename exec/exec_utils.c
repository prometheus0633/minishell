/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 18:16:24 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/26 15:49:36 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_files	*get_last_infile(t_files *files)
{
	t_files	*node;
	t_files	*res;

	res = NULL;
	node = files;
	while (node)
	{
		if (node->type == 'h' || node->type == '<')
			res = node;
		node = node->next;
	}
	return (res);
}

t_files	*get_last_outfile(t_files *files)
{
	t_files	*node;
	t_files	*res;

	node = files;
	res = NULL;
	while (node)
	{
		if (node->type == 'a' || node->type == '>')
			res = node;
		node = node->next;
	}
	return (res);
}

int	detect_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp("exit", cmd))
		return (1);
	else if (!ft_strcmp("cd", cmd))
		return (1);
	else if (!ft_strcmp("echo", cmd))
		return (1);
	else if (!ft_strcmp("env", cmd))
		return (1);
	else if (!ft_strcmp("unset", cmd))
		return (1);
	else if (!ft_strcmp("export", cmd))
		return (1);
	else if (!ft_strcmp("pwd", cmd))
		return (1);
	return (0);
}

static void	exec_builtins_helper(t_vars *vars, t_exec *args, int fd_out, int i)
{
	if (!ft_strcmp(vars->cmds[i]->cmd, "unset"))
		build_unset(vars->cmds[i]->cmd_args, &vars->env);
	else if (!ft_strcmp(vars->cmds[i]->cmd, "echo"))
		build_echo(vars->cmds[i]->cmd_args, fd_out);
	else if (!ft_strcmp(vars->cmds[i]->cmd, "env"))
		build_env(vars->env, fd_out);
	else if (!ft_strcmp(vars->cmds[i]->cmd, "exit"))
		build_exit(vars->cmds[i]->cmd_args, vars, args);
	else if (!ft_strcmp(vars->cmds[i]->cmd, "pwd"))
		build_pwd(get_pwd_env(vars->env), vars->env, fd_out);
	else if (!strcmp(vars->cmds[i]->cmd, "export"))
		build_export(vars->cmds[i]->cmd_args, vars->env, fd_out);
	else if (!strcmp(vars->cmds[i]->cmd, "cd"))
		build_cd(vars->cmds[i]->cmd_args, vars->env);
}

void	exec_builtin(t_vars *vars, int i, t_exec *args)
{
	t_files	*outfile;
	int		fd_out;

	fd_out = STDOUT_FILENO;
	outfile = get_last_outfile_2(vars->cmds[i]->files);
	if (outfile && outfile->fd != -1)
		fd_out = outfile->fd;
	if (outfile && outfile->fd == -1)
	{
		perror(outfile->filename);
		return ;
	}
	exec_builtins_helper(vars, args, fd_out, i);
	if (outfile && outfile->fd != -1)
		close(fd_out);
}
