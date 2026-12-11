/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 11:16:13 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/22 17:09:15 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	add_before_dollar(t_exp *exp)
{
	while (exp->string[exp->i] && exp->string[exp->i] != '$'
		&& !is_quote(exp->string[exp->i]))
	{
		append_character(&exp->new_token, exp->string[exp->i]);
		exp->i++;
	}
}

void	double_quotes_handler(t_exp *exp)
{
	append_character(&exp->new_token, exp->string[exp->i]);
	exp->i += 1;
	while (exp->string[exp->i] && exp->string[exp->i] != '\"')
	{
		if (exp->string[exp->i] == '$')
		{
			if (exp->string[exp->i + 1] == '"' || is_space(exp->string[exp->i
						+ 1]))
			{
				append_character(&exp->new_token, '$');
				exp->i++;
			}
			else
				inside_quotes(exp->j, exp);
		}
		else
		{
			append_character(&exp->new_token, exp->string[exp->i]);
			exp->i++;
		}
	}
	append_character(&exp->new_token, exp->string[exp->i]);
	exp->i++;
}

static void	single_quotes_handler(t_exp *exp)
{
	append_character(&exp->new_token, exp->string[exp->i]);
	exp->i++;
	while (exp->string[exp->i] && exp->string[exp->i] != '\'')
	{
		append_character(&exp->new_token, exp->string[exp->i]);
		exp->i++;
	}
	append_character(&exp->new_token, exp->string[exp->i]);
	exp->i++;
}

static void	clean_toks(t_exp *exp)
{
	exp->temp = exp->tokens[exp->j + exp->new_index]->value;
	exp->tokens[exp->j + exp->new_index]->value = ft_strdup(exp->new_token);
	free(exp->temp);
}

void	expand_variables(t_exp *exp)
{
	while (exp->string[0])
	{
		exp->i = 0;
		add_before_dollar(exp);
		if (exp->string[exp->i] == '$')
		{
			handle_dollar(exp);
		}
		else if (exp->string[exp->i] == '\"')
			double_quotes_handler(exp);
		else if (exp->string[exp->i] == '\'')
			single_quotes_handler(exp);
		if (!exp->string[exp->i] && ft_strcmp(exp->tokens[exp->j
					+ exp->new_index]->value, exp->new_token))
		{
			clean_toks(exp);
			break ;
		}
		exp->string += exp->i;
	}
}
