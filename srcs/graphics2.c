/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 22:37:36 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/03 17:12:13 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	put_image_grid(t_mlx *app, t_img img, int x, int y)
{
	int	i;
	int	j;

	i = app->center[0] + (y * img.img_height);
	j = app->center[1] + (x * img.img_width);
	mlx_put_image_to_window(app->mlx, app->win, img.img, j, i);
}

void	put_image_px(t_mlx *app, t_img img, int x, int y)
{
	int	i;
	int	j;

	i = app->center[0] + y;
	j = app->center[1] + x;
	mlx_put_image_to_window(app->mlx, app->win, img.img, j, i);
}

void	ft_putnbr_img(t_mlx *app, int n, int *pos)
{
	if (n > 9)
		ft_putnbr_img(app, n / 10, pos);
	put_image_px(app, app->counter.numbers[n % 10], app->counter.steps.img_width
		+ (*pos) * app->counter.numbers[0].img_width, 10);
	*pos += 1;
}

int	refresh(t_mlx *app)
{
	if (app->refresh)
	{
		draw_background(app);
		draw_walls(app);
		ft_putnbr_fd(app->map.player.steps, 1);
		ft_putchar_fd('\n', 1);
		if (app->end == 1)
			win(app);
		draw_counter(app);
		app->refresh = 0;
	}
	if (!app->end)
	{
		app->sprite_chg++;
		draw_player(app);
		draw_c_and_e(app);
	}
	if (app->sprite_chg == 5000)
	{
		app->sprite_chg = 0;
		app->map.player.nb_sprite = (app->map.player.nb_sprite + 1) % 3;
	}
	return (0);
}

void	win(t_mlx *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->win_msg.img, (app->width
			- app->win_msg.img_width) / 2, (app->height
			- app->win_msg.img_height) / 2);
}
