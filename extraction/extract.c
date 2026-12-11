/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 11:14:02 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:34:54 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	get_cmds_nbr(t_token **tokens)
{
	int	i;
	int	nbr;

	i = 0;
	nbr = 1;
	while (tokens[i])
	{
		if (tokens[i]->type == '|')
			nbr++;
		i++;
	}
	return (nbr);
}

static void	init_cmds(t_ext *vars)
{
	int	i;

	i = 0;
	while (i < vars->nbr)
	{
		vars->commands[i] = malloc(sizeof(t_cmd));
		vars->commands[i]->cmd = NULL;
		vars->commands[i]->cmd_args = malloc(sizeof(char *));
		vars->commands[i]->cmd_args[0] = NULL;
		vars->commands[i]->files = NULL;
		i++;
	}
}

static void	check_command(t_ext *vars, t_token **tokens, t_env *env)
{
	char	*tmp;

	if (vars->commands[vars->j]->cmd == NULL)
	{
		tmp = clean_cmd(tokens[vars->i]->value, env);
		vars->commands[vars->j]->cmd = ft_strdup(tmp);
		free(tmp);
	}
	tmp = clean_cmd(tokens[vars->i]->value, env);
	vars->commands[vars->j]->cmd_args
		= append_str(vars->commands[vars->j]->cmd_args, tmp);
	free(tmp);
	vars->i++;
}

static void	extract_all(t_ext *vars, t_token **tokens, t_env *env)
{
	while (tokens[vars->i])
	{
		if (tokens[vars->i]->type == 's')
			check_command(vars, tokens, env);
		else
		{
			if (tokens[vars->i]->type == '|' || !tokens[vars->i])
			{
				vars->j++;
				if (tokens[vars->i] && tokens[vars->i]->type == '|')
					vars->i++;
				continue ;
			}
			else if (tokens[vars->i]->type == '>'
				|| tokens[vars->i]->type == '<' || tokens[vars->i]->type == 'a'
				|| tokens[vars->i]->type == 'h')
			{
				vars->i++;
				if (tokens[vars->i]->type == 's')
					vars->commands[vars->j]->files = allocate_files(tokens,
							&vars->i, vars->commands[vars->j]->files, env);
			}
		}
	}
}

t_cmd	**extract(t_token **tokens, t_env *env)
{
	t_ext	vars;

	vars.i = 0;
	vars.j = 0;
	vars.nbr = get_cmds_nbr(tokens);
	vars.commands = malloc(sizeof(t_cmd *) * (vars.nbr + 1));
	init_cmds(&vars);
	extract_all(&vars, tokens, env);
	vars.commands[vars.nbr] = 0;
	return (vars.commands);
}
