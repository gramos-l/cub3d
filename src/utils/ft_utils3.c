/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns a pointer to the first byte of s that is not a space or a tab.
**
** Called by: parse_one_element, set_texture and set_color.
**
** Why: An identifier and its value may be separated by any run of blanks, so
**      every parser skips them the same way.
*/
char	*skip_spaces(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (s);
}

/*
** Reports whether a line contains nothing but spaces and tabs.
**
** Called by: parse_elements and find_map_end.
**
** Why: A blank line is legal between elements but not inside the map, and
**      both checks have to agree on what blank means. Treating a whitespace-
**      only line as blank is what stops a map split in two by a line of
**      spaces from being accepted.
*/
int	is_empty_line(char *s)
{
	while (*s == ' ' || *s == '\t')
		s++;
	return (*s == '\0');
}
