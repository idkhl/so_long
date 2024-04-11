/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 15:43:01 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/11 09:50:31 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	*init_texture(t_data *data, char *path)
{
	void	*ptr;
	int		i;
	int		j;

	i = 64;
	j = 64;
	ptr = mlx_xpm_file_to_image(data->mlx, path, &i, &j);
	if (!ptr)
	{
		ft_printf("Error\nImpossible to load textures\n");
		on_destroy(data);
	}
	return (ptr);
}

void	load_textures(t_data *data)
{
	data->wall = init_texture(data, "textures/wallF.xpm");
	data->floor = init_texture(data, "textures/floorF.xpm");
	data->door = init_texture(data, "textures/doorF.xpm");
	data->player = init_texture(data, "textures/persoF.xpm");
	data->coll = init_texture(data, "textures/collF2.xpm");
}

t_data	game_init(t_map *map)
{
	t_data	data;

	ft_memset(&data, 0, sizeof(t_data));
	data.map = map;
	data.collect = 0;
	data.move_count = 0;
	data.img_width = map->width * 64;
	data.img_height = map->height * 64;
	data.mlx = mlx_init();
	if (!data.mlx)
	{
		free_map(data.map);
		ft_printf("Error\nWindow failed\n");
		exit(EXIT_FAILURE);
	}
	data.win = mlx_new_window(data.mlx, data.img_width, data.img_height, \
	"so_long");
	if (!data.win)
	{
		ft_printf("Error\nWindow fail\n");
		on_destroy(&data);
	}
	load_textures(&data);
	return (data);
}

void	put_image(t_data *data)
{
	int		i;
	int		j;
	t_data	*a;
	t_data	*b;

	a = data->mlx;
	b = data->win;
	i = -1;
	while (++i < data->map->height)
	{
		j = -1;
		while (++j < data->map->width)
		{
			if (data->map->map[i][j] == '1')
				mlx_put_image_to_window(a, b, data->wall, j * 64, i * 64);
			if (data->map->map[i][j] == '0')
				mlx_put_image_to_window(a, b, data->floor, j * 64, i * 64);
			if (data->map->map[i][j] == 'E')
				mlx_put_image_to_window(a, b, data->door, j * 64, i * 64);
			if (data->map->map[i][j] == 'C')
				mlx_put_image_to_window(a, b, data->coll, j * 64, i * 64);
			if (data->map->map[i][j] == 'P')
				mlx_put_image_to_window(a, b, data->player, j * 64, i * 64);
		}
	}
}
