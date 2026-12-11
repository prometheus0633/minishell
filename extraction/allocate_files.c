/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocate_files.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 17:54:16 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/12 19:35:39 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	init_things(t_files **curr, t_files *flist, t_files **new)
{
	*curr = flist;
	(*new) = malloc(sizeof(t_files));
	(*new)->next = NULL;
	(*new)->filename = NULL;
	(*new)->del = NULL;
	(*new)->open = 1;
	(*new)->expand = 1;
}

static void	h_doc_case(int *index, t_env *env, t_files *new, t_token **tokens)
{
	char	*tmp;
	int		i;

	i = *index;
	tmp = tokens[i]->value;
	if (ft_strchr(tokens[i]->value, '\"') || ft_strchr(tokens[i]->value, '\''))
		new->expand = 0;
	tokens[i]->value = clean_cmd(tmp, env);
	free(tmp);
	new->del = ft_strdup(tokens[i]->value);
	new->type = 'h';
	new->fd = -1;
	++(*index);
}

static void	redir_case(t_token **tokens, t_env *env, int *index, t_files *new)
{
	char	*tmp;

	tmp = tokens[*index]->value;
	tokens[*index]->value = clean_cmd(tmp, env);
	free(tmp);
	new->filename = ft_strdup(tokens[*index]->value);
	new->type = tokens[*index - 1]->type;
	new->fd = -1;
	++(*index);
}

static void	add_file_to_list(t_files **curr_files, t_files *new,
		t_files **file_list)
{
	t_files	*head;

	if (!*curr_files)
	{
		*curr_files = new;
		*file_list = *curr_files;
	}
	else
	{
		head = *curr_files;
		while ((*curr_files)->next)
			*curr_files = (*curr_files)->next;
		(*curr_files)->next = new;
		*file_list = head;
	}
}

t_files	*allocate_files(t_token **tokens, int *index, t_files *file_list,
		t_env *env)
{
	int		i;
	t_files	*curr_files;
	t_files	*new;

	i = *index;
	init_things(&curr_files, file_list, &new);
	if (tokens[i]->type != 's')
	{
		ft_putstr_fd("token after redir should be a string\n", 2);
		free(new);
		return (NULL);
	}
	if (tokens[i - 1]->type == 'h')
		h_doc_case(&i, env, new, tokens);
	else if (tokens[i - 1]->type == '>' || tokens[i - 1]->type == '<'
		|| tokens[i - 1]->type == 'a')
		redir_case(tokens, env, &i, new);
	add_file_to_list(&curr_files, new, &file_list);
	*index = i;
	last_infile(file_list);
	last_outfile(file_list);
	return (file_list);
}
