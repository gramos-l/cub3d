/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gramos-l <gramos-l@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 12:00:00 by gramos-l          #+#    #+#             */
/*   Updated: 2026/08/18 12:00:00 by gramos-l         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include "mlx.h"

# define WIN_W 1024
# define WIN_H 768
# define MOVE_SPEED 0.055
# define ROT_SPEED 0.04

# ifdef __APPLE__
#  define KEY_ESC 53
#  define KEY_W 13
#  define KEY_A 0
#  define KEY_S 1
#  define KEY_D 2
#  define KEY_LEFT 123
#  define KEY_RIGHT 124
# else
#  define KEY_ESC 65307
#  define KEY_W 119
#  define KEY_A 97
#  define KEY_S 115
#  define KEY_D 100
#  define KEY_LEFT 65361
#  define KEY_RIGHT 65363
# endif

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_config
{
	char	*no_path;
	char	*so_path;
	char	*we_path;
	char	*ea_path;
	int		floor;
	int		ceiling;
}	t_config;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_keys
{
	int	w;
	int	a;
	int	s;
	int	d;
	int	left;
	int	right;
}	t_keys;

typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	double	delta_x;
	double	delta_y;
	double	side_x;
	double	side_y;
	double	perp;
	double	wall_x;
	double	line_h;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	int		side;
	int		start;
	int		end;
}	t_ray;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[4];
	char		**file_lines;
	char		**map;
	int			map_w;
	int			map_h;
	t_config	cfg;
	t_player	pl;
	t_keys		keys;
}	t_game;

void	parse_scene(t_game *g, char *path);
char	*read_all(int fd);
char	**split_lines(char *content);
int		parse_elements(t_game *g, char **lines);
int		set_color(t_game *g, int *slot, char *s);
void	extract_map(t_game *g, char **lines, int start);
void	validate_map(t_game *g);

void	init_game(t_game *g);
void	setup_hooks(t_game *g);
int		key_press(int key, t_game *g);
int		key_release(int key, t_game *g);
int		close_game(t_game *g);
int		update(t_game *g);
void	move_player(t_game *g);
void	rotate_player(t_game *g);
void	init_ray(t_game *g, t_ray *r, int x);
void	do_dda(t_game *g, t_ray *r);
void	calc_wall(t_game *g, t_ray *r);
void	render_frame(t_game *g);
void	draw_column(t_game *g, t_ray *r, int x);
void	draw_wall(t_game *g, t_ray *r, int x);
void	put_pixel(t_img *img, int x, int y, int color);
void	destroy_display(t_game *g);

size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
int		ft_strncmp(const char *a, const char *b, size_t n);
char	*ft_strchr(const char *s, int c);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	ft_bzero(void *s, size_t n);
void	*ft_calloc(size_t count, size_t size);
char	*ft_substr(const char *s, unsigned int start, size_t len);
int		ft_isdigit(int c);
void	ft_putstr_fd(char *s, int fd);
char	*skip_spaces(char *s);
int		is_empty_line(char *s);
void	free_arr(char **arr);
void	free_game(t_game *g);
void	err_exit(t_game *g, char *msg);

#endif
