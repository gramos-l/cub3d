/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Frees a NULL-terminated array of strings, then the array itself.
**
** Called by: free_game, and the failure paths of split_lines.
**
** Why: Both the array of file lines and the map share this layout, and it
**      stops at the first NULL so a partially filled array is freed
**      correctly too.
*/
void	free_arr(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

/*
** Releases every resource the game may hold, in reverse order of creation.
**
** Called by: close_game and err_exit.
**
** Why: Every pointer is guarded, which makes it safe to call at any point
**      after init_struct zeroed the struct, including before mlx exists.
**      That is what lets a single teardown serve both the parsing errors and
**      the normal exit.
*/
void	free_game(t_game *g)
{
	int	i;

	free_arr(g->file_lines);
	free_arr(g->map);
	free(g->cfg.no_path);
	free(g->cfg.so_path);
	free(g->cfg.we_path);
	free(g->cfg.ea_path);
	i = 0;
	while (i < 4)
	{
		if (g->tex[i].ptr)
			mlx_destroy_image(g->mlx, g->tex[i].ptr);
		i++;
	}
	if (g->frame.ptr)
		mlx_destroy_image(g->mlx, g->frame.ptr);
	if (g->win)
		mlx_destroy_window(g->mlx, g->win);
	if (g->mlx)
		destroy_display(g);
}

/*
** Prints "Error" and a message to stderr, frees everything and exits with
** status 1.
**
** Called by: every validation failure in the parser and in init_game.
**
** Why: The subject requires the "Error" line on file descriptor 2, and
**      funnelling all failures through one place means no error path can
**      exit while still holding memory.
*/
void	err_exit(t_game *g, char *msg)
{
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	free_game(g);
	exit(1);
}
