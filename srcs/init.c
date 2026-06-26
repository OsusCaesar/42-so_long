/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 22:32:02 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/04 12:17:40 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_counter(t_mlx *app)
{
	int		i;
	char	*file;

	file = ft_strdup("./assets/xpm/0.xpm");
	i = 0;
	while (i < 10)
	{
		file[13] = i + '0';
		app->counter.numbers[i].img = mlx_xpm_file_to_image(app->mlx, file,
				&app->counter.numbers[i].img_width,
				&app->counter.numbers[i].img_height);
		i++;
	}
	free(file);
	app->counter.steps.img = mlx_xpm_file_to_image(app->mlx,
			"./assets/xpm/steps.xpm", &app->counter.steps.img_width,
			&app->counter.steps.img_height);
}

void	free3(char *s1, char *s2, char *s3)
{
	free(s1);
	free(s2);
	free(s3);
}

void	init_moving(t_mlx *app)
{
	int		i;
	char	*f_player;
	char	*f_exit;
	char	*f_collectible;

	i = 0;
	f_player = ft_strdup("./assets/xpm/player0.xpm");
	f_exit = ft_strdup("./assets/xpm/exit0.xpm");
	f_collectible = ft_strdup("./assets/xpm/collectible0.xpm");
	while (i < 3)
	{
		f_player[19] = i + '0';
		f_exit[17] = i + '0';
		f_collectible[24] = i + '0';
		app->map.player.sprite[i].img = mlx_xpm_file_to_image(app->mlx,
				f_player, &app->map.player.sprite[i].img_width,
				&app->map.player.sprite[i].img_height);
		app->map.fish[i].img = mlx_xpm_file_to_image(app->mlx, f_collectible,
				&app->map.fish[i].img_width, &app->map.fish[i].img_height);
		app->map.exit_img[i].img = mlx_xpm_file_to_image(app->mlx, f_exit,
				&app->map.exit_img[i].img_width,
				&app->map.exit_img[i].img_height);
		i++;
	}
	free3(f_player, f_exit, f_collectible);
}

void	init_sprites(t_mlx *app, t_map *map)
{
	map->background.img = mlx_xpm_file_to_image(app->mlx,
			"./assets/xpm/background.xpm", &map->background.img_width,
			&map->background.img_height);
	map->wall.img = mlx_xpm_file_to_image(app->mlx, "./assets/xpm/wall.xpm",
			&map->wall.img_width, &map->wall.img_height);
	app->win_msg.img = mlx_xpm_file_to_image(app->mlx, "./assets/xpm/win.xpm",
			&app->win_msg.img_width, &app->win_msg.img_height);
	init_moving(app);
	init_counter(app);
}

void	init_app(t_mlx *app)
{
	app->end = 0;
	app->map.player.steps = 0;
	app->map.player.on_exit = 0;
	app->map.player.nb_sprite = 0;
	app->sprite_chg = 0;
	app->refresh = 1;
	app->center[0] = 0;
	app->center[1] = 0;
	app->width = app->map.background.img_width * app->map.width;
	if (app->width < app->win_msg.img_width)
	{
		app->center[1] = (app->win_msg.img_width - app->width) / 2;
		app->width = app->win_msg.img_width;
	}
	app->height = app->map.background.img_height * app->map.height;
	if (app->height < app->win_msg.img_height)
	{
		app->center[0] = (app->win_msg.img_height - app->height) / 2;
		app->height = app->win_msg.img_height;
	}
}
