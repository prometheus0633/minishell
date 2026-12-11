/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 18:12:37 by obouchou          #+#    #+#             */
/*   Updated: 2024/10/24 18:12:38 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	char	ch;

	ch = (char)(c);
	while (*s)
	{
		if (*s == ch)
			return ((char *)(s));
		s++;
	}
	if (ch == '\0')
		return ((char *)(s));
	return (NULL);
}
