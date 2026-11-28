/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_min.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 21:25:33 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/25 21:27:21 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_min_size_t(size_t a, size_t b)
{
	if (a > b)
		return (b);
	return (a);
}

int	ft_min_int(int a, int b)
{
	if (a > b)
		return (b);
	return (a);
}
