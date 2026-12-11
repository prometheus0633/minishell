/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dollar_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:35:36 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/22 17:31:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	extract_everything(char *string, t_dollar *vars, int *index, t_exp *exp)
{
	char	*tmp;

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
	tmp = vars->skip;
	vars->skip = get_env(tmp, exp->env);
	free(tmp);
}

void	ready_for_exp(t_exp *exp, t_dollar *vars, int tok_index)
{
	vars->tok_size = 0;
	while (exp->tokens[vars->tok_size])
		vars->tok_size++;
	vars->j = 0;
	vars->split = ft_split(vars->skip, ' ');
	while (vars->split[vars->j])
		vars->j++;
	vars->split_size = vars->j;
	if (vars->skip[0] == 0)
		vars->j = 1;
	vars->new_tokens = malloc(sizeof(t_token *) * (vars->tok_size + vars->j));
	if (!vars->new_tokens)
		return ;
	vars->size = vars->tok_size + vars->j - 1;
	vars->j = 0;
	while (vars->j < tok_index)
	{
		vars->new_tokens[vars->j] = new_token(exp->tokens[vars->j]->type,
				exp->tokens[vars->j]->value);
		vars->j++;
	}
}

static void	handle_eof_dollar(t_dollar *vars, t_exp *exp, char *string,
		int *index)
{
	vars->skip = get_env("$", exp->env);
	if (string[vars->i] == '$')
		*index = vars->i + 1;
	else
		*index = vars->i;
}

void	handle_dollar(t_exp *exp)
{
	t_dollar	vars;

	vars.skip = NULL;
	vars.new_tokens = NULL;
	vars.i = exp->i + 1;
	vars.start = vars.i;
	vars.len = 0;
	if (exp->string[vars.i] == '$' || !exp->string[vars.i])
		handle_eof_dollar(&vars, exp, exp->string, &exp->i);
	else
		extract_everything(exp->string, &vars, &exp->i, exp);
	ready_for_exp(exp, &vars, exp->j);
	if (vars.skip[0] == 0)
		its_empty(&exp->new_token, &vars);
	else
		its_full(&vars, &exp->new_token);
	vars.token_index = exp->j + 1;
	dollar_cleaner(&vars, exp, vars.token_index, &exp->new_index);
}
