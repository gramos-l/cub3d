/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Loads one .xpm file into an mlx image and caches its raw pixel buffer.
**
** Called by: load_textures, once per wall texture.
**
** Why: Reading pixels straight out of addr is far cheaper than one mlx call
**      per pixel, and the width and height it fills in are what let
**      draw_wall scale the texture to the column.
*/
static void	load_one(t_game *g, t_img *t, char *path)
{
	t->ptr = mlx_xpm_file_to_image(g->mlx, path, &t->width, &t->height);
	if (!t->ptr)
		err_exit(g, "failed to load texture (must be a valid .xpm file)");
	t->addr = mlx_get_data_addr(t->ptr, &t->bpp, &t->line_len, &t->endian);
}

/*
** Loads the four wall textures in NO, SO, WE, EA order.
**
** Called by: init_game.
**
** Why: That order is what gives the tex[] indexes returned by tex_index
**      their meaning; changing it would put the wrong texture on every wall.
*/
static void	load_textures(t_game *g)
{
	load_one(g, &g->tex[0], g->cfg.no_path);
	load_one(g, &g->tex[1], g->cfg.so_path);
	load_one(g, &g->tex[2], g->cfg.we_path);
	load_one(g, &g->tex[3], g->cfg.ea_path);
}

/*
** Creates the mlx context, the window and the frame buffer, then loads the
** textures.
**
** Called by: main, once parsing has succeeded.
**
** Why: Everything here needs a valid scene, and doing it after parsing means
**      a bad scene is reported with no half-built window left on screen.
*/
void	init_game(t_game *g)
{
	g->mlx = mlx_init();
	if (!g->mlx)
		err_exit(g, "mlx initialization failed");
	g->win = mlx_new_window(g->mlx, WIN_W, WIN_H, "cub3D");
	if (!g->win)
		err_exit(g, "window creation failed");
	g->frame.ptr = mlx_new_image(g->mlx, WIN_W, WIN_H);
	if (!g->frame.ptr)
		err_exit(g, "image creation failed");
	g->frame.addr = mlx_get_data_addr(g->frame.ptr, &g->frame.bpp,
			&g->frame.line_len, &g->frame.endian);
	g->frame.width = WIN_W;
	g->frame.height = WIN_H;
	load_textures(g);
}
