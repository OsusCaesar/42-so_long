/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 21:19:44 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/10 00:15:39 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void*))
{
	t_list	*current;
	t_list	*next;

	if (!*lst)
		return ;
	current = *lst;
	next = current->next;
	while (current != NULL)
	{
		(*del)(current->content);
		free(current);
		current = next;
		if (current)
			next = current->next;
	}
	*lst = NULL;
}
