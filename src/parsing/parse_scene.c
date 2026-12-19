/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Rejects a path that does not end in ".cub", or that is nothing but the
** extension itself.
**
** Called by: parse_scene, as its first step.
**
** Why: It is the cheapest possible rejection: it runs before a file
**      descriptor is ever opened.
*/
static void	check_extension(t_game *g, char *path)
{
	size_t	len;

	len = ft_strlen(path);
	if (len < 5 || ft_strncmp(path + len - 4, ".cub", 4))
		err_exit(g, "scene file must have a .cub extension");
}

/*
** Opens the scene file, reads it whole and returns it split into an array of
** lines.
**
** Called by: parse_scene.
**
** Why: It closes the descriptor and frees the raw content on every path, so
**      the line array is the only thing that escapes the function.
*/
static char	**get_file_lines(t_game *g, char *path)
{
	int		fd;
	char	*content;
	char	**lines;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		err_exit(g, "cannot open scene file");
	content = read_all(fd);
	close(fd);
	if (!content)
		err_exit(g, "cannot read scene file");
	lines = split_lines(content);
	free(content);
	if (!lines)
		err_exit(g, "memory allocation failed");
	return (lines);
}

/*
** Runs the whole scene pipeline: extension check, read, element block, map
** extraction and map validation.
**
** Called by: main, before init_game.
**
** Why: It is the single place that guarantees g holds a valid scene, so the
**      engine never has to re-check anything it reads.
*/
void	parse_scene(t_game *g, char *path)
{
	int	map_start;

	check_extension(g, path);
	g->file_lines = get_file_lines(g, path);
	map_start = parse_elements(g, g->file_lines);
	extract_map(g, g->file_lines, map_start);
	free_arr(g->file_lines);
	g->file_lines = NULL;
	validate_map(g);
}
