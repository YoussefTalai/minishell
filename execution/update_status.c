/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   update_status.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ytalai <ytalai@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 18:33:04 by ytalai            #+#    #+#             */
/*   Updated: 2025/07/30 22:24:26 by ytalai           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	*get_status_value(void)
{
	static int	value;

	return (&value);
}

void	update_status(int new_value)
{
	int	*ptr;

	if (new_value == 131)
		write(1, "Quit: 3\n", 9);
	ptr = get_status_value();
	*ptr = new_value;
}
