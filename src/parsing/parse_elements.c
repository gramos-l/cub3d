/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Duplicates s without its trailing blanks, and rejects any blank found
** inside it.
**
** Called by: set_texture.
**
** Why: A scene line may pad the path with trailing spaces, but a path
**      containing an inner space cannot be told apart from a trailing
**      garbage token, so it has to be an error.
*/
static char	*trim_dup(t_game *g, char *s)
{
	size_t	end;
	size_t	i;

	end = ft_strlen(s);
	while (end > 0 && (s[end - 1] == ' ' || s[end - 1] == '\t'))
		end--;
	i = 0;
	while (i < end)
	{
		if (s[i] == ' ' || s[i] == '\t')
			err_exit(g, "texture path must not contain spaces");
		i++;
	}
	return (ft_substr(s, 0, end));
}

/*
** Stores a validated texture path in *slot after checking the file can be
** opened.
**
** Called by: parse_one_element, for the NO, SO, WE and EA identifiers.
**
** Why: It catches a duplicate identifier and an unreadable path during
**      parsing, while mlx does not exist yet, so the error is reported
**      without a window ever appearing.
*/
static int	set_texture(t_game *g, char **slot, char *s)
{
	int	fd;

	if (*slot)
		err_exit(g, "duplicate texture definition");
	s = skip_spaces(s);
	*slot = trim_dup(g, s);
	if (!*slot)
		err_exit(g, "memory allocation failed");
	if ((*slot)[0] == '\0')
		err_exit(g, "empty texture path");
	fd = open(*slot, O_RDONLY);
	if (fd < 0)
		err_exit(g, "cannot open texture file");
	close(fd);
	return (1);
}

/*
** Dispatches one scene line to the setter matching its identifier, and
** returns 0 when the line is not an element at all.
**
** Called by: parse_elements, for every line ahead of the map.
**
** Why: That 0 return is what tells parse_elements the map has started, since
**      the map is simply the first line that is not an element.
*/
static int	parse_one_element(t_game *g, char *line)
{
	char	*s;

	s = skip_spaces(line);
	if (!ft_strncmp(s, "NO ", 3))
		return (set_texture(g, &g->cfg.no_path, s + 3));
	if (!ft_strncmp(s, "SO ", 3))
		return (set_texture(g, &g->cfg.so_path, s + 3));
	if (!ft_strncmp(s, "WE ", 3))
		return (set_texture(g, &g->cfg.we_path, s + 3));
	if (!ft_strncmp(s, "EA ", 3))
		return (set_texture(g, &g->cfg.ea_path, s + 3));
	if (!ft_strncmp(s, "F ", 2))
		return (set_color(g, &g->cfg.floor, s + 2));
	if (!ft_strncmp(s, "C ", 2))
		return (set_color(g, &g->cfg.ceiling, s + 2));
	return (0);
}

/*
** Verifies that all four textures and both colours were defined.
**
** Called by: parse_elements, once the element block has ended.
**
** Why: The renderer dereferences every texture path and both colours
**      unconditionally, so a missing one has to stop the program here.
*/
static void	check_config(t_game *g)
{
	if (!g->cfg.no_path || !g->cfg.so_path || !g->cfg.we_path
		|| !g->cfg.ea_path)
		err_exit(g, "missing texture definition");
	if (g->cfg.floor == -1 || g->cfg.ceiling == -1)
		err_exit(g, "missing floor or ceiling color");
}

/*
** Walks the scene lines while they are elements or blank, and returns the
** index at which the map begins.
**
** Called by: parse_scene.
**
** Why: It both fills g->cfg and locates the start of the map, which is the
**      boundary extract_map needs to do its work.
*/
int	parse_elements(t_game *g, char **lines)
{
	int	i;

	i = 0;
	while (lines[i])
	{
		if (is_empty_line(lines[i]))
			i++;
		else if (parse_one_element(g, lines[i]))
			i++;
		else
			break ;
	}
	check_config(g);
	return (i);
}
