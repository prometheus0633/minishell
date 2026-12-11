/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 11:41:56 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:45:16 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_quote(char c)
{
	if (c == '\'' || c == '\"')
		return (1);
	return (0);
}

int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

int	if_last_pipe(char *str)
{
	int	i;

	i = ft_strlen(str) - 1;
	while (is_space(str[i]))
	{
		if (i == 0)
			return (0);
		i--;
	}
	if (str[i] == '|')
	{
		i--;
		while (i > 0 && is_space(str[i]))
			i--;
		if (str[i] == '<' || str[i] == '>' || i == 0)
			return (0);
		return (1);
	}
	return (0);
}
