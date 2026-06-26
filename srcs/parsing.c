/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 18:29:43 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/04 14:07:21 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

size_t	get_line_length(char *line)
{
	size_t	len;

	len = ft_strlen(line);
	if (line[len - 1] == '\n')
		len--;
	return (len);
}

void	get_map_size(t_mlx *app)
{
	char	*line;
	int		fd;

	fd = open(app->map.file, O_RDONLY);
	if (fd < 0)
		error(app, "Error\nCould not open map file");
	if (read(fd, NULL, 0) < 0)
		error(app, "Error\nCould not read map file");
	app->map.height = 0;
	line = get_next_line(fd);
	app->map.width = get_line_length(line);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
		if (line && get_line_length(line) != app->map.width)
		{
			free(line);
			error(app, "Error\nMap is not a rectangle.");
		}
		(app->map.height)++;
	}
	close(fd);
	if (app->map.height == 0 || app->map.width == 0)
		error(app, "Error\nEmpty map file.");
}

void	check_item_nb(t_mlx *app)
{
	if (app->map.collectibles == 0)
		error(app, "Error\nThere is no collectibles.");
	if (app->map.player_num != 1)
		error(app, "Error\nThere must be exactly one player.");
	if (app->map.exit != 1)
		error(app, "Error\nThere must be exactly one exit.");
}

void	verify_map(t_mlx *app)
{
	size_t	i;
	size_t	j;

	i = -1;
	while (++i < app->map.height)
	{
		j = -1;
		while (++j < app->map.width)
		{
			if ((i == 0 || i == app->map.height - 1 || j == 0
					|| j == app->map.width - 1) && app->map.grid[i][j] != '1')
				error(app, "Error\nMap is not enclosed in walls.");
			if (app->map.grid[i][j] == 'P')
			{
				app->map.player.pos[0] = i;
				app->map.player.pos[1] = j;
				app->map.player_num++;
			}
			if (app->map.grid[i][j] == 'C')
				app->map.collectibles++;
			if (app->map.grid[i][j] == 'E')
				app->map.exit++;
		}
	}
	check_item_nb(app);
}

void	parsing(t_mlx *app)
{
	int		fd;
	int		i;
	char	*line;

	get_map_size(app);
	app->map.grid = malloc(sizeof(char *) * app->map.height);
	fd = open(app->map.file, O_RDONLY);
	line = get_next_line(fd);
	i = 0;
	while (line)
	{
		(app->map.grid)[i++] = line;
		line = get_next_line(fd);
	}
	free(line);
	close(fd);
	app->map.collectibles = 0;
	app->map.player_num = 0;
	app->map.exit = 0;
	verify_map(app);
	init_path_grid(&app->map);
	test_all_paths(&app->map, app->map.player.pos[0], app->map.player.pos[1]);
	check_items_path(app);
}
