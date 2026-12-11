/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 23:10:36 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/21 19:11:44 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_env(char *string, t_env *env)
{
	char	*var;
	char	*tmp;
	t_env	*node;

	if (*string == '?')
		return (ft_itoa(set_exit_stauts(0, GET)));
	if (*string == '$')
		return (ft_strdup("$"));
	if (!ft_strlen(string))
		return (ft_strdup(""));
	tmp = string;
	node = env;
	while (node)
	{
		if (!ft_strcmp(tmp, node->name))
		{
			var = ft_strdup(node->value);
			return (var);
		}
		node = node->next;
	}
	var = ft_strdup("");
	return (var);
}

static void	skip_non_strings(t_exp *vars)
{
	while (vars->t_tokens[vars->j]->type != 's')
		vars->j++;
}

void	expander(t_token ***tokens, t_env *env)
{
	t_exp	vars;

	vars.env = env;
	vars.j = 0;
	vars.new_index = 0;
	vars.t_tokens = *tokens;
	vars.tokens = dup_tokens(vars.t_tokens);
	while (vars.t_tokens[vars.j])
	{
		skip_non_strings(&vars);
		if (vars.j - 1 >= 0 && vars.t_tokens[vars.j - 1]->type == 'h'
			&& vars.t_tokens[vars.j]->type == 's')
		{
			vars.j++;
			continue ;
		}
		vars.string = vars.t_tokens[vars.j]->value;
		vars.new_token = ft_strdup("");
		expand_variables(&vars);
		free(vars.new_token);
		vars.j++;
	}
	free_double(*tokens);
	*tokens = dup_tokens(vars.tokens);
	free_double(vars.tokens);
}
