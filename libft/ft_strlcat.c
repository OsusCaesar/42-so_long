/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:53:59 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/12 15:03:56 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t siz)
{
	size_t	i;
	size_t	dst_len;

	dst_len = ft_strlen(dst);
	i = 0;
	while (siz > 0 && src[i] && (i + dst_len) < (siz - 1))
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	if (siz > dst_len)
	{
		dst[dst_len + i] = '\0';
		return (dst_len + ft_strlen(src));
	}
	return (siz + ft_strlen(src));
}
