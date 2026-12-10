/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   gnl_main.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 14:30:39 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/10 13:44:04 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int	main(int argc, char *argv[])
{
	int		fd;
	char	*line;

	fd = open(argv[1], O_RDONLY);
	(void)argc;
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	// int i = 0;
	// while (i < 1)
	// {
	// 	line = get_next_line(fd);
	// 	printf("%s", line);
	// 	free(line);
	// 	i++;
	// }
	close(fd);
	return (0);
}
