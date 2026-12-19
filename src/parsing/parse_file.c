/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns a new buffer holding s followed by n bytes of buf, freeing s.
**
** Called by: read_all, once per chunk read.
**
** Why: The file size is not known in advance, so the buffer has to grow a
**      chunk at a time. Freeing s here means the caller never has to track
**      the old pointer on failure.
*/
static char	*append(char *s, char *buf, ssize_t n)
{
	char	*res;
	size_t	len;

	len = ft_strlen(s);
	res = malloc(len + n + 1);
	if (!res)
	{
		free(s);
		return (NULL);
	}
	ft_memcpy(res, s, len);
	ft_memcpy(res + len, buf, n);
	res[len + n] = '\0';
	free(s);
	return (res);
}

/*
** Reads an entire file descriptor into one NUL-terminated string.
**
** Called by: get_file_lines.
**
** Why: Validation needs random access to any line, in particular to find
**      where the map ends, which a line-by-line reader cannot provide.
*/
char	*read_all(int fd)
{
	char	buf[1024];
	char	*content;
	ssize_t	n;

	content = ft_strdup("");
	if (!content)
		return (NULL);
	n = read(fd, buf, sizeof(buf));
	while (n > 0)
	{
		content = append(content, buf, n);
		if (!content)
			return (NULL);
		n = read(fd, buf, sizeof(buf));
	}
	if (n < 0)
	{
		free(content);
		return (NULL);
	}
	return (content);
}

/*
** Counts the newline-separated lines in s.
**
** Called by: split_lines.
**
** Why: It lets the line array be allocated once at the right size, so
**      fill_lines never has to reallocate.
*/
static int	count_lines(char *s)
{
	int	count;
	int	i;

	count = 1;
	i = 0;
	while (s[i])
	{
		if (s[i] == '\n')
			count++;
		i++;
	}
	return (count);
}

/*
** Splits s on newlines into the preallocated lines array.
**
** Called by: split_lines.
**
** Why: It keeps blank lines as empty strings instead of dropping them, which
**      is what lets the parser detect a blank line inside the map.
*/
static int	fill_lines(char *s, char **lines)
{
	int	i;
	int	start;
	int	j;

	i = 0;
	start = 0;
	j = 0;
	while (1)
	{
		if (s[i] == '\n' || s[i] == '\0')
		{
			lines[j] = ft_substr(s, start, i - start);
			if (!lines[j])
				return (0);
			j++;
			start = i + 1;
		}
		if (s[i] == '\0')
			return (1);
		i++;
	}
}

/*
** Turns the raw file content into a NULL-terminated array of lines.
**
** Called by: get_file_lines.
**
** Why: Every later stage, from the element block to map validation, works
**      line by line.
*/
char	**split_lines(char *content)
{
	char	**lines;

	lines = ft_calloc(count_lines(content) + 1, sizeof(char *));
	if (!lines)
		return (NULL);
	if (!fill_lines(content, lines))
	{
		free_arr(lines);
		return (NULL);
	}
	return (lines);
}
