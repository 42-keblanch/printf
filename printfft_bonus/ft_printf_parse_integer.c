/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_integer.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:43:35 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/28 17:43:49 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "printfft_bonus.h"
#include "libft.h"
#include <stdlib.h>

static int	init(va_list *args, t_sstr *sstr, t_fmtsp *fmtsp)
{
	sstr->nb = va_arg(*args, int);
	sstr->sign = 0;
	if (sstr->nb < 0)
	{
		sstr->sign = '-';
		sstr->nb *= -1;
	}
	else
	{
		if (fmtsp->flags && ft_strchr(fmtsp->flags, '+'))
			sstr->sign = '+';
		else if (fmtsp->flags && ft_strchr(fmtsp->flags, ' '))
			sstr->sign = ' ';
	}
	sstr->str = ft_uitoa(sstr->nb);
	if (!sstr->str)
		return (1);
	sstr->s_len = (sstr->sign != 0);
	sstr->len = ft_strlen(sstr->str);
	if (!sstr->nb && fmtsp->has_prec && !fmtsp->prec)
		sstr->len = 0;
	sstr->t_len = sstr->len + sstr->s_len;
	return (0);
}

static void	fill_buff2(char **buff, size_t size, t_sstr *sstr, t_fmtsp *fmtsp)
{
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '-'))
	{
		if (!fmtsp->has_prec || fmtsp->prec < sstr->t_len)
			ft_memcpy(*buff + sstr->s_len, sstr->str, sstr->len);
		else
		{
			ft_memset(*buff + sstr->s_len, '0', fmtsp->prec);
			ft_memcpy(*buff + sstr->s_len + fmtsp->prec - sstr->len,
				sstr->str, sstr->len);
		}
		ft_memcpy(*buff, &(sstr->sign), sstr->s_len);
	}
	else
	{
		if (fmtsp->has_prec && fmtsp->prec >= sstr->t_len)
		{
			ft_memset(*buff + size - fmtsp->prec, '0', fmtsp->prec);
			ft_memcpy(*buff + size - fmtsp->prec - sstr->s_len,
				&(sstr->sign), sstr->s_len);
		}
		else
			ft_memcpy(*buff + size - sstr->t_len, &(sstr->sign), sstr->s_len);
		ft_memcpy(*buff + size - sstr->len, sstr->str, sstr->len);
	}
}

static int	fill_buff(char **buff, size_t size, t_sstr *sstr, t_fmtsp *fmtsp)
{
	if (!size)
		return (0);
	*buff = malloc(size * sizeof(char));
	if (!*buff)
		return (1);
	if (fmtsp->flags && ft_strchr(fmtsp->flags, '0')
		&& !ft_strchr(fmtsp->flags, '-') && !fmtsp->has_prec)
	{
		ft_memset(*buff, '0', size);
		ft_memcpy(*buff + size - sstr->len, sstr->str, sstr->len);
		ft_memcpy(*buff, &(sstr->sign), sstr->s_len);
	}
	else
	{
		ft_memset(*buff, ' ', size);
		fill_buff2(buff, size, sstr, fmtsp);
	}
	return (0);
}

static size_t	compute_size(t_sstr *sstr, t_fmtsp *fmtsp)
{
	size_t	size;

	size = sstr->t_len;
	if (size < fmtsp->width)
		size = fmtsp->width;
	if (fmtsp->has_prec && size < (fmtsp->prec + sstr->s_len))
		size = fmtsp->prec + sstr->s_len;
	return (size);
}

int	ft_printf_parse_integer(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	t_sstr	sstr;
	char	*buff;
	size_t	size;
	int		error;

	error = init(args, &sstr, fmtsp);
	if (error)
		return (1);
	size = compute_size(&sstr, fmtsp);
	buff = NULL;
	error = fill_buff(&buff, size, &sstr, fmtsp);
	free(sstr.str);
	if (error)
		return (1);
	ft_buff_erase(out, *cursor, fmtsp->len + 1);
	ft_buff_insert(out, *cursor, buff, size);
	free(buff);
	*cursor += size;
	return (0);
}
