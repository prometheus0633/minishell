/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 18:06:36 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 18:12:34 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	wait_clean(t_exec *args, int *pids)
{
	int	i;
	int	child_status;

	i = 0;
	while (i < args->cmd_nbr)
	{
		waitpid(pids[i], &child_status, 0);
		i++;
	}
	set_child(0, SET);
	if (WIFEXITED(child_status))
		set_exit_stauts(WEXITSTATUS(child_status), SET);
	else if (WIFSIGNALED(child_status))
		set_exit_stauts(128 + WTERMSIG(child_status), SET);
	if (args->fd_in != -1)
		close(args->fd_in);
	free(pids);
}

void	child_process_supp(t_exec *args, t_vars *vars)
{
	t_files	*node;

	set_child(1, SET);
	if (args->cmd_nbr > 1)
	{
		close(args->fd[1]);
		if (args->fd_in != -1)
			close(args->fd_in);
		args->fd_in = args->fd[0];
	}
	node = vars->cmds[args->i]->files;
	while (node)
	{
		if (node->type == 'h')
		{
			close(node->here_doc_fd[0]);
			close(node->here_doc_fd[1]);
		}
		else if (node->fd != -1)
			close(node->fd);
		node = node->next;
	}
	args->i++;
}

void	valid_child_process(t_vars *vars, t_exec *args)
{
	if (open_files(vars->cmds[args->i]->files))
	{
		error_cmd("error opening files.\n", 1);
		free_all(vars->main, vars->args);
		exit(1);
	}
	child(vars, vars->cmds[args->i], args);
}

void	execve_commands(t_vars *vars, t_exec *args)
{
	int	pid;
	int	*pids;

	args->pids = malloc(sizeof(int) * args->cmd_nbr);
	pids = args->pids;
	while (vars->cmds[args->i])
	{
		if (args->cmd_nbr > 1 && pipe(args->fd) == -1)
		{
			(error_cmd("error pipe.\n", 1), perror(""));
			return ;
		}
		pid = fork();
		pids[args->i] = pid;
		if (pid == -1)
		{
			error_cmd("error fork.\n", 1);
			return ;
		}
		if (pid == 0)
			valid_child_process(vars, args);
		else
			child_process_supp(args, vars);
	}
	wait_clean(args, pids);
}

void	exec(t_vars *vars)
{
	t_exec	*args;

	args = malloc(sizeof(t_exec));
	args->fd[0] = -1;
	args->fd[1] = -1;
	args->cmd_nbr = count_cmds(vars->cmds);
	args->pids = NULL;
	vars->args = args;
	if (open_heredocs(vars->cmds, vars->env, vars) == -1)
		return ;
	else if (check_parent_builtins(args, vars))
		exec_parent_builtins(args, vars);
	else
	{
		args->i = 0;
		args->fd_in = -1;
		execve_commands(vars, args);
	}
	if (args)
		free(args);
}
