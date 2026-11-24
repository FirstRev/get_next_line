/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/13 15:14:44 by akadirog      #+#    #+#                 */
/*   Updated: 2026/11/24 18:56:10 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	// static char	*txt_data;
	// static char	*line;
	char		buffer[BUFFER_SIZE];
	char		*line;
	ssize_t		bytes;

	if (BUFFER_SIZE < 1 || fd < 0)
		return (NULL);
	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes == -1)
		return ("error");
	if (bytes < BUFFER_SIZE)
		buffer[bytes] = '\0';
	write (fd, buffer, bytes);
	return (NULL);
}
