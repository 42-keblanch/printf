/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_char.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/24 16:40:56 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

int	ft_printf_parse_char(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	c;
	char	*buff;
	size_t	size;
	size_t	tmp;

	size = 1;
	if (fmtsp->width > 0)
		size = fmtsp->width;
	buff = malloc(size * sizeof(char));
	if (!buff)
		return (1);
	ft_memset(buff, ' ', size);
	c = va_arg(*args, int);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
		buff[0] = c;
	else
		buff[size - 1] = c;
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	tmp = ft_buff_insert(out, *cursor, buff, size);
	free(buff);
	*cursor += tmp;
	if (tmp != size)
		return (1);
	return (0);
}
