/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_2.c                                  :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/12/03 14:03:56 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/08 15:50:37 by akadirog      ########   odam.nl         */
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

// Allocate memory for struct buffer and all bytes of buffer->memory set to 0 
// sets nx_in = -1
t_buffer *init_buffer(void)
{
	t_buffer *new_buf;
	int i;

	// printf("entered: (init_buf)\n");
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

void	update_nx_idx(t_buffer *buffer)
{
	char	*ptr;

	if (buffer->nx_in == -1)
		ptr = ft_strchr(&buffer->memory[0], SEP);
	else
		ptr = ft_strchr(&buffer->memory[buffer->nx_in], SEP);
	// printf("update index, next seperator is at; %p\n", ptr);
	if (ptr && *ptr && *(ptr + 1))
	{
		buffer->nx_in += ptr - &buffer->memory[buffer->nx_in] + 1;
	}
	else
		buffer->nx_in = -1;
}

char	*fill_buf_remains(char *line, t_buffer *buffer)
{
	char	*to_add;
	int		i;

	// printf("entered: (fill_buf_remains)\n");
	i = buffer->nx_in;
	while (buffer->memory[i] && buffer->memory[i] != SEP)
		i++;
	to_add = malloc((i - buffer->nx_in + 2) * sizeof(char));
	if (!to_add)
		return (NULL);
	ft_memmove(to_add, &buffer->memory[buffer->nx_in], i - buffer->nx_in + 1);
	to_add[i - buffer->nx_in + 1] = '\0';
	update_nx_idx(buffer);
	free(line);
	return(to_add);
}

char	*fill_from_buf(char *line, t_buffer *buffer, int ret_read)
{
	char	*to_add;
	int		line_len;
	int		i;

	// printf("entered: (fill_from_buf)\n");
	// printf("line: %s\n", line);
	line_len = ft_strlen(line);
	i = 0;
	while (buffer->memory[i] && buffer->memory[i] != SEP && i < ret_read - 1)
		i++;
	to_add = malloc(i + line_len + 1);
	if (!to_add)
		return (NULL);
	// printf (" i: %d , line_len: %d , ret_read: %d\n", i , line_len, ret_read);
	ft_memmove(to_add, line, line_len);
	ft_memmove(&to_add[line_len], buffer->memory, ret_read);
	to_add[i + line_len + 1] = '\0';
	// printf("read return: %d to_add: |%s|\n", ret_read, to_add);
	update_nx_idx(buffer);
	free(line);
	// printf("--our buffer after filling:\n memory: %s\n nx_in:  %d\n", buffer->memory, buffer->nx_in);
	return (to_add);
}
// BUFFER STRUCT;
//has buffer->memory string contains BUFFER_SIZE +1 elements
//for null terminator '\0' for using it safely in other functions
//has nx_index integer -1 on initialization and when there is no SEP
//nx_in should have the value of the index of the first characther comes afer '\n'
//nx_index can be in range of [0-BUFFER_SIZE]

char	*get_next_line(int fd)
{
	static t_buffer	*buffer;
	char			*line;
	ssize_t			ret_read;

	line = malloc(1);
	// printf("*******************************************\nBEGIN get_next_line\n");
	if (line == NULL || fd < 0)
		return (NULL);
	// printf("passed argument check, continues...\n");
	if (!buffer)
	{
		// printf("buffer is EMPTY\n");
		buffer = init_buffer();
		if (!buffer)
			return (NULL);
		// printf("initialization buffer complete...\n");
	}
	// printf("our buffer:\n memory: %s\n nx_in:  %d\n", buffer->memory, buffer->nx_in);
	line[0] = '\0';
	// printf("line[0] has been set to null term...\n");
	if (buffer->nx_in != -1)
		line = fill_buf_remains(line, buffer);
	// printf("LINE:|%s|\n", line);
	while (ft_strchr(line, SEP) == NULL)
	{
		// printf("line doesn't have SEP we are copying...\n our buffer BEFORE read:\n memory: %s\n nx_in:  %d\n", buffer->memory, buffer->nx_in);
		ret_read = read(fd, buffer->memory, BUFFER_SIZE);
		// printf("%zd bytes have been read\n our buffer AFTER read:\n memory: %s\n nx_in:  %d\n",ret_read, buffer->memory, buffer->nx_in);
		if(ret_read < BUFFER_SIZE)
			return (buffer_trim(buffer, line, ret_read));
		line = fill_from_buf(line, buffer, ret_read);
		// printf("LINE:|%s|\n", line);
	}
	return (line);
}

char *buffer_trim(t_buffer *buffer, char *line, int ret_read)
{
	int	i;

	printf(" buffer: %s\n line: %s\n nx_in: %d\n ret_read: %d\n", buffer->memory, line, buffer->nx_in, ret_read);
	if (ret_read <= 0)
	{
		free(buffer);
		if (ret_read == -1 || line[0] == '\0')
		{
			free (line);
			return (NULL);
		}
		return (line);
	}
	i = ret_read;
	while(i < BUFFER_SIZE)
	{
		buffer->memory[i] = '\0';
		i++;
	}
	line = fill_from_buf(line, buffer, ret_read);
	// printf(" *******************\n buffer: %s\n line: %s\n nx_in: %d\n ret_read: %d\n", buffer->memory, line, buffer->nx_in, ret_read);
	return (line);
}
