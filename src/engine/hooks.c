/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Marks a key as held down, or quits the program on ESC.
**
** Called by: mlx, on every key-down event.
**
** Why: It only records state rather than acting on it; the motion itself
**      happens in update, which is what makes holding a key move smoothly
**      and lets several keys be combined.
*/
int	key_press(int key, t_game *g)
{
	if (key == KEY_ESC)
		close_game(g);
	if (key == KEY_W)
		g->keys.w = 1;
	if (key == KEY_A)
		g->keys.a = 1;
	if (key == KEY_S)
		g->keys.s = 1;
	if (key == KEY_D)
		g->keys.d = 1;
	if (key == KEY_LEFT)
		g->keys.left = 1;
	if (key == KEY_RIGHT)
		g->keys.right = 1;
	return (0);
}

/*
** Clears the held flag for a key.
**
** Called by: mlx, on every key-up event.
**
** Why: Without it a key would stay held forever, since key_press is the only
**      other writer of that state.
*/
int	key_release(int key, t_game *g)
{
	if (key == KEY_W)
		g->keys.w = 0;
	if (key == KEY_A)
		g->keys.a = 0;
	if (key == KEY_S)
		g->keys.s = 0;
	if (key == KEY_D)
		g->keys.d = 0;
	if (key == KEY_LEFT)
		g->keys.left = 0;
	if (key == KEY_RIGHT)
		g->keys.right = 0;
	return (0);
}

/*
** Frees every resource and exits with status 0.
**
** Called by: key_press on ESC, and mlx on the window close event.
**
** Why: It is the only clean exit path, so both ways of quitting release
**      exactly the same resources.
*/
int	close_game(t_game *g)
{
	free_game(g);
	exit(0);
}

/*
** Advances the player and redraws the frame.
**
** Called by: mlx, once per iteration of its event loop.
**
** Why: It is the single point where recorded input is turned into motion,
**      which keeps movement logic out of the event callbacks.
*/
int	update(t_game *g)
{
	move_player(g);
	rotate_player(g);
	render_frame(g);
	return (0);
}

/*
** Registers the key, window-close and loop callbacks with mlx.
**
** Called by: main, after init_game.
**
** Why: It has to run after the window exists, because three of the four
**      hooks are attached to that window.
*/
void	setup_hooks(t_game *g)
{
	mlx_hook(g->win, 2, 1L << 0, key_press, g);
	mlx_hook(g->win, 3, 1L << 1, key_release, g);
	mlx_hook(g->win, 17, 0, close_game, g);
	mlx_loop_hook(g->mlx, update, g);
}
