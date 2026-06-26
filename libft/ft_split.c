/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jferrand <jferrand@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/25 15:38:33 by jferrand          #+#    #+#             */
/*   Updated: 2025/05/12 16:02:01 by jferrand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(char const *s, char c)
{
	size_t	i;
	int		word_count;
	int		word_start;

	i = 0;
	word_count = 0;
	word_start = 1;
	while (s[i])
	{
		if (word_start && s[i] != c)
		{
			word_count++;
			word_start = 0;
		}
		if (s[i] == c)
			word_start = 1;
		i++;
	}
	return (word_count);
}

static char	*dup_word(char const *subs, char c)
{
	char	*word;
	size_t	i;
	size_t	len;

	len = 0;
	while (subs[len] && subs[len] != c)
		len++;
	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = subs[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static void	free_tab(char **tab, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
		free(tab[i++]);
	free(tab);
}

static int	fill_tab(char **tab, char const *s, char c)
{
	size_t	i;
	size_t	n;
	int		word_start;

	i = 0;
	n = 0;
	word_start = 1;
	while (s[i])
	{
		if (word_start && s[i] != c)
		{
			tab[n++] = dup_word(s + i, c);
			if (!tab[n - 1])
			{
				free_tab(tab, n);
				return (0);
			}
			word_start = 0;
		}
		if (s[i] == c)
			word_start = 1;
		i++;
	}
	tab[n] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	int		ok;
	int		word_count;
	char	**tab;

	word_count = count_words(s, c);
	tab = malloc(sizeof(char *) * (word_count + 1));
	if (!tab)
		return (NULL);
	ok = fill_tab(tab, s, c);
	if (!ok)
		return (NULL);
	return (tab);
}
