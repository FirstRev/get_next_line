/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/24 15:41:49 by akadirog      #+#    #+#                 */
/*   Updated: 2026/11/24 17:26:41 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	int	count;

	count = 0;
	while (*s++)
		count++;
	return (count);
}

ssize_t	*ft_strchr(const char *s, int c) // returns amount of characters before c character
{
	char		*str;
	size_t		i;

	str = (char *)s;
	if ((unsigned char)c == 0)
		return (ft_strlen(str));
	i = 0;
	while (i < ft_strlen(str))
	{
		if (str[i] == (unsigned char)c)
			return (i);
		i++;
	}
	return (-1);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	char		*dststr;
	const char	*srcstr;
	size_t		i;

	i = 0;
	if (!dest && !src)
		return (dest);
	dststr = dest;
	srcstr = src;
	while (i < n)
	{
		dststr[i] = srcstr[i];
		i++;
	}
	return (dest);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*strfinal;
	size_t	len1;
	size_t	len2;
	size_t	i;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	strfinal = malloc(len1 + len2 + 1);
	if (strfinal == NULL)
		return (NULL);
	i = 0;
	while (i < len1)
	{
		strfinal[i] = (char)s1[i];
		i++;
	}
	i = 0;
	while (i < len2)
	{
		strfinal[i + len1] = (char)s2[i];
		i++;
	}
	strfinal[len1 + len2] = '\0';
	return (strfinal);
}
