/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   gnl_main.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 14:30:39 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/01 15:26:43 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int	main(int argc, char *argv[])
{
	int		fd;
	char	*result;

	fd = open(argv[1], O_RDONLY);
	// result = get_next_line(fd);
	// while(result != NULL)
	// {
	// 	result = get_next_line(fd);
	// 	printf ("%s", result);
	// 	free(result);
	// }
	printf("LINE: %s", get_next_line(fd));
	printf("LINE: %s", get_next_line(fd));
	printf("LINE: %s", get_next_line(fd));
	printf("LINE: %s", get_next_line(fd));
	printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// printf("LINE: %s", get_next_line(fd));
	// return (0);
}
