/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 18:34:16 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/04 13:29:41 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	destroy_images(t_mlx *app)
{
	int	i;

	i = 0;
	while (i < 3)
	{
		mlx_destroy_image(app->mlx, app->map.exit_img[i].img);
		mlx_destroy_image(app->mlx, app->map.player.sprite[i].img);
		mlx_destroy_image(app->mlx, app->map.fish[i].img);
		mlx_destroy_image(app->mlx, app->counter.numbers[i++].img);
	}
	while (i < 10)
		mlx_destroy_image(app->mlx, app->counter.numbers[i++].img);
	mlx_destroy_image(app->mlx, app->map.background.img);
	mlx_destroy_image(app->mlx, app->map.wall.img);
	mlx_destroy_image(app->mlx, app->win_msg.img);
	mlx_destroy_image(app->mlx, app->counter.steps.img);
}

void	app_close(t_mlx *app, int status)
{
	destroy_images(app);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	mlx_destroy_display(app->mlx);
	free(app->mlx);
	if (app->map.grid)
		free_grid(app->map.grid, app->map.height);
	exit(status);
}

int	x_pressed(t_mlx *app)
{
	app_close(app, 0);
	return (0);
}

int	keypress(int keycode, t_mlx *app)
{
	if (keycode == 65307)
		app_close(app, 0);
	if (!app->end && (keycode == 119 || keycode == 65362))
	{
		move(app, 0, -1);
	}
	if (!app->end && (keycode == 97 || keycode == 65361))
	{
		move(app, -1, 0);
	}
	if (!app->end && (keycode == 115 || keycode == 65364))
	{
		move(app, 0, 1);
	}
	if (!app->end && (keycode == 100 || keycode == 65363))
	{
		move(app, 1, 0);
	}
	if (app->map.player.on_exit == 1 && app->map.collectibles == 0)
		app->end = 1;
	return (0);
}

void	error(t_mlx *app, char *msg)
{
	ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	app_close(app, 1);
}
