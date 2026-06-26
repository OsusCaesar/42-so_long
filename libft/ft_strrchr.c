/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:58:02 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/12 18:12:23 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	size_t	i;
	char	*last;

	i = 0;
	c = (char)c;
	last = NULL;
	while (s[i])
	{
		if (s[i] == c)
			last = (char *)s + i;
		i++;
	}
	if (s[i] == c)
		return ((char *)s + i);
	return (last);
}
