/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   gnl_main.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 14:30:39 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/04 21:19:21 by akadirog      ########   odam.nl         */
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
	wHATTEFUCKITERATOR = 0;
	while(wHATTEFUCKITERATOR++ < 14)
	{
		result = get_next_line(fd);
		printf ("%s", result);
		free(result);
	}
	// printf("********CALL ONE***********|%s|", get_next_line(fd));
	// printf("********CALL TWO***********|%s|", get_next_line(fd));
	// printf("********CALL THR***********|%s|", get_next_line(fd));
	// printf("********CALL FOR***********|%s|", get_next_line(fd));
	// printf("********CALL FVE***********|%s|", get_next_line(fd));
	// printf("********CALL SIX***********|%s|", get_next_line(fd));
	// printf("********CALL SEV***********|%s|", get_next_line(fd));
	// printf("********CALL EIG***********|%s|", get_next_line(fd));
	// printf("********CALL NIN***********|%s|", get_next_line(fd));
	// printf("********CALL TEN***********|%s|", get_next_line(fd));
	return (0);
}
