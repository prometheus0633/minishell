/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 14:57:40 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/24 12:58:57 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	append_character(char **string, char c)
{
	char	*new;
	int		i;

	if (!*string)
		return ;
	if (!c)
		return ;
	new = malloc(sizeof(char) * (ft_strlen(*string) + 2));
	if (!new)
		return ;
	i = 0;
	while (string[0][i])
	{
		new[i] = string[0][i];
		i++;
	}
	new[i++] = c;
	new[i] = '\0';
	free(*string);
	*string = new;
}

void	append_and_increment(char **string, char c, int *index)
{
	append_character(string, c);
	++(*index);
}

static void	skip_quotes_helper(char *input, int *index, char **string)
{
	char	quote;
	int		i;

	i = *index;
	quote = input[i];
	append_character(string, input[i]);
	i++;
	while (input[i] && input[i] != quote)
	{
		append_character(string, input[i]);
		i++;
	}
	append_character(string, input[i]);
	i++;
	*index = i;
}

char	*skip_quotes_tok(char *input, int *index, char *delimiters)
{
	t_help	vars;

	vars.i = *index;
	vars.quote = input[vars.i];
	vars.string = ft_strdup("");
	append_and_increment(&vars.string, input[vars.i], &vars.i);
	while (input[vars.i] && input[vars.i] != vars.quote)
		append_and_increment(&vars.string, input[vars.i], &vars.i);
	append_and_increment(&vars.string, input[vars.i], &vars.i);
	while (input[vars.i] && !ft_strchr(delimiters, input[vars.i])
		&& !is_space(input[vars.i]))
	{
		if (ft_strchr("'\"", input[vars.i]))
		{
			skip_quotes_helper(input, &vars.i, &vars.string);
			continue ;
		}
		append_and_increment(&vars.string, input[vars.i], &vars.i);
	}
	*index = vars.i;
	return (vars.string);
}
