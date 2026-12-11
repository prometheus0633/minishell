/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 14:33:42 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:25:01 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	delimiters_helper(t_tok *vars, char *input, t_token **tokens)
{
	vars->type = redir_tok(&(vars->string), input, &vars->pos);
	tokens[vars->tok_cnt++] = new_token(vars->type, vars->string);
	vars->pos++;
	free(vars->string);
}

void	others_helper(t_tok *vars, char *input, t_token **tokens)
{
	vars->string = others_tok(input, &vars->pos, vars->delimiters);
	tokens[vars->tok_cnt++] = new_token('s', vars->string);
	free(vars->string);
}

void	quotes_helper(char *input, t_tok *vars, t_token **tokens)
{
	vars->string = skip_quotes_tok(input, &vars->pos, vars->delimiters);
	tokens[vars->tok_cnt++] = new_token('s', vars->string);
	free(vars->string);
}

static void	loop_tok(t_tok *vars, t_token **tokens, char *input)
{
	while (input[vars->pos])
	{
		skip_spaces_tok(input, &vars->pos);
		if (!input[vars->pos])
			break ;
		if (ft_strchr("'\"", input[vars->pos]))
		{
			quotes_helper(input, vars, tokens);
			continue ;
		}
		else if (ft_strchr(vars->delimiters, input[vars->pos]))
		{
			vars->string = ft_strdup("");
			if (input[vars->pos] == '>' && input[vars->pos + 1] == '|')
			{
				out_pipe(vars, input, tokens);
				continue ;
			}
			delimiters_helper(vars, input, tokens);
			continue ;
		}
		others_helper(vars, input, tokens);
	}
}

void	tokenizer(char *input, t_token **tokens)
{
	t_tok	vars;

	vars.delimiters = ft_strdup("|<>");
	vars.pos = 0;
	vars.tok_cnt = 0;
	loop_tok(&vars, tokens, input);
	free(vars.delimiters);
	tokens[vars.tok_cnt] = NULL;
}
