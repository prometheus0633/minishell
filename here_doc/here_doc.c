/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 00:27:31 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 18:22:03 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	hdoc_readline(t_here_doc *vars, int index, t_files *node,
		t_env *env)
{
	while (1)
	{
		vars->doc_index = ft_itoa(index);
		vars->doc_index = ft_strjoin(vars->doc_index, "_here_doc> ");
		vars->str = readline(vars->doc_index);
		free(vars->doc_index);
		if (!vars->str)
			break ;
		if (!ft_strcmp(node->del, vars->str))
		{
			free(vars->str);
			break ;
		}
		if (node->expand)
			expand_hdoc(&vars->str, env);
		vars->arr = append_str(vars->arr, vars->str);
		vars->i++;
		free(vars->str);
	}
}

static int	clean_hdoc(t_here_doc *vars)
{
	set_herdoc(1, SET);
	set_child(1, SET);
	waitpid(vars->pid, &vars->status, 0);
	if (WEXITSTATUS(vars->status) == 130)
	{
		set_herdoc(0, SET);
		set_child(0, SET);
		set_exit_stauts(128 + WTERMSIG(vars->status), SET);
		return (-1);
	}
	set_herdoc(0, SET);
	set_child(0, SET);
	return (0);
}

static int	here_doc(t_files *node, int index, t_env *env, t_vars *var)
{
	t_here_doc	vars;

	vars.i = 0;
	vars.pid = fork();
	if (vars.pid == 0)
	{
		signal(SIGINT, hdoc_signal);
		signal(SIGQUIT, SIG_IGN);
		vars.arr = malloc(sizeof(char *));
		vars.arr[0] = NULL;
		hdoc_readline(&vars, index, node, env);
		write_hdoc(vars.arr, node->here_doc_fd[1]);
		free_double_char(vars.arr);
		free_all(var->main, var->args);
		exit(0);
	}
	if (clean_hdoc(&vars) == -1)
		return (-1);
	return (0);
}

static int	open_docs_loop(int *rdline_index, t_files *node,
		t_env *env, t_vars *vars)
{
	int	i;

	i = *rdline_index;
	while (node)
	{
		if (node->type == 'h')
		{
			if (pipe(node->here_doc_fd) == -1)
			{
				error_cmd("can't open pipe for heredoc.\n", 1);
				return (-1);
			}
			node->fd = node->here_doc_fd[0];
			if (here_doc(node, i, env, vars) == -1)
			{
				set_exit_stauts(1, SET);
				return (-1);
			}
			i++;
		}
		node = node->next;
	}
	*rdline_index = i;
	return (0);
}

int	open_heredocs(t_cmd **cmd, t_env *env, t_vars *vars)
{
	t_files	*node;
	int		i;
	int		index;

	i = 0;
	index = 1;
	while (cmd[i])
	{
		node = cmd[i]->files;
		if (open_docs_loop(&index, node, env, vars) == -1)
			return (-1);
		i++;
	}
	return (0);
}
