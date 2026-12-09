/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/24 15:41:49 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/09 16:18:26 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	count;

	count = 0;
	while (*s++)
		count++;
	return (count);
}

char	*ft_strchr(const char *s, int c)
{
	char		*str;
	size_t		i;

	str = (char *)s;
	if ((unsigned char)c == 0)
		return (str + ft_strlen(str));
	i = 0;
	while (str[i])
	{
		if (str[i] == (unsigned char)c)
			return (&str[i]);
		i++;
	}
	return (NULL);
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

t_buffer	*init_buffer(void)
{
	t_buffer	*new_buf;
	int			i;

	new_buf = malloc(sizeof(t_buffer));
	if (new_buf == NULL)
		return (NULL);
	i = 0;
	while (i < BUFFER_SIZE + 1)
	{
		new_buf->memory[i] = '\0';
		i++;
	}
	new_buf->nx_in = -1;
	return (new_buf);
}
