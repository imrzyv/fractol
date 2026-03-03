/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imirzaev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 15:46:03 by imirzaev          #+#    #+#             */
/*   Updated: 2025/02/26 18:30:43 by imirzaev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include <stdlib.h>
# include <X11/keysym.h>
# include "minilibx-linux/mlx.h"
# include <unistd.h>
# include <stdio.h>
# include <X11/X.h>
# include <math.h>

# define ERROR_MESSAGE	"./fractol mandelbrot\n or \n./fractol julia <v1> <v2>"
# define WIDTH		1000
# define HEIGHT		1000
# define BLACK		0x000000
# define WHITE		0xFFFFFF
# define RED			0xFF0000
# define BLUE		0x0000FF
# define GREEN		0x00FF00

typedef struct s_complex
{
	double	x;
	double	y;
}	t_complex;

typedef struct s_img
{
	char	*pixls_ptr;
	void	*img_ptr;
	int		bpp;
	int		endian;
	int		line_len;
}	t_img;

typedef struct s_fractol
{
	void	*mlx_window;
	void	*mlx_connection;
	char	*name;
	t_img	img;
	int		it_def;
	double	esc;
	double	zoom;
	double	julia_x;
	double	julia_y;
	double	shift_x;
	double	shift_y;
}	t_fractol;

int			ft_strncmp(char *s1, char *s2, int n);
void		ft_putstr_fd(char *s, int fd);
double		atoi_for_double(char *str);
int			close_handler(t_fractol *fractol);
int			key_handler(int keysym, t_fractol *fractol);
void		fractol_render(t_fractol *fractol);
void		fractol_init(t_fractol *fractol);
double		rescale(double d, double new_min, double new_max, double old_max);
t_complex	square(t_complex z);
t_complex	sum(t_complex z1, t_complex z2);
void		ft_putstr(char *str);
int			mouse_handler(int button, int x, int y, t_fractol *fractol);

#endif
