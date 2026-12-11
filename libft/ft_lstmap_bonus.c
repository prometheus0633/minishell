/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 17:39:04 by obouchou          #+#    #+#             */
/*   Updated: 2024/10/31 15:52:34 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*result;
	t_list	*new;
	t_list	*curr;
	void	*check_content;

	if (!lst || !f || !del)
		return (NULL);
	result = NULL;
	curr = lst;
	while (curr)
	{
		check_content = f(curr->content);
		new = ft_lstnew(check_content);
		if (!new)
		{
			if (check_content)
				del(check_content);
			ft_lstclear(&result, del);
			return (NULL);
		}
		ft_lstadd_back(&result, new);
		curr = curr->next;
	}
	return (result);
}
