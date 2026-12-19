/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Maps the hit side and the ray direction to the index of that wall face's
** texture.
**
** Called by: draw_wall.
**
** Why: A ray travelling south hits a north-facing wall, so the face is
**      always the opposite of the direction of travel. This is what puts NO,
**      SO, WE and EA on the correct walls.
*/
static int	tex_index(t_ray *r)
{
	if (r->side == 1)
	{
		if (r->dir_y > 0)
			return (0);
		return (1);
	}
	if (r->dir_x > 0)
		return (2);
	return (3);
}

/*
** Converts the fractional hit position into a texture column, mirrored on
** the faces that need it.
**
** Called by: draw_wall.
**
** Why: Screen-right corresponds to +y on a west face but to -x on a north
**      face, so two of the four faces have to be flipped or their texture
**      would appear mirrored.
*/
static int	get_tex_x(t_ray *r, t_img *t)
{
	int	tex_x;

	tex_x = (int)(r->wall_x * t->width);
	if ((r->side == 0 && r->dir_x < 0) || (r->side == 1 && r->dir_y > 0))
		tex_x = t->width - tex_x - 1;
	if (tex_x < 0)
		tex_x = 0;
	if (tex_x >= t->width)
		tex_x = t->width - 1;
	return (tex_x);
}

/*
** Reads one pixel out of a texture, clamping the row into range.
**
** Called by: draw_wall, for every pixel of the column.
**
** Why: The clamp is the last guard against indexing past the image when the
**      accumulated texture step runs beyond its height.
*/
static int	get_tex_color(t_img *t, int x, int y)
{
	char	*px;

	if (y < 0)
		y = 0;
	if (y >= t->height)
		y = t->height - 1;
	px = t->addr + (y * t->line_len + x * (t->bpp / 8));
	return (*(unsigned int *)px);
}

/*
** Draws the textured part of one screen column, from start to end.
**
** Called by: draw_column, between the ceiling and the floor.
**
** Why: This is where the texture is sampled per pixel; step is the ratio
**      between texture rows and screen pixels, taken from line_h, and pos is
**      seeded so that a wall taller than the screen is sampled from its
**      true, off-screen top.
*/
void	draw_wall(t_game *g, t_ray *r, int x)
{
	t_img	*t;
	double	step;
	double	pos;
	int		tex_x;
	int		y;

	t = &g->tex[tex_index(r)];
	tex_x = get_tex_x(r, t);
	step = (double)t->height / r->line_h;
	pos = (r->start - WIN_H / 2.0 + r->line_h / 2.0) * step;
	y = r->start;
	while (y <= r->end)
	{
		put_pixel(&g->frame, x, y, get_tex_color(t, tex_x, (int)pos));
		pos += step;
		y++;
	}
}
