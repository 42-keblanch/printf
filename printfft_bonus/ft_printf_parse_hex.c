/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_parse_hex.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 01:15:31 by kblanche          #+#    #+#             */
/*   Updated: 2026/11/25 18:01:24 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../printfft_bonus.h"

int	ft_printf_parse_uphex(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	int	n;

	n = va_arg(*args, int);
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert_hex_up(out, *cursor, n);
	return (0);
}

int	ft_printf_parse_lohex(t_buff *out, size_t *cursor,
	va_list *args, t_fmtsp *fmtsp)
{
	int	n;

	n = va_arg(*args, int);
	ft_buff_erase(out, *cursor, fmtsp->fmtsp_len + 1);
	*cursor += ft_buff_insert_hex_lo(out, *cursor, n);
	return (0);
}
