/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Writes one colour into the frame buffer, ignoring out-of-range
** coordinates.
**
** Called by: draw_column and draw_wall.
**
** Why: Writing into addr directly is what makes redrawing a full 1024x768
**      image every frame affordable, and the bounds test keeps a bad column
**      from corrupting memory next to the buffer.
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return ;
	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

/*
** Paints one screen column in three parts: ceiling, wall, floor.
**
** Called by: render_frame, once per column.
**
** Why: Splitting at start and end means every pixel of the column is written
**      exactly once, so the frame needs no separate clearing pass.
*/
void	draw_column(t_game *g, t_ray *r, int x)
{
	int	y;

	y = 0;
	while (y < r->start)
	{
		put_pixel(&g->frame, x, y, g->cfg.ceiling);
		y++;
	}
	draw_wall(g, r, x);
	y = r->end + 1;
	while (y < WIN_H)
	{
		put_pixel(&g->frame, x, y, g->cfg.floor);
		y++;
	}
}

/*
** Casts one ray per column, draws it, and pushes the finished image to the
** window.
**
** Called by: main for the very first frame, and update for every frame after
**            that.
**
** Why: A single t_ray on the stack is reused for all 1024 columns, so
**      drawing a frame allocates nothing at all.
*/
void	render_frame(t_game *g)
{
	int		x;
	t_ray	ray;

	x = 0;
	while (x < WIN_W)
	{
		init_ray(g, &ray, x);
		do_dda(g, &ray);
		calc_wall(g, &ray);
		draw_column(g, &ray, x);
		x++;
	}
	mlx_put_image_to_window(g->mlx, g->win, g->frame.ptr, 0, 0);
}
