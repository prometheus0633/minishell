/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 17:29:58 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 16:26:06 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_prompt(void)
{
	return ("\001\e[45m\002>>>\001\e[0m\e[33m\002 BIG "
		"\001\e[36m\002CHILL \001\e[0m\002>$ ");
}

void	free_all_2(t_main *main)
{
	free(main->input);
	free_tokens(main->tokens);
	free_cmds(main->vars.cmds);
	free_env(main->vars.env);
}

void	free_all(t_main *main, t_exec *args)
{
	free(main->input);
	free_tokens(main->tokens);
	free_cmds(main->vars.cmds);
	free_env(main->vars.env);
	if (args->pids)
		free(args->pids);
	if (args)
		free(args);
}

void	skip_empty_and_vars(t_cmd *cmd)
{
	int	i;
	int	j;

	if (!cmd || !cmd->cmd_args)
		return ;
	i = 0;
	while (cmd->cmd_args[i] && (cmd->cmd_args[i][0] == '\0'
		|| cmd->cmd_args[i][0] == '$'))
	{
		free(cmd->cmd_args[i]);
		i++;
	}
	if (i == 0)
		return ;
	j = 0;
	while (cmd->cmd_args[i])
		cmd->cmd_args[j++] = ft_strdup(cmd->cmd_args[i++]);
	cmd->cmd_args[j] = NULL;
	while (cmd->cmd_args[j])
		free(cmd->cmd_args[j++]);
	if (cmd->cmd_args[0])
	{
		free(cmd->cmd);
		cmd->cmd = ft_strdup(cmd->cmd_args[0]);
	}
}
