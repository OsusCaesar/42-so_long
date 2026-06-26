/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 15:48:43 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/05 16:06:17 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int ac, char **av)
{
	t_mlx	app;

	if (ac != 2)
	{
		ft_putendl_fd("Error\n(Only) map file expected.", STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
	verify_mapfile(av[1]);
	app.mlx = mlx_init();
	app.map.file = av[1];
	app.win = NULL;
	app.map.grid = NULL;
	init_sprites(&app, &app.map);
	parsing(&app);
	init_app(&app);
	app.win = mlx_new_window(app.mlx, app.width, app.height, "so_long");
	mlx_hook(app.win, 2, 1L << 0, keypress, &app);
	mlx_hook(app.win, 17, 1L << 0, x_pressed, &app);
	mlx_loop_hook(app.mlx, refresh, &app);
	mlx_loop(app.mlx);
	return (0);
}
