/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reads one decimal colour component and advances the cursor past it.
**
** Called by: set_color, once per component.
**
** Why: It centralises the length and range check, one to three digits and at
**      most 255, so all three components are validated identically.
*/
static int	read_component(t_game *g, char **s)
{
	int	val;
	int	digits;

	val = 0;
	digits = 0;
	while (ft_isdigit(**s))
	{
		val = val * 10 + (**s - '0');
		(*s)++;
		digits++;
	}
	if (digits == 0 || digits > 3 || val > 255)
		err_exit(g, "color component must be a number in range [0,255]");
	return (val);
}

/*
** Parses an "R,G,B" string into a packed 0xRRGGBB integer stored in *slot.
**
** Called by: parse_one_element, for the F and C identifiers.
**
** Why: F and C are the only numeric identifiers in the file and share both
**      their format and their duplicate check, which the *slot != -1 test
**      performs.
*/
int	set_color(t_game *g, int *slot, char *s)
{
	int	rgb[3];
	int	i;

	if (*slot != -1)
		err_exit(g, "duplicate color definition");
	i = 0;
	while (i < 3)
	{
		s = skip_spaces(s);
		rgb[i] = read_component(g, &s);
		s = skip_spaces(s);
		if (i < 2 && *s != ',')
			err_exit(g, "color must be three comma separated values");
		if (i < 2)
			s++;
		i++;
	}
	if (*s != '\0')
		err_exit(g, "unexpected characters after color definition");
	*slot = (rgb[0] << 16) | (rgb[1] << 8) | rgb[2];
	return (1);
}
