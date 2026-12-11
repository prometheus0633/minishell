/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 18:11:27 by obouchou          #+#    #+#             */
/*   Updated: 2024/10/25 16:04:41 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	ch;
	size_t	i;

	ch = (char)(c);
	i = 0;
	while (s[i])
		i++;
	if (ch == '\0')
		return ((char *)(s + i));
	while (i > 0)
	{
		i--;
		if (s[i] == ch)
			return ((char *)(s + i));
	}
	return (NULL);
}
