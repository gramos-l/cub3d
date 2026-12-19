/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Writes n zero bytes starting at s.
**
** Called by: init_struct and ft_calloc.
**
** Why: Zeroing the whole t_game struct is what makes every pointer guard in
**      free_game valid before a single allocation has happened.
*/
void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;
	size_t			i;

	p = s;
	i = 0;
	while (i < n)
	{
		p[i] = 0;
		i++;
	}
}

/*
** Allocates count * size bytes and zeroes them.
**
** Called by: split_lines and extract_map, for the line and map arrays.
**
** Why: Both arrays are NULL-terminated and are walked while still only
**      partly filled, so their tail has to be NULL from the start.
*/
void	*ft_calloc(size_t count, size_t size)
{
	void	*res;

	res = malloc(count * size);
	if (!res)
		return (NULL);
	ft_bzero(res, count * size);
	return (res);
}

/*
** Returns a new string holding len bytes of s starting at start.
**
** Called by: fill_lines and trim_dup.
**
** Why: Both need an owned copy of a slice of a larger buffer that is about
**      to be freed.
*/
char	*ft_substr(const char *s, unsigned int start, size_t len)
{
	char	*res;
	size_t	i;

	res = malloc(len + 1);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		res[i] = s[start + i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

/*
** Reports whether c is a decimal digit.
**
** Called by: read_component.
**
** Why: It bounds the loop that accumulates a colour component, and it is
**      what makes a non-numeric component fail the digits == 0 test.
*/
int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

/*
** Writes a string to the given file descriptor.
**
** Called by: err_exit.
**
** Why: Error messages need no formatting at all, so a direct write keeps the
**      exit path free of any stdio buffering that an interrupted program
**      might not flush.
*/
void	ft_putstr_fd(char *s, int fd)
{
	write(fd, s, ft_strlen(s));
}
