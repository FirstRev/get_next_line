/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.h                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: akadirog <akadirog@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/18 18:19:34 by akadirog      #+#    #+#                 */
/*   Updated: 2026/12/10 13:26:55 by akadirog      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 14
# endif

# define SEP '\n'

typedef struct s_buffer
{
	char	memory[BUFFER_SIZE + 1];	// +1 for '\0'
	int		nx_in;						//-1 if no '\n' preserved
}			t_buffer;

//GNL functions
char		*get_next_line(int fd);
char		*fill_buf_remains(char *line, t_buffer *buffer);
char		*fill_from_buf(char *line, t_buffer *buffer, int ret_read);
void		update_nx_idx(t_buffer *buffer);
char		*validate_line(t_buffer **buffer, char *line, int ret_read);
t_buffer	*init_buffer(void);

//utilities
size_t		ft_strlen(const char *s);
char		*ft_strchr(const char *s, int c);
void		*ft_memmove(void *dest, const void *src, size_t n);

#endif