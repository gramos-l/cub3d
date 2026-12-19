/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Picks the step direction for each axis and the distance to the first grid
** line.
**
** Called by: init_ray.
**
** Why: The DDA needs its initial side distances measured from the player's
**      position inside the current cell, and that offset is taken from the
**      opposite edge depending on the sign of the ray.
*/
static void	set_steps(t_game *g, t_ray *r)
{
	if (r->dir_x < 0)
	{
		r->step_x = -1;
		r->side_x = (g->pl.x - r->map_x) * r->delta_x;
	}
	else
	{
		r->step_x = 1;
		r->side_x = (r->map_x + 1.0 - g->pl.x) * r->delta_x;
	}
	if (r->dir_y < 0)
	{
		r->step_y = -1;
		r->side_y = (g->pl.y - r->map_y) * r->delta_y;
	}
	else
	{
		r->step_y = 1;
		r->side_y = (r->map_y + 1.0 - g->pl.y) * r->delta_y;
	}
}

/*
** Builds the ray for screen column x and prepares the DDA state.
**
** Called by: render_frame, once per column.
**
** Why: camera_x maps the column onto [-1, 1] across the camera plane, and
**      that mapping is what produces the perspective. The 1e30 fallbacks
**      stand in for an infinite step on a ray that is exactly axis-parallel.
*/
void	init_ray(t_game *g, t_ray *r, int x)
{
	double	camera_x;

	camera_x = 2.0 * x / WIN_W - 1.0;
	r->dir_x = g->pl.dir_x + g->pl.plane_x * camera_x;
	r->dir_y = g->pl.dir_y + g->pl.plane_y * camera_x;
	r->map_x = (int)g->pl.x;
	r->map_y = (int)g->pl.y;
	r->delta_x = 1e30;
	if (r->dir_x != 0)
		r->delta_x = fabs(1.0 / r->dir_x);
	r->delta_y = 1e30;
	if (r->dir_y != 0)
		r->delta_y = fabs(1.0 / r->dir_y);
	set_steps(g, r);
}

/*
** Steps the ray cell by cell until it hits a wall or leaves the map.
**
** Called by: render_frame, after init_ray.
**
** Why: The bounds test makes the loop terminate even on a map the validator
**      would have rejected, so it can never read outside g->map.
*/
void	do_dda(t_game *g, t_ray *r)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (r->side_x < r->side_y)
		{
			r->side_x += r->delta_x;
			r->map_x += r->step_x;
			r->side = 0;
		}
		else
		{
			r->side_y += r->delta_y;
			r->map_y += r->step_y;
			r->side = 1;
		}
		if (r->map_x < 0 || r->map_x >= g->map_w || r->map_y < 0
			|| r->map_y >= g->map_h)
			hit = 1;
		else if (g->map[r->map_y][r->map_x] != '0')
			hit = 1;
	}
}

/*
** Turns the hit into a perpendicular distance, a column height and a texture
** offset.
**
** Called by: render_frame, after do_dda.
**
** Why: Using the perpendicular distance rather than the euclidean one is
**      what removes the fisheye distortion. perp is clamped away from zero
**      so line_h cannot blow up, and line_h is a double so that a wall
**      further away than WIN_H does not round down to a zero divisor in
**      draw_wall.
*/
void	calc_wall(t_game *g, t_ray *r)
{
	if (r->side == 0)
		r->perp = r->side_x - r->delta_x;
	else
		r->perp = r->side_y - r->delta_y;
	if (r->perp < 1e-6)
		r->perp = 1e-6;
	r->line_h = WIN_H / r->perp;
	r->start = (int)(-r->line_h / 2 + WIN_H / 2);
	if (r->start < 0)
		r->start = 0;
	r->end = (int)(r->line_h / 2 + WIN_H / 2);
	if (r->end >= WIN_H)
		r->end = WIN_H - 1;
	if (r->side == 0)
		r->wall_x = g->pl.y + r->perp * r->dir_y;
	else
		r->wall_x = g->pl.x + r->perp * r->dir_x;
	r->wall_x -= floor(r->wall_x);
}
