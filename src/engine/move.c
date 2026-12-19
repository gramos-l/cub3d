/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reports whether a world position falls on a floor cell.
**
** Called by: try_move, once per axis.
**
** Why: The bounds test comes first, so a position outside the map is
**      rejected before g->map is ever indexed with it.
*/
static int	walkable(t_game *g, double x, double y)
{
	int	cx;
	int	cy;

	cx = (int)x;
	cy = (int)y;
	if (cx < 0 || cx >= g->map_w || cy < 0 || cy >= g->map_h)
		return (0);
	return (g->map[cy][cx] == '0');
}

/*
** Applies a movement vector, testing each axis separately.
**
** Called by: move_player, for all four movement keys.
**
** Why: Testing the axes apart is what lets the player slide along a wall
**      instead of sticking to it, and it also stops a diagonal move from
**      cutting through the corner where two walls meet.
*/
static void	try_move(t_game *g, double dx, double dy)
{
	double	nx;
	double	ny;

	nx = g->pl.x + dx;
	ny = g->pl.y + dy;
	if (walkable(g, nx, g->pl.y))
		g->pl.x = nx;
	if (walkable(g, g->pl.x, ny))
		g->pl.y = ny;
}

/*
** Turns the held movement keys into translation along the view and strafe
** vectors.
**
** Called by: update, every frame.
**
** Why: Deriving both vectors from the current direction is what keeps
**      movement relative to where the player is looking.
*/
void	move_player(t_game *g)
{
	if (g->keys.w)
		try_move(g, g->pl.dir_x * MOVE_SPEED, g->pl.dir_y * MOVE_SPEED);
	if (g->keys.s)
		try_move(g, -g->pl.dir_x * MOVE_SPEED, -g->pl.dir_y * MOVE_SPEED);
	if (g->keys.a)
		try_move(g, g->pl.dir_y * MOVE_SPEED, -g->pl.dir_x * MOVE_SPEED);
	if (g->keys.d)
		try_move(g, -g->pl.dir_y * MOVE_SPEED, g->pl.dir_x * MOVE_SPEED);
}

/*
** Rotates the direction and the camera plane by a radians.
**
** Called by: rotate_player.
**
** Why: Both vectors have to turn by the same angle or the field of view
**      would shear. old_dir and old_plane hold the pre-rotation x
**      components, since the second line of each pair still needs the
**      original value.
*/
static void	rotate(t_game *g, double a)
{
	double	old_dir;
	double	old_plane;

	old_dir = g->pl.dir_x;
	g->pl.dir_x = g->pl.dir_x * cos(a) - g->pl.dir_y * sin(a);
	g->pl.dir_y = old_dir * sin(a) + g->pl.dir_y * cos(a);
	old_plane = g->pl.plane_x;
	g->pl.plane_x = g->pl.plane_x * cos(a) - g->pl.plane_y * sin(a);
	g->pl.plane_y = old_plane * sin(a) + g->pl.plane_y * cos(a);
}

/*
** Applies a left or right turn from the held arrow keys.
**
** Called by: update, every frame.
**
** Why: A positive angle turns the view right because y grows southwards in
**      map space, so the sign of ROT_SPEED is what maps each arrow to the
**      expected direction.
*/
void	rotate_player(t_game *g)
{
	if (g->keys.left)
		rotate(g, -ROT_SPEED);
	if (g->keys.right)
		rotate(g, ROT_SPEED);
}
