/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 13:29:14 by jferrand          #+#    #+#             */
/*   Updated: 2025/08/05 16:05:31 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_grid(char **grid, int nb_lines)
{
	int	i;

	i = 0;
	while (i < nb_lines)
		free(grid[i++]);
	free(grid);
}

void	verify_mapfile(char *file)
{
	size_t	len;
	char	*ext;

	len = ft_strlen(file);
	ext = file + len - 4;
	if (len < 5 || ft_strncmp(ext, ".ber", 4) != 0)
	{
		ft_putendl_fd("Error\nMap file must have .ber extension.",
			STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
}
