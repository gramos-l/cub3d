/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns the number of bytes in s before the terminator.
**
** Called by: the parsers and ft_strdup, ft_substr and ft_putstr_fd.
**
** Why: Reimplemented because the subject allows only a short list of libc
**      functions, which does not include the string family.
*/
size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

/*
** Returns a freshly allocated copy of s.
**
** Called by: read_all, to seed the growing buffer with an empty string.
**
** Why: It gives append a valid heap pointer to free on its first call, so
**      that function needs no special case for the first chunk.
*/
char	*ft_strdup(const char *s)
{
	char	*res;
	size_t	len;

	len = ft_strlen(s);
	res = malloc(len + 1);
	if (!res)
		return (NULL);
	ft_memcpy(res, s, len + 1);
	return (res);
}

/*
** Compares at most n bytes of two strings.
**
** Called by: parse_one_element and check_extension.
**
** Why: Identifier matching compares a fixed prefix such as "NO " without the
**      two strings having to be the same length. The loop stops once both
**      strings end, so it never reads past either terminator.
*/
int	ft_strncmp(const char *a, const char *b, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && (a[i] || b[i]))
	{
		if (a[i] != b[i])
			return ((unsigned char)a[i] - (unsigned char)b[i]);
		i++;
	}
	return (0);
}

/*
** Returns a pointer to the first occurrence of c in s, or NULL.
**
** Called by: validate_map.
**
** Why: The set of legal map characters is written as a plain string, so
**      membership becomes a single call instead of a chain of comparisons.
*/
char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

/*
** Copies n bytes between two non-overlapping buffers.
**
** Called by: append and ft_strdup.
**
** Why: It is the only block copy the project needs; the buffers never
**      overlap, so the move variant is unnecessary.
*/
void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	d = dst;
	s = src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}
