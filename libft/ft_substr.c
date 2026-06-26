/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 14:44:43 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/12 15:51:59 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	cpy_len;
	size_t	sub_len;
	char	*sub;

	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	cpy_len = ft_strlen(s + start);
	if (len <= cpy_len)
		sub_len = len;
	else
		sub_len = cpy_len;
	sub = malloc(sizeof(char) * (sub_len + 1));
	if (!sub)
		return (NULL);
	i = 0;
	while (i < sub_len && s[start + i])
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}
