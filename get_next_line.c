/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/13 15:14:44 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/02 19:45:34 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	fill_buffer(int fd, t_buffer *buf)
{
	int	rr;

	rr = read(fd, buf->memory, BUFFER_SIZE);
	if (rr < 0)
		return (rr);
	buf->memory[rr] = '\0';
	buf->nx_in = 0;
	return (rr);
}

//INITIALIZES BUFFER. WORKS
t_buffer *init_buffer(void)
{
	t_buffer *new_buf;
	int i;

	new_buf = malloc(sizeof(t_buffer));
	if (new_buf == NULL)
		return (NULL);
	i = 0;
	while (i < BUFFER_SIZE + 1)
	{
		new_buf->memory[i] = 0;
		i++;
	}
	new_buf->nx_in = -1;
	return (new_buf);
}

int	has_newline(t_buffer *buffer)
{
	int i;

	i = buffer->nx_in;
	if (buffer->memory[i] == SEP)
		i++;
	while(buffer->memory[i])
	{
		if (buffer->memory[i] == SEP)
		{
			if (buffer->memory[i + 1])
				buffer->nx_in = i;
			else
				buffer->nx_in = -1;
			return (1);
		}
		i++;
	}
	return (0);
}

char	*make_line_from_buf(char *line, t_buffer *buffer)
{
	char	*to_free;
	int		i;

	i = buffer->nx_in;
	while (line[i] && line[i] != SEP)
		i++;
	to_free = malloc(i + 2);
	if (!to_free)
		return (NULL);
	ft_memmove(to_free, &buffer->memory[buffer->nx_in + 1], i + 1);
	to_free[i + 1] = '\0';
	if (buffer->memory[buffer->nx_in + i + 1])
		buffer->nx_in += i + 1;
	else
		buffer->nx_in = -1;
	free(line);
	return (to_free);
}

char	*get_next_line(int fd)
{
	static t_buffer	*buffer;
	char			*line;
	int 			rr;

	line = malloc(1);
	if (!line || fd < 0)
		return (NULL);
	if (buffer == NULL)
		buffer = init_buffer();
	if (buffer->nx_in > -1)
		return(make_line_from_buf(line, buffer));
	while (has_newline(buffer) == 0)
	{
		rr = fill_buffer(fd, buffer);
		if (rr == -1)
			return (NULL);
		if (rr == 0)
			return (make_line(line));
		line = ft_strjoin(line, buffer->memory);
	}
	return make_line(line);
}

// char	*get_next_line(int fd)
// {
// 	static t_buffer	*buffer;
// 	char			*line;
// 	int 			rr;

// 	line = malloc(1);
// 	if (!line || fd < 0)
// 		return (NULL);
// 	if (buffer == NULL)
// 		buffer = init_buffer();
// 	if (has_newline(buffer))
// 		return(make_line_from_buf(line, buffer));
// 	while (has_newline(buffer) == 0)
// 	{
// 		rr = fill_buffer(fd, buffer);
// 		if (rr == -1)
// 			return (NULL);
// 		if (rr == 0)
// 			return (make_line(line));
// 		line = ft_strjoin(line, buffer->memory);
// 	}
// 	return make_line(line);
// }
