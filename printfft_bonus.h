/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printfft_bonus.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: keblanch <keblanch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 20:24:07 by keblanch          #+#    #+#             */
/*   Updated: 2026/11/28 13:59:36 by keblanch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINTFFT_BONUS_H
# define PRINTFFT_BONUS_H

# ifndef PRINTF_OUT
#  define PRINTF_OUT 1
# endif

# define NULL_STR "(null)"

# include "buffft.h"
# include <stdarg.h>

typedef enum e_print
{
	PRINT_CHAR = 'c',
	PRINT_BUFF = 's',
	PRINT_POINTER = 'p',
	PRINT_DECIMAL = 'd',
	PRINT_INTEGER = 'i',
	PRINT_UNSIGNED = 'u',
	PRINT_UPHEX = 'X',
	PRINT_LOHEX = 'x',
	PRINT_PERCENT = '%'
}	t_print;

typedef struct s_format_specifier
{
	char	*flags;
	size_t	width;
	size_t	prec;
	char	spec;
	size_t	len;
	int		has_prec;
}			t_fmtsp;

typedef struct s_signed_digit_str
{
	char	*str;
	size_t	len;
	size_t	t_len;
	size_t	s_len;
	long	nb;
	char	sign;
}			t_sstr;

int		ft_printf(const char *str, ...);
int		ft_printf_parse(t_buff *out, size_t *cursor, va_list *args);
int		ft_printf_parse_char(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *fmtsp);
int		ft_printf_parse_string(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_pointer(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_integer(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_unsigned(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_uphex(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_lohex(t_buff *out, size_t *cursor,
			va_list *args, t_fmtsp *spec);
int		ft_printf_parse_percent(t_buff *out, size_t *cursor,
			t_fmtsp *spec);

void	ft_printf_parse_format(t_buff *out, size_t *cursor, t_fmtsp *spec);
void	ft_printf_parse_flags(t_buff *out, size_t *cursor, t_fmtsp *spec);
void	ft_printf_parse_width(t_buff *out, size_t *cursor, t_fmtsp *spec);
void	ft_printf_parse_precision(t_buff *out, size_t *cursor, t_fmtsp *spec);
void	ft_printf_parse_spec(t_buff *out, size_t *cursor, t_fmtsp *spec);

#endif
