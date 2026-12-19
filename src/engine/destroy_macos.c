/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy_macos.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** No-op counterpart to the Linux display teardown.
**
** Called by: free_game, whenever g->mlx was created.
**
** Why: The macOS minilibx offers no mlx_destroy_display, so the handle
**      simply cannot be released. The empty body keeps free_game identical
**      on both platforms instead of scattering ifdefs through it.
*/
void	destroy_display(t_game *g)
{
	(void)g;
}
