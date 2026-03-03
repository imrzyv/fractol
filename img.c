/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imirzaev <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 19:40:47 by imirzaev          #+#    #+#             */
/*   Updated: 2025/02/26 18:34:19 by imirzaev         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	my_pixel_put(int x, int y, t_img *img, int color)
{
	int	i;

	i = (y * img->line_len) + (x * (img->bpp / 8));
	*(unsigned int *)(img->pixls_ptr + i) = color;
}

static void	mandelbrot_or_julia(t_complex *z, t_complex *c, t_fractol *fractol)
{
	if (!ft_strncmp(fractol->name, "julia", 5))
	{
		c->x = fractol->julia_x;
		c->y = fractol->julia_y;
	}
	else
	{
		c->x = z->x;
		c->y = z->y;
	}
}

int	rainbow(int iteration, t_fractol *fractol)
{
	int		red;
	int		green;
	int		bleu;
	double	t;

	t = (double)iteration / fractol->it_def;
	red = (int)(9 * t * t * t * t * (1 - t) * 255);
	green = (int)(15 * t * t * (1 - t) * (1 - t) * 255);
	bleu = (int)(8.5 * t * (1 - t) * (1 - t) * (1 - t) * 255);
	return ((red << 16) | (green << 8) | bleu);
}

static void	pixel_handler(int x, int y, t_fractol *fractol)
{
	int			a;
	int			color;
	t_complex	z;
	t_complex	c;

	a = 0;
	z.x = (rescale(x, -2, +2, WIDTH) * fractol->zoom) + fractol->shift_x;
	z.y = (rescale(y, +2, -2, HEIGHT) * fractol->zoom) + fractol->shift_y;
	mandelbrot_or_julia(&z, &c, fractol);
	while (a < fractol->it_def)
	{
		z = sum(square(z), c);
		if ((z.x * z.x) + (z.y * z.y) > fractol->esc)
		{
			color = rainbow(a, fractol);
			my_pixel_put(x, y, &fractol->img, color);
			return ;
		}
		++a;
	}
	my_pixel_put(x, y, &fractol->img, BLACK);
}

void	fractol_render(t_fractol *fractol)
{
	int	x;
	int	y;

	y = 0;
	while (y++ < HEIGHT)
	{
		x = 0;
		while (x++ < WIDTH)
		{
			pixel_handler(x, y, fractol);
		}
	}
	mlx_put_image_to_window(fractol->mlx_connection, fractol->mlx_window,
		fractol->img.img_ptr, 0, 0);
}
