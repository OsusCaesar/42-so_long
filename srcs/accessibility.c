/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   accessibility.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 18:33:18 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/04 14:06:27 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	print_grid(t_map *map)
{
	size_t	i;

	i = 0;
	while (i < map->height)
	{
		ft_putstr_fd(map->path_grid[i], 1);
		i++;
	}
}

void	test_all_paths(t_map *map, int i, int j)
{
	if (map->path_grid[i][j] == '1'
		|| (map->collectible_path == map->collectibles && map->exit_path == 1))
		return ;
	if (map->path_grid[i][j] == 'C')
		map->collectible_path++;
	if (map->path_grid[i][j] == 'E')
		map->exit_path++;
	map->path_grid[i][j] = '1';
	test_all_paths(map, i - 1, j);
	test_all_paths(map, i, j - 1);
	test_all_paths(map, i + 1, j);
	test_all_paths(map, i, j + 1);
}

void	init_path_grid(t_map *map)
{
	size_t	i;

	i = 0;
	map->path_grid = malloc(sizeof(char *) * map->height);
	while (i < map->height)
	{
		map->path_grid[i] = ft_strdup(map->grid[i]);
		i++;
	}
	map->collectible_path = 0;
	map->exit_path = 0;
}

void	check_items_path(t_mlx *app)
{
	free_grid(app->map.path_grid, app->map.height);
	if (app->map.collectible_path != app->map.collectibles)
		error(app, "Error\nNot all collectibles are accessible.");
	if (app->map.exit_path != 1)
		error(app, "Error\nThe exit is not accessible.");
}
