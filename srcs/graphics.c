/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 22:34:35 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/03 18:48:34 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	draw_background(t_mlx *app)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < app->map.height)
	{
		j = 0;
		while (j < app->map.width)
		{
			put_image_grid(app, app->map.background, j, i);
			j++;
		}
		i++;
	}
}

void	draw_walls(t_mlx *app)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < app->map.height)
	{
		j = 0;
		while (j < app->map.width)
		{
			if (app->map.grid[i][j] == '1')
				put_image_grid(app, app->map.wall, j, i);
			j++;
		}
		i++;
	}
}

void	draw_c_and_e(t_mlx *app)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < app->map.height)
	{
		j = 0;
		while (j < app->map.width)
		{
			if (app->map.grid[i][j] == 'C')
				put_image_grid(app, app->map.fish[app->map.player.nb_sprite], j,
					i);
			if (app->map.grid[i][j] == 'E')
				put_image_grid(app,
					app->map.exit_img[app->map.player.nb_sprite], j, i);
			j++;
		}
		i++;
	}
}

void	draw_player(t_mlx *app)
{
	put_image_grid(app, app->map.player.sprite[app->map.player.nb_sprite],
		app->map.player.pos[1], app->map.player.pos[0]);
}

void	draw_counter(t_mlx *app)
{
	int	pos;

	pos = 0;
	put_image_px(app, app->counter.steps, 0, 10);
	ft_putnbr_img(app, app->map.player.steps, &pos);
}
