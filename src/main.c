/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Zeroes the whole t_game struct and marks both colour slots as undefined.
**
** Called by: main, before any parsing happens.
**
** Why: err_exit may run before a single allocation has been made, and every
**      guard in free_game relies on those pointers already being NULL. The
**      -1 sentinel is what lets set_color tell a missing colour from a
**      duplicate one, which a 0 could not do because 0 is the valid colour
**      black.
*/
static void	init_struct(t_game *g)
{
	ft_bzero(g, sizeof(t_game));
	g->cfg.floor = -1;
	g->cfg.ceiling = -1;
}

/*
** Entry point: checks the argument count, parses the scene, brings up mlx,
** installs the hooks, draws the first frame and enters the event loop.
**
** Called by: the C runtime.
**
** Why: It owns the single t_game instance, which lives on main's stack for
**      the whole run so no global state is needed.
*/
int	main(int argc, char **argv)
{
	t_game	g;

	init_struct(&g);
	if (argc != 2)
		err_exit(&g, "usage: ./cub3D <scene>.cub");
	parse_scene(&g, argv[1]);
	init_game(&g);
	setup_hooks(&g);
	render_frame(&g);
	mlx_loop(g.mlx);
	return (0);
}
