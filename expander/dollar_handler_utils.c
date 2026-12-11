/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_handler_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 17:03:32 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:29:08 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	dollar_cleaner(t_dollar *vars, t_exp *exp, int token_index,
		int *new_index)
{
	while (vars->j < vars->size)
	{
		vars->new_tokens[vars->j] = new_token(exp->tokens[token_index]->type,
				exp->tokens[token_index]->value);
		vars->j++;
		token_index++;
	}
	vars->new_tokens[vars->j] = 0;
	if (vars->skip[0])
		*new_index += vars->k_split - 1;
	vars->j = 0;
	free_double_char(vars->split);
	free(vars->skip);
	free_double(exp->tokens);
	exp->tokens = dup_tokens(vars->new_tokens);
	free_double(vars->new_tokens);
}

void	its_empty(char **new_token_value, t_dollar *vars)
{
	*new_token_value = ft_strjoin(*new_token_value, vars->skip);
	vars->new_tokens[vars->j] = new_token('s', *new_token_value);
	vars->j++;
}

void	its_full(t_dollar *vars, char **new_token_value)
{
	vars->k_split = 0;
	if (vars->split_size == 1)
	{
		*new_token_value = ft_strjoin(*new_token_value,
				vars->split[vars->k_split]);
		vars->new_tokens[vars->j] = new_token('s', *new_token_value);
		vars->k_split++;
		vars->j++;
	}
	else if (vars->split_size > 1)
	{
		*new_token_value = ft_strjoin(*new_token_value,
				vars->split[vars->k_split]);
		vars->new_tokens[vars->j] = new_token('s', *new_token_value);
		vars->j++;
		vars->k_split = 0;
		while (++vars->k_split < vars->split_size)
		{
			vars->new_tokens[vars->j] = new_token('s',
					vars->split[vars->k_split]);
			vars->j++;
		}
		free(*new_token_value);
		*new_token_value = ft_strdup(vars->split[vars->k_split - 1]);
	}
}
