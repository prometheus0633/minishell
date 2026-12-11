/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wc_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 22:47:29 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:24:28 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_the_rest(char *input, char *delimiters, int *index)
{
	int		i;
	char	quote;

	i = *index;
	while (input[i] && !ft_strchr(delimiters, input[i]) && !is_space(input[i]))
	{
		if (ft_strchr("'\"", input[i]))
		{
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
			continue ;
		}
		i++;
	}
	*index = i;
	return (0);
}

void	init_vars(t_wc *vars)
{
	vars->pos_inp = 0;
	vars->tok_cnt = 0;
	vars->delimiter = ft_strdup("<|>");
}
