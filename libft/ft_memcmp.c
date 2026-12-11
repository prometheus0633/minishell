/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 18:26:46 by obouchou          #+#    #+#             */
/*   Updated: 2024/10/28 18:55:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t			i;
	unsigned char	*str;
	unsigned char	*arr;

	i = 0;
	str = (unsigned char *)s1;
	arr = (unsigned char *)s2;
	while (i < n)
	{
		if (str[i] != arr[i])
			return (str[i] - arr[i]);
		i++;
	}
	return (0);
}
