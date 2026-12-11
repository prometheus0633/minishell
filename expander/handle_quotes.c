/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 14:46:36 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:31:56 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	expand_single_dollar(char *string, t_exp *exp, int *index,
		t_exquote *vars)
{
	vars->skip = get_env("$", exp->env);
	if (string[vars->i] == '$')
		*index = vars->i + 1;
	else
		*index = vars->i;
}

static void	expand_variable_name(char *string, t_exquote *vars, t_exp *exp,
		int *index)
{
	while (string[vars->i] && !is_space(string[vars->i])
		&& !is_quote(string[vars->i]) && string[vars->i] != '$'
		&& (ft_isalnum(string[vars->i]) || string[vars->i] == '?'
			|| string[vars->i] == '_'))
	{
		vars->len++;
		if (vars->i == *index + 1 && ft_isdigit(string[vars->i]))
		{
			vars->i++;
			break ;
		}
		if (string[vars->i] == '?')
		{
			vars->i++;
			break ;
		}
		vars->i++;
	}
	vars->skip = ft_substr(string, vars->start, vars->len);
	*index = vars->i;
	vars->tmp = vars->skip;
	vars->skip = get_env(vars->tmp, exp->env);
	free(vars->tmp);
}

void	inside_quotes(int tok_index, t_exp *exp)
{
	t_exquote	vars;

	vars.skip = NULL;
	vars.i = exp->i + 1;
	vars.start = vars.i;
	vars.len = 0;
	if (exp->string[vars.i] == '$')
		expand_single_dollar(exp->string, exp, &exp->i, &vars);
	else
		expand_variable_name(exp->string, &vars, exp, &exp->i);
	exp->new_token = ft_strjoin(exp->new_token, vars.skip);
	free(vars.skip);
	vars.old = exp->tokens[tok_index + exp->new_index]->value;
	exp->tokens[tok_index + exp->new_index]->value = ft_strdup(exp->new_token);
	free(vars.old);
}
