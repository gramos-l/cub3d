/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Sets the player direction and camera plane from the spawn character.
**
** Called by: set_player.
**
** Why: The plane is set to (-dir_y, dir_x) scaled by 0.66, which fixes both
**      the field of view and the handedness that the whole renderer assumes:
**      with y growing southwards, this is the convention under which the
**      image is not mirrored.
*/
static void	set_dir(t_player *p, char c)
{
	p->dir_x = 0;
	p->dir_y = 0;
	if (c == 'N')
		p->dir_y = -1;
	else if (c == 'S')
		p->dir_y = 1;
	else if (c == 'W')
		p->dir_x = -1;
	else
		p->dir_x = 1;
	p->plane_x = -p->dir_y * 0.66;
	p->plane_y = p->dir_x * 0.66;
}

/*
** Records the spawn position and orientation, then overwrites that cell with
** a 0.
**
** Called by: validate_map, on an N, S, E or W character.
**
** Why: Overwriting the cell turns the spawn into an ordinary walkable tile,
**      so check_closed and the DDA can treat it like any other piece of
**      floor.
*/
static void	set_player(t_game *g, int x, int y)
{
	set_dir(&g->pl, g->map[y][x]);
	g->pl.x = x + 0.5;
	g->pl.y = y + 0.5;
	g->map[y][x] = '0';
}

/*
** Fails if a floor cell touches the map border or a void cell.
**
** Called by: check_closed, for every floor cell.
**
** Why: That is precisely the condition under which a ray, or the player,
**      could escape the map.
*/
static void	check_neighbors(t_game *g, int x, int y)
{
	if (y == 0 || y == g->map_h - 1 || x == 0 || x == g->map_w - 1)
		err_exit(g, "map is not closed by walls");
	if (g->map[y - 1][x] == ' ' || g->map[y + 1][x] == ' '
		|| g->map[y][x - 1] == ' ' || g->map[y][x + 1] == ' ')
		err_exit(g, "map is not closed by walls");
}

/*
** Applies the neighbour test to every floor cell of the map.
**
** Called by: validate_map, after the spawn has been converted.
**
** Why: It has to run last, because the spawn cell only becomes a 0 once
**      set_player has seen it.
*/
static void	check_closed(t_game *g)
{
	int	x;
	int	y;

	y = -1;
	while (++y < g->map_h)
	{
		x = -1;
		while (++x < g->map_w)
		{
			if (g->map[y][x] == '0')
				check_neighbors(g, x, y);
		}
	}
}

/*
** Rejects unknown characters, requires exactly one spawn, then checks the
** map is closed.
**
** Called by: parse_scene, as the last parsing step.
**
** Why: The renderer indexes g->map without re-checking anything, so every
**      guarantee it depends on is established right here.
*/
void	validate_map(t_game *g)
{
	int	x;
	int	y;
	int	players;

	players = 0;
	y = -1;
	while (++y < g->map_h)
	{
		x = -1;
		while (++x < g->map_w)
		{
			if (!ft_strchr("01NSEW ", g->map[y][x]))
				err_exit(g, "invalid character in map");
			if (ft_strchr("NSEW", g->map[y][x]))
			{
				set_player(g, x, y);
				players++;
			}
		}
	}
	if (players != 1)
		err_exit(g, "map must contain exactly one player");
	check_closed(g);
}
