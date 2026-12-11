/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 16:09:56 by obouchou          #+#    #+#             */
/*   Updated: 2025/07/24 18:19:04 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	set_exit_stauts(int value, bool set)
{
	static int	exit_status;

	if (set)
		exit_status = value;
	return (exit_status);
}

int	set_herdoc(int value, bool set)
{
	static int	here_doc;

	if (set)
		here_doc = value;
	return (here_doc);
}

int	set_readline(int value, bool set)
{
	static int	readline;

	if (set)
		readline = value;
	return (readline);
}

int	set_child(int value, bool set)
{
	static int	child;

	if (set)
		child = value;
	return (child);
}
