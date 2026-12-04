/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/24 15:41:49 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/02 19:46:22 by akadirog      ########   odam.nl         */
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

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t		i;

	i = 0;
	if (!dest && !src)
		return (dest);
	if (dest < src)
	{
		while (i < n)
		{
			((char *)dest)[i] = ((char *)src)[i];
			i++;
		}
	}
	else
	{
		while (n > 0)
		{
			((char *)dest)[n - 1] = ((char *)src)[n - 1];
			n--;
		}
	}
	return (dest);
}

char	*ft_strjoin(char *s1, char const *s2)
{
	char	*strfinal;
	size_t	len1;
	size_t	len2;
	size_t	i;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	strfinal = malloc(len1 + len2 + 1);
	if (strfinal == NULL)
	{
		free(s1);
		return (NULL);	
	}
	i = 0;
	while (i++ < len1)
		strfinal[i] = (char)s1[i];
	i = 0;
	while (i++ < len2)
		strfinal[i + len1] = (char)s2[i];
	free(s1);
	strfinal[len1 + len2] = '\0';
	return (strfinal);
}

char *make_line(char *line)
{
	char *real_line;
	int i;

	i = 0;
	while (line[i] && line[i] != SEP)
		i++;
	if (line[i] == '\0')
		return (line);
	real_line = malloc(i + 2);
	if (!real_line)
		return(NULL);
	ft_memmove(real_line, line, i + 1);
	real_line[i + 1] = '\0';
	return(real_line);
}
