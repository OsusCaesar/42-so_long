/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 00:40:18 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/12 14:08:33 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	int_len(int n)
{
	size_t	len;

	len = 0;
	if (n == 0)
		return (1);
	if (n < 0)
	{
		n = -n;
		len++;
	}
	while (n > 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static void	ft_putnbr(int n, char *a, size_t *i)
{
	if (n > 9)
		ft_putnbr(n / 10, a, i);
	a[(*i)++] = n % 10 + '0';
}

char	*ft_itoa(int n)
{
	char	*a;
	size_t	i;
	size_t	len;

	if (n == -2147483648)
	{
		a = malloc(sizeof(char) * 12);
		if (!a)
			return (NULL);
		ft_strlcpy(a, "-2147483648", 12);
		return (a);
	}
	i = 0;
	len = int_len(n);
	a = malloc(sizeof(char) * (len + 1));
	if (!a)
		return (NULL);
	a[len] = '\0';
	if (n < 0)
	{
		n = -n;
		a[i++] = '-';
	}
	ft_putnbr(n, a, &i);
	return (a);
}
