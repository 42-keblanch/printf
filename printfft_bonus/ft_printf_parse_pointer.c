/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_pointer.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/28 17:23:30 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

static int	fill_buff(char **buff, size_t size, char *str, t_fmtsp *fmtsp)
{
	*buff = malloc(size * sizeof(char));
	if (!*buff)
		return (1);
	ft_memset(*buff, ' ', size);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
		ft_memcpy(*buff, str, ft_strlen(str));
	else
		ft_memcpy(*buff + (size - ft_strlen(str)), str, ft_strlen(str));
	return (0);
}

int	ft_printf_parse_pointer(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	void	*ptr;
	char	*str;
	char	*buff;
	size_t	size;

	ptr = va_arg(*args, char *);
	str = ft_ptoh(ptr);
	if (!str)
		return (1);
	size = ft_strlen(str);
	buff = str;
	if (fmtsp->width > size)
	{
		size = fmtsp->width;
		fill_buff(&buff, size, str, fmtsp);
		free (str);
		if (!buff)
			return (1);
	}
	ft_buff_erase(out, *cursor, fmtsp->len + 1);
	*cursor += ft_buff_insert(out, *cursor, buff, size);
	free(buff);
	return (0);
}
