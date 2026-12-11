/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/16 16:22:55 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/27 17:47:55 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	dup_util(t_child *child, t_exec *args, t_cmd *command, t_vars *vars)
{
	if (child->infile && child->infile->fd != -1)
	{
		dup2(child->infile->fd, STDIN_FILENO);
		if (child->infile->type == 'h')
			close(child->infile->here_doc_fd[1]);
		close(args->fd_in);
		close(args->fd[0]);
	}
	else if (args->i > 0)
		dup2(args->fd_in, STDIN_FILENO);
	if (args->fd[0] != -1)
		close(args->fd[0]);
	if (child->outfile && child->outfile->fd != -1)
	{
		dup2(child->outfile->fd, STDOUT_FILENO);
		close(args->fd[1]);
	}
	else if (args->cmd_nbr > 1 && args->i != args->cmd_nbr - 1)
		dup2(args->fd[1], STDOUT_FILENO);
	if (detect_builtin(command->cmd))
	{
		(exec_builtin(vars, args->i, args), free_double_char(child->exec_envs));
		(free_all(vars->main, vars->args), exit(set_exit_stauts(0, GET)));
	}
}

void	init(t_child *child, t_cmd *command, t_exec *args, t_vars *vars)
{
	child->paths = NULL;
	child->cmd_path = NULL;
	child->exec_envs = convert_env(vars->env);
	child->infile = get_last_infile_2(command->files);
	child->outfile = get_last_outfile_2(command->files);
	child->is_dir = 0;
	if (!command->cmd)
	{
		free_double_char(child->exec_envs);
		free_all(vars->main, vars->args);
		exit(0);
	}
	dup_util(child, args, command, vars);
	if (!ft_strcmp(command->cmd, "."))
	{
		write(2, "filename argument required.\n", 28);
		free_all(vars->main, vars->args);
		exit(2);
	}
	child->paths = get_path(vars->env);
	child->cmd_path = get_command(child->paths, command->cmd, &child->is_dir);
}

static void	check_path(t_child *child, t_cmd *cmd, t_vars *vars)
{
	if (!child->cmd_path)
	{
		if (ft_strchr(cmd->cmd, '/'))
		{
			write(2, cmd->cmd, ft_strlen(cmd->cmd));
			write(2, ": No such file or directory\n", 29);
		}
		else
		{
			write(2, "command not found: ", 19);
			write(2, cmd->cmd, ft_strlen(cmd->cmd));
			write(2, "\n", 1);
		}
		if (child->paths)
			free_double_char(child->paths);
		free_all(vars->main, vars->args);
		free_double_char(child->exec_envs);
		exit(127);
	}
}

static void	check_dir(t_child *child, t_vars *vars)
{
	if ((*child).is_dir == -1)
	{
		write(2, "is a directory\n", 16);
		if ((*child).paths)
			free_double_char((*child).paths);
		free_all(vars->main, vars->args);
		free_double_char(child->exec_envs);
		if (child->cmd_path)
			free(child->cmd_path);
		exit(126);
	}
}

void	child(t_vars *vars, t_cmd *cmd, t_exec *args)
{
	t_child	child;

	init(&child, cmd, args, vars);
	check_path(&child, cmd, vars);
	check_dir(&child, vars);
	if (!*child.cmd_path)
	{
		if (child.cmd_path)
			free(child.cmd_path);
		if (child.paths)
			free_double_char(child.paths);
		free_all(vars->main, vars->args);
		free_double_char(child.exec_envs);
		exit(0);
	}
	execve(child.cmd_path, cmd->cmd_args, child.exec_envs);
	perror(child.cmd_path);
	if (child.paths)
		free_double_char(child.paths);
	free_all(vars->main, vars->args);
	free_double_char(child.exec_envs);
	exit(126);
}
