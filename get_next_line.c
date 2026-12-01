/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/13 15:14:44 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/01 20:03:12 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// void	empty_buffer(t_buffer *buf, char *line)
// {
// 	int		i;
// 	char	*to_add;

// 	i = buf->nx_in;
// 	while (i <= BUFFER_SIZE && buf->memory[i] != SEP)
// 		i++;
// 	i++;
// 	to_add = malloc(((i - buf->nx_in) + 1) * sizeof(char));
// 	if (!to_add)
// 		return;
// 	ft_memmove(to_add, &buf->memory[buf->nx_in], i - buf->nx_in);
// 	to_add[i - buf->nx_in] = '\0';
// 	// printf("\nADD:%s\n", to_add);
// 	// printf("NL:%d\n", i);
// 	// printf("NX_IN:%d\n", buf->nx_in);
// 	line = ft_strjoin(line, to_add);
// 	if (i < BUFFER_SIZE)
// 		buf->nx_in = i;
// 	else
// 		buf->nx_in = -1;
// 	free(to_add);
// }


// char	*empty_buffer(t_buffer *buf)
// {
// 	int		i;
// 	char	*add_me;

// 	if (buf->nx_in < 0 || buf->nx_in >= BUFFER_SIZE)
// 		return (NULL);
// 	while (buf->nx_in <= BUFFER_SIZE && buf->memory[buf->nx_in] != '\n')
// 		buf->nx_in++;
// 	i = buf->nx_in + 1;
// 	while (i <= BUFFER_SIZE && buf->memory[i] != '\n' && buf->memory[i] != '\0')
// 		i++;
// 	add_me = malloc((i - buf->nx_in) + 1);
// 	if (!add_me)
// 		return (NULL);
// 	add_me = ft_memmove(add_me, buf->memory + buf->nx_in + 1, i - buf->nx_in);
// 	add_me[i - buf->nx_in] = '\0';
// 	if (i < BUFFER_SIZE)
// 		buf->nx_in = i;
// 	else
// 		buf->nx_in = -1;
// 	return(add_me);
// }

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

	i = buffer->nx_in + 1;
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
	ft_memmove(to_free, &buffer->memory[buffer->nx_in], i + 1);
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
	if (line == NULL || fd < 0)
		return (NULL);
	if (buffer == NULL)
		buffer = init_buffer();
	line[0] = 0;
	if (has_newline(buffer))
		return(make_line_from_buf(line, buffer));
	while (has_newline(buffer))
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
