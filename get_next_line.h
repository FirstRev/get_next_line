/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.h                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/18 18:19:34 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/01 19:15:48 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 14
#endif

#define SEP '\n'

typedef struct s_buffer
{
	char	memory[BUFFER_SIZE + 1]; 	// +1 for '\0'
	int		nx_in; 						//-1 if no \n preserved
}			t_buffer;

//GNL functions
char	*get_next_line(int fd);
char	*make_line(char *line);

//utilities
size_t	ft_strlen(const char *s);
void	*ft_memmove(void *dest, const void *src, size_t n);
char	*ft_strjoin(char *s1, char const *s2);

#endif