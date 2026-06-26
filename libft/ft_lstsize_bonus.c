/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 18:30:17 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/09 23:47:10 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	int		size;
	t_list	*elmnt;

	size = 0;
	elmnt = lst;
	while (elmnt != NULL)
	{
		size++;
		elmnt = elmnt->next;
	}
	return (size);
}
