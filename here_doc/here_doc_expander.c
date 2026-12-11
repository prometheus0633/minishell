/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_expander.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 09:52:17 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/26 17:18:45 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	dollar_case(char **new, char *old, int *index, t_env *env)
{
	char	*skip;
	char	*tmp;
	int		i;

	i = *index;
	skip = ft_substr(old, i, 1);
	tmp = skip;
	skip = get_env(tmp, env);
	free(tmp);
	*new = ft_strjoin(*new, skip);
	free(skip);
	i++;
	*index = i;
}

static void	main_case(int *index, char *old, char **new, t_env *env)
{
	int		i;
	int		start;
	int		len;
	char	*skip;
	char	*tmp;

	len = 0;
	i = *index;
	start = i;
	while (old[i] && old[i] != '$' && !is_space(old[i]) && !is_quote(old[i])
		&& (ft_isalnum(old[i]) || old[i] == '_'))
	{
		i++;
		len++;
	}
	skip = ft_substr(old, start, len);
	tmp = skip;
	skip = get_env(tmp, env);
	free(tmp);
	*new = ft_strjoin(*new, skip);
	free(skip);
	*index = i;
}

static void	expander_loop(char *old, char **new, t_env *env)
{
	int	i;

	while (*old)
	{
		i = 0;
		while (old[i] && old[i] != '$')
		{
			append_character(new, old[i]);
			i++;
		}
		if (!old[i])
			break ;
		i++;
		if (old[i] == '?' || old[i] == '$')
			dollar_case(new, old, &i, env);
		else if (ft_isdigit(old[i]))
		{
			append_character(new, old[i]);
			i++;
		}
		else
			main_case(&i, old, new, env);
		old += i;
	}
}

void	expand_hdoc(char **str, t_env *env)
{
	char	*new;
	char	*old;

	new = ft_strdup("");
	old = *str;
	expander_loop(old, &new, env);
	free(*str);
	*str = new;
}
