/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns the index of the last map line, and rejects any blank line found
** inside the map.
**
** Called by: extract_map.
**
** Why: Blank lines trailing after the map are legal while a blank line
**      inside it is not, so the end has to be located before the gap check
**      can run at all.
*/
static int	find_map_end(t_game *g, char **lines, int start)
{
	int	i;
	int	end;

	if (!lines[start])
		err_exit(g, "map is missing");
	end = start;
	i = start;
	while (lines[i])
	{
		if (!is_empty_line(lines[i]))
			end = i;
		i++;
	}
	i = start;
	while (i <= end)
	{
		if (is_empty_line(lines[i]))
			err_exit(g, "empty line inside the map");
		i++;
	}
	return (end);
}

/*
** Returns the length of the longest line in the given range.
**
** Called by: extract_map.
**
** Why: Map rows are ragged in the file, but the validator and the raycaster
**      both index a rectangle, so every row is padded out to this width.
*/
static int	max_width(char **lines, int start, int end)
{
	int	width;
	int	len;

	width = 0;
	while (start <= end)
	{
		len = (int)ft_strlen(lines[start]);
		if (len > width)
			width = len;
		start++;
	}
	return (width);
}

/*
** Copies one line into a new buffer, right-padded with spaces up to width.
**
** Called by: extract_map, once per map row.
**
** Why: Padding with spaces is deliberate: the validator already treats a
**      space as void, so a row that is too short still fails the closed-by-
**      walls check as it should.
*/
static char	*pad_row(char *line, int width)
{
	char	*row;
	int		i;

	row = malloc(width + 1);
	if (!row)
		return (NULL);
	i = 0;
	while (line[i])
	{
		row[i] = line[i];
		i++;
	}
	while (i < width)
		row[i++] = ' ';
	row[width] = '\0';
	return (row);
}

/*
** Builds g->map as a rectangular, NULL-terminated copy of the map block.
**
** Called by: parse_scene.
**
** Why: The array of file lines is freed immediately afterwards, so the map
**      has to own its memory before validation and rendering start using it.
*/
void	extract_map(t_game *g, char **lines, int start)
{
	int	end;
	int	i;

	end = find_map_end(g, lines, start);
	g->map_h = end - start + 1;
	g->map_w = max_width(lines, start, end);
	g->map = ft_calloc(g->map_h + 1, sizeof(char *));
	if (!g->map)
		err_exit(g, "memory allocation failed");
	i = 0;
	while (i < g->map_h)
	{
		g->map[i] = pad_row(lines[start + i], g->map_w);
		if (!g->map[i])
			err_exit(g, "memory allocation failed");
		i++;
	}
}
