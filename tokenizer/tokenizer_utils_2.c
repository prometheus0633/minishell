/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 14:50:57 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:26:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*new_token(char type, char *value)
{
	t_token	*token;

	token = (t_token *)malloc(sizeof(t_token));
	token->type = type;
	token->value = ft_strdup(value);
	return (token);
}

void	skip_spaces_tok(char *input, int *index)
{
	int	i;

	i = *index;
	while (input[i] && is_space(input[i]))
		i++;
	*index = i;
}

void	out_pipe(t_tok *vars, char *input, t_token **tokens)
{
	free(vars->string);
	vars->string = malloc(sizeof(char) * 2);
	vars->string[0] = input[vars->pos];
	vars->string[1] = '\0';
	tokens[vars->tok_cnt++] = new_token(input[vars->pos], vars->string);
	vars->pos += 2;
	free(vars->string);
}

char	*others_tok(char *input, int *index, char *delimiters)
{
	char	*string;
	int		i;
	char	quote;

	i = *index;
	string = ft_strdup("");
	while (input[i] && !ft_strchr(delimiters, input[i]) && !is_space(input[i]))
	{
		if (ft_strchr("'\"", input[i]))
		{
			quote = input[i];
			append_and_increment(&string, input[i], &i);
			while (input[i] && input[i] != quote)
				append_and_increment(&string, input[i], &i);
			append_and_increment(&string, input[i], &i);
			continue ;
		}
		append_and_increment(&string, input[i], &i);
	}
	*index = i;
	return (string);
}

char	redir_tok(char **string, char *input, int *index)
{
	int		i;
	char	type;

	i = *index;
	append_character(string, input[i]);
	type = input[i];
	if (input[i + 1] == input[i] && input[i] == '<')
	{
		append_character(string, input[i]);
		i++;
		type = 'h';
	}
	else if (input[i + 1] == input[i] && input[i] == '>')
	{
		append_character(string, input[i]);
		i++;
		type = 'a';
	}
	*index = i;
	return (type);
}
