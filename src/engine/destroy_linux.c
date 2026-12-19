/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy_linux.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Releases the X11 display connection and frees the mlx handle.
**
** Called by: free_game, whenever g->mlx was created.
**
** Why: minilibx-linux leaks the connection unless it is closed explicitly.
**      It lives in its own file because the macOS port exposes no equivalent
**      call, so the Makefile picks one implementation per platform.
*/
void	destroy_display(t_game *g)
{
	mlx_destroy_display(g->mlx);
	free(g->mlx);
}
