/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tilde.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 11:49:42 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:35:13 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_userhome(t_env *env)
{
	char	*str;
	char	*tmp;

	tmp = get_env("HOME", env);
	if (!*tmp)
	{
		str = ft_strdup("/HOME/");
		free(tmp);
		tmp = get_env("USER", env);
		if (!*tmp)
		{
			free(tmp);
			tmp = get_env("LOGNAME", env);
			if (!*tmp)
			{
				free(str);
				return (tmp);
			}
		}
		str = ft_strjoin(str, tmp);
		free(tmp);
		return (str);
	}
	return (tmp);
}

static char	*main_case(char **str, t_env *env, char *string)
{
	*str = get_userhome(env);
	if (!*str[0])
	{
		ft_putstr_fd("minishell : HOME/USER/LOGNAME not set.\n", 2);
		free(*str);
		return (ft_strdup(""));
	}
	*str = ft_strjoin(*str, &string[1]);
	return (*str);
}

char	*tilde_expander(char *string, t_env *env)
{
	char	*str;

	if (string[0] == '~' && (string[1] == '/' || !string[1]))
		str = main_case(&str, env, string);
	else
	{
		str = ft_strdup("");
		str = ft_strjoin(str, string);
	}
	free(string);
	return (str);
}
