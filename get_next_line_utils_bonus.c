/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yhaouas <yhaouas@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/25 20:02:21 by yhaouas           #+#    #+#             */
/*   Updated: 2025/12/25 21:43:12 by yhaouas          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	counter;

	counter = 0;
	while (*s)
	{
		counter++;
		s++;
	}
	return (counter);
}

char	*ft_strdup(const char *s1)
{
	char	*pointer;
	int		ind;

	ind = 0;
	pointer = malloc(ft_strlen(s1) + 1);
	if (!pointer)
		return (NULL);
	while (s1[ind])
	{
		pointer[ind] = s1[ind];
		ind++;
	}
	pointer[ind] = '\0';
	return (pointer);
}

char	*ft_strchr(const char *s, int c)
{
	int	ind;

	ind = 0;
	while (s[ind])
	{
		if (s[ind] == (char )c)
			return ((char *)&s[ind]);
		ind++;
	}
	if ((char ) c == '\0')
		return ((char *)&s[ind]);
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	len_s;
	char	*pointer;
	size_t	ind;

	ind = 0;
	if (!s)
		return (NULL);
	len_s = ft_strlen(s);
	if (start > (unsigned int ) len_s)
		return (ft_strdup(""));
	if (len + start > len_s)
		len = len_s - start;
	pointer = (char *)malloc(len + 1);
	if (!pointer)
		return (NULL);
	while (ind < len)
	{
		pointer[ind] = s[start + ind];
		ind++;
	}
	pointer[len] = '\0';
	return (pointer);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len_s1;
	size_t	len_s2;
	char	*pointer;
	char	*pointer_to_return;

	len_s1 = 0;
	len_s2 = 0;
	if (s1 != NULL)
		len_s1 = ft_strlen(s1);
	if (s2 != NULL)
		len_s2 = ft_strlen(s2);
	pointer = (char *)malloc(len_s2 + len_s1 + 1);
	pointer_to_return = pointer;
	if (!pointer)
		return (NULL);
	while (s1 != NULL && *s1)
		*pointer++ = *s1++;
	while (s2 != NULL && *s2)
		*pointer++ = *s2++;
	*pointer = '\0';
	return (pointer_to_return);
}
