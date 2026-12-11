/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_counter.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 22:42:01 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:24:12 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	skip_quotes(char *input, int *index)
{
	char	quote;
	int		i;

	i = *index;
	quote = input[i];
	i++;
	while (input[i] && input[i] != quote)
		i++;
	if (!input[i])
	{
		*index = i;
		return (-1);
	}
	i++;
	*index = i;
	return (0);
}

int	delimiter_and_rest(char *input, int *index, int *tok_cnt, char *delimiters)
{
	int	i;

	i = *index;
	if (ft_strchr(delimiters, input[i]))
	{
		if (delimiter_part(input, &i, *tok_cnt) == -1)
		{
			*index = i;
			return (-1);
		}
		i++;
	}
	else if (count_the_rest(input, delimiters, &i) == -1)
	{
		*index = i;
		return (-1);
	}
	*index = i;
	++(*tok_cnt);
	return (0);
}

int	quotes_handler(char *input, int *index, char *delimiters, int *tok_cnt)
{
	int	i;

	if (skip_quotes(input, index) == -1)
		return (-1);
	i = *index;
	while (input[i] && !ft_strchr(delimiters, input[i]) && !is_space(input[i]))
	{
		if (ft_strchr("'\"", input[i]))
		{
			if (skip_quotes(input, &i) == -1)
			{
				*index = i;
				return (-1);
			}
			continue ;
		}
		i++;
	}
	*index = i;
	++(*tok_cnt);
	return (0);
}

static int	skip_spaces(char *input, int *index)
{
	int	i;

	i = *index;
	while (input[i] && is_space(input[i]))
		i++;
	*index = i;
	if (!input[i])
		return (0);
	return (1);
}

int	word_counter(char *input)
{
	t_wc	vars;

	init_vars(&vars);
	while (input[vars.pos_inp])
	{
		if (skip_spaces(input, &vars.pos_inp) == 0)
			break ;
		if (input[vars.pos_inp] == '\'' || input[vars.pos_inp] == '\"')
		{
			if (quotes_handler(input, &vars.pos_inp, vars.delimiter,
					&vars.tok_cnt) == -1)
			{
				free(vars.delimiter);
				return (-1);
			}
		}
		else if (delimiter_and_rest(input, &vars.pos_inp, &vars.tok_cnt,
				vars.delimiter) == -1)
		{
			free(vars.delimiter);
			return (-1);
		}
	}
	free(vars.delimiter);
	return (vars.tok_cnt);
}
