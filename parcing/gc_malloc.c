/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_malloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bchafi <bchafi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 00:17:15 by bchafi            #+#    #+#             */
/*   Updated: 2025/07/26 06:58:00 by bchafi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	*gc_malloc(size_t size, t_garbage **gc)
{
	void		*ptr;
	t_garbage	*new_node;

	ptr = malloc(size);
	if (!ptr)
		return (NULL);
	new_node = malloc(sizeof(t_garbage));
	if (!new_node)
	{
		free(ptr);
		return (NULL);
	}
	new_node->ptr = ptr;
	new_node->next = *gc;
	*gc = new_node;
	return (ptr);
}

char	*gc_strdup(char *s, t_garbage **gc)
{
	size_t	len;
	char	*dup;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	dup = gc_malloc(len + 1, gc);
	if (!dup)
		return (NULL);
	ft_memcpy(dup, s, len);
	dup[len] = '\0';
	return (dup);
}

char	*gc_strndup(char *s, size_t n, t_garbage **gc)
{
	size_t	len;
	char	*dup;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	if (len > n)
		len = n;
	dup = gc_malloc(len + 1, gc);
	if (!dup)
		return (NULL);
	ft_memcpy(dup, s, len);
	dup[len] = '\0';
	return (dup);
}

void	gc_free_all(t_garbage **gc)
{
	t_garbage	*tmp;

	while (*gc)
	{
		tmp = *gc;
		free(tmp->ptr);
		*gc = tmp->next;
		free(tmp);
	}
}

void	*gc_calloc(size_t count, size_t size, t_garbage **gc)
{
	void	*ptr;
	size_t	total;

	total = count * size;
	ptr = gc_malloc(total, gc);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, total);
	return (ptr);
}
