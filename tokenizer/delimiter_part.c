/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delimiter_part.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 11:10:57 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:24:45 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_pipe(char *input, int *index)
{
	int	i;
	int	temp;

	i = *index;
	if (input[i] == '|')
	{
		temp = i + 1;
		while (input[temp] && is_space(input[temp]))
			temp++;
		if (!input[temp] || input[temp] == '|')
		{
			*index = i;
			return (-1);
		}
	}
	*index = i;
	return (0);
}

int	check_redir_out(char *input, int *index)
{
	int	i;
	int	temp;
	int	start;

	i = *index;
	if (input[i] == '>')
	{
		start = 0;
		temp = i + 1;
		while (input[temp] && is_space(input[temp]))
		{
			temp++;
			start++;
		}
		if (input[temp] == '|' && start != 0)
		{
			*index = i;
			return (-1);
		}
	}
	*index = i;
	return (0);
}

int	check_both_redir(char *input, int *index)
{
	t_redir	vars;

	vars.i = *index;
	if (input[vars.i] == '>' || input[vars.i] == '<')
	{
		vars.cur = input[vars.i];
		if (vars.cur == '>')
			vars.op = '<';
		else
			vars.op = '>';
		vars.tmp = vars.i + 1;
		if (input[vars.tmp] == vars.cur)
			vars.tmp++;
		while (input[vars.tmp] && is_space(input[vars.tmp]))
			vars.tmp++;
		if (!input[vars.tmp] || input[vars.tmp] == vars.cur
			|| input[vars.tmp] == vars.op)
		{
			*index = vars.i;
			return (-1);
		}
	}
	*index = vars.i;
	return (0);
}

int	check_redir_input(char *input, int *index)
{
	int	i;
	int	temp;

	i = *index;
	if (input[i] == '<')
	{
		temp = i + 1;
		while (input[temp] && is_space(input[temp]))
			temp++;
		if (input[temp] == '|')
		{
			*index = i;
			return (-1);
		}
	}
	*index = i;
	return (0);
}

int	delimiter_part(char *input, int *index, int tok_cnt)
{
	int		i;

	i = *index;
	if (input[i] == '|' && tok_cnt == 0)
	{
		*index = i;
		return (-1);
	}
	if (check_pipe(input, index) == -1)
		return (-1);
	if (check_redir_out(input, index) == -1)
		return (-1);
	if (check_both_redir(input, index) == -1)
		return (-1);
	if (check_redir_input(input, index) == -1)
		return (-1);
	return (0);
}
