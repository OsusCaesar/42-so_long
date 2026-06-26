/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 12:37:34 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/14 17:45:50 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t		i;
	char		*ret;

	i = 0;
	ret = malloc(size * nmemb);
	if (!ret)
		return (NULL);
	while (i < nmemb * size)
	{
		ret[i] = 0;
		i++;
	}
	return ((void *)ret);
}
