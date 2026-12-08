/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   gnl_main.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 14:30:39 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/08 19:25:44 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"

int	main(int argc, char *argv[])
{
	int		fd;
	char	*result;
	int		wHATTEFUCKITERATOR;

	fd = open(argv[1], O_RDONLY);
	(void)argc;
	wHATTEFUCKITERATOR = 0;
	while(wHATTEFUCKITERATOR++ < 7)
	{
		result = get_next_line(fd);
		printf ("%s", result);
		free(result);
	}
	return (0);
}
