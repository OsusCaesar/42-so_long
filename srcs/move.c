/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 16:21:54 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/03 18:49:20 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move(t_mlx *app, int x, int y)
{
	int	i;
	int	j;

	i = app->map.player.pos[0];
	j = app->map.player.pos[1];
	if (app->map.grid[i + y][j + x] == '1')
		return ;
	if (app->map.grid[i + y][j + x] == 'C')
		app->map.collectibles--;
	if (app->map.player.on_exit == 1)
		app->map.player.on_exit = 2;
	if (app->map.grid[i + y][j + x] == 'E')
		app->map.player.on_exit = 1;
	if (app->map.player.on_exit == 2)
	{
		app->map.grid[i][j] = 'E';
		app->map.player.on_exit = 0;
	}
	else
		app->map.grid[i][j] = '0';
	app->map.grid[i + y][j + x] = 'P';
	app->map.player.pos[0] = i + y;
	app->map.player.pos[1] = j + x;
	app->map.player.steps++;
	app->refresh = 1;
}
