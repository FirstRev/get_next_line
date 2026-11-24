/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   gnl_main.c                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 14:30:39 by akadirog      #+#    #+#                 */
/*   Updated: 2026/11/24 15:18:23 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	char	*c;
	char	*copied;
	char	*set;
	int		len;

	c = "Lorem ipsum dolor sit amet";
	len = ft_strlen(c);
	copied = malloc(len + 1 * sizeof(char));
	if (copied == NULL)
		return (0);
	ft_memcpy(copied, c, len + 1);
	printf("strlen = %d\nft_memcpy = %s\n ", len, copied);
	set = get_next_line(0);
	printf ("%s", set);
	return (0);
}
