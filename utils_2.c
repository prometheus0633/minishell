/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 23:16:19 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 00:38:48 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_tokens(t_token **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
	{
		free(tokens[i]->value);
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

void	free_double(t_token **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		free(str[i]->value);
		free(str[i]);
		i++;
	}
	free(str);
}

void	free_double_char(char **str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}

int	get_tok_size(t_token **tokens)
{
	int	len;

	len = 0;
	while (tokens[len])
		len++;
	return (len);
}

t_token	**dup_tokens(t_token **tokens)
{
	int		i;
	t_token	**new_toks;

	i = 0;
	new_toks = malloc(sizeof(t_token *) * (get_tok_size(tokens) + 1));
	while (tokens[i])
	{
		new_toks[i] = new_token(tokens[i]->type, tokens[i]->value);
		i++;
	}
	new_toks[i] = 0;
	return (new_toks);
}
