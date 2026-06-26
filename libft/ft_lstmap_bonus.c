/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 01:25:11 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/16 14:47:06 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static t_list	*new_elt(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	void	*content;
	t_list	*elt;

	content = (*f)(lst->content);
	elt = ft_lstnew(content);
	if (!elt)
	{
		(*del)(content);
		return (NULL);
	}
	return (elt);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*start;
	t_list	*elmnt;

	if (!lst || !f || !del)
		return (lst);
	start = new_elt(lst, f, del);
	elmnt = start;
	if (!elmnt)
	{
		ft_lstclear(&start, del);
		return (NULL);
	}
	while (lst->next)
	{
		elmnt->next = new_elt(lst->next, f, del);
		elmnt = elmnt->next;
		if (!elmnt)
		{
			ft_lstclear(&start, del);
			return (NULL);
		}
		lst = lst->next;
	}
	return (start);
}
