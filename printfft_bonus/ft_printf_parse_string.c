/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_string.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/28 14:47:32 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

static void	init(va_list *args, char **str, t_fmtsp *fmtsp)
{
	char	*arg;

	arg = va_arg(*args, char *);
	if (!arg)
	{
		if (fmtsp->has_prec && fmtsp->prec < ft_strlen(NULL_STR))
			*str = ft_strdup("");
		else
			*str = ft_strdup(NULL_STR);
	}
	else
		*str = ft_strdup(arg);
}

static void	fill_buff(char **buff, size_t size, char *str, t_fmtsp *fmtsp)
{
	*buff = malloc(size * sizeof(char));
	if (!*buff)
		return ;
	ft_memset(*buff, ' ', size);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
		ft_memcpy(*buff, str, ft_strlen(str));
	else
		ft_memcpy(*buff + (size - ft_strlen(str)), str, ft_strlen(str));
}

int	ft_printf_parse_string(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	char	*str;
	char	*buff;
	size_t	size;

	init(args, &str, fmtsp);
	if (!str)
		return (1);
	size = ft_strlen(str);
	if (fmtsp->has_prec && fmtsp->prec < size)
		str[fmtsp->prec] = '\0';
	if (fmtsp->has_prec && fmtsp->prec < size)
		size = fmtsp->prec;
	buff = str;
	if (fmtsp->width > size)
	{
		size = fmtsp->width;
		fill_buff(&buff, size, str, fmtsp);
		free(str);
		if (!buff)
			return (1);
	}
	ft_buff_erase(out, *cursor, fmtsp->len + 1);
	*cursor += ft_buff_insert(out, *cursor, buff, size);
	free(buff);
	return (0);
}
