/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 10:51:55 by obouchou          #+#    #+#             */
/*   Updated: 2024/11/03 16:56:10 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	countwords(const char *str, char c)
{
	int	len;

	len = 0;
	while (*str)
	{
		while (*str && (*str == c))
			str++;
		if (*str)
			len++;
		while (*str && !(*str == c))
			str++;
	}
	return (len);
}

static size_t	ft_len_sep(const char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i] && !(str[i] == c))
		i++;
	return (i);
}

static char	*wrd(const char *s, char c)
{
	char			*ptr;
	unsigned int	i;
	size_t			len;

	if (!s)
		return (NULL);
	i = 0;
	len = ft_len_sep(s, c);
	ptr = (char *)malloc(len + 1);
	if (!ptr)
		return (NULL);
	while (i < len)
	{
		ptr[i] = s[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

static char	**free_split(char **strs, size_t i)
{
	size_t	j;

	j = 0;
	while (j < i)
	{
		free(strs[j]);
		j++;
	}
	free(strs);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**strs;
	int		i;

	if (!s)
		return (NULL);
	i = 0;
	strs = (char **)malloc(sizeof(char *) * (countwords(s, c) + 1));
	if (!strs)
		return (NULL);
	while (*s)
	{
		while (*s && (*s == c))
			s++;
		if (*s)
		{
			strs[i] = wrd(s, c);
			if (!strs[i])
				return (free_split(strs, i));
			i++;
		}
		while (*s && !(*s == c))
			s++;
	}
	strs[i] = NULL;
	return (strs);
}
