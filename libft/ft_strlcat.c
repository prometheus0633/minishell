/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/22 13:12:24 by obouchou          #+#    #+#             */
/*   Updated: 2024/10/28 21:40:11 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	j;
	size_t	slen;
	size_t	dlen;

	i = 0;
	j = 0;
	while (dst[i])
		i++;
	slen = ft_strlen(src);
	dlen = i;
	if (dstsize == 0)
		return (slen);
	if (dlen >= dstsize)
		return (slen + dstsize);
	while (src[j] && i < dstsize - 1)
	{
		dst[i++] = src[j++];
	}
	dst[i] = '\0';
	return (slen + dlen);
}
