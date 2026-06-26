/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:49:16 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/06 11:32:08 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft.h"
# include <fcntl.h>
# include <mlx.h>
# include <unistd.h>

typedef struct s_colors
{
	char		*sym;
	long		*colors;
	int			nb;
}				t_colors;

typedef struct s_data
{
	void		*img;
	char		*addr;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
}				t_data;

typedef struct s_img
{
	void		*img;
	int			img_width;
	int			img_height;
}				t_img;

typedef struct s_player
{
	int			pos[2];
	int			on_exit;
	int			steps;
	int			nb_sprite;
	t_img		sprite[3];
}				t_player;

typedef struct s_map
{
	size_t		height;
	size_t		width;
	char		*file;
	char		**grid;
	t_player	player;
	int			player_num;
	int			collectibles;
	int			exit;
	t_img		background;
	t_img		wall;
	t_img		fish[3];
	t_img		exit_img[3];
	char		**path_grid;
	int			collectible_path;
	int			exit_path;
}				t_map;

typedef struct s_counter
{
	t_img		steps;
	t_img		numbers[10];
}				t_counter;

typedef struct s_mlx
{
	void		*mlx;
	void		*win;
	int			width;
	int			height;
	int			end;
	int			refresh;
	int			center[2];
	int			sprite_chg;
	t_counter	counter;
	t_map		map;
	t_img		win_msg;
}				t_mlx;

// INIT
void			init_counter(t_mlx *app);
void			init_moving(t_mlx *app);
void			init_sprites(t_mlx *app, t_map *map);
void			init_app(t_mlx *app);

// UTILS
void			app_close(t_mlx *app, int status);
int				keypress(int keycode, t_mlx *app);
int				x_pressed(t_mlx *app);
void			error(t_mlx *app, char *msg);
void			free_grid(char **grid, int nb_lines);
void			verify_mapfile(char *file);

// PARSING
void			get_map_size(t_mlx *app);
void			check_item_nb(t_mlx *app);
void			verify_map(t_mlx *app);
void			test_all_paths(t_map *map, int i, int j);
void			init_path_grid(t_map *map);
void			check_items_path(t_mlx *app);
void			parsing(t_mlx *app);

// MOVING
void			move(t_mlx *app, int x, int y);

// GRAPHIC
void			put_image_grid(t_mlx *app, t_img img, int x, int y);
void			put_image_px(t_mlx *app, t_img img, int x, int y);
void			win(t_mlx *app);
int				refresh(t_mlx *app);
void			draw_background(t_mlx *app);
void			draw_walls(t_mlx *app);
void			draw_c_and_e(t_mlx *app);
void			draw_player(t_mlx *app);
void			draw_counter(t_mlx *app);
void			ft_putnbr_img(t_mlx *app, int n, int *pos);

// DEBUG
void			print_grid(t_map *map);

#endif