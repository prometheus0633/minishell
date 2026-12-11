/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_utlis.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 11:39:24 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 15:57:11 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	**append_str(char **arr, char *str)
{
	char	**new;
	int		i;

	i = 0;
	while (arr[i])
		i++;
	new = malloc(sizeof(char *) * (i + 2));
	i = 0;
	while (arr[i])
	{
		new[i] = ft_strdup(arr[i]);
		i++;
	}
	new[i++] = ft_strdup(str);
	new[i] = 0;
	free_double_char(arr);
	return (new);
}

static void	skip_quotes(int *index, char *tmp, char **res)
{
	char	quote;
	int		i;

	i = *index;
	quote = tmp[i];
	i++;
	while (tmp[i] && tmp[i] != quote)
	{
		append_character(res, tmp[i]);
		i++;
	}
	i++;
	*index = i;
}

char	*clean_cmd(char *str, t_env *env)
{
	int		i;
	char	*res;
	char	*tmp;

	tmp = ft_strdup(str);
	tmp = tilde_expander(tmp, env);
	res = ft_strdup("");
	i = 0;
	while (tmp[i])
	{
		if (ft_strchr("'\"", tmp[i]))
			skip_quotes(&i, tmp, &res);
		else
		{
			append_character(&res, tmp[i]);
			i++;
		}
	}
	free(tmp);
	return (res);
}
