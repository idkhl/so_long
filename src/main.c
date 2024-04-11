/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 09:30:44 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/11 10:07:31 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	check_ber(char *param)
{
	int		i;
	char	*ext;
	int		fd;

	i = ft_strlen(param);
	ext = ft_strrchr(param, '.');
	if (i < 4)
		i = 4;
	if (!ext || ft_strncmp(ext, ".ber", i) != 0)
		return (ft_printf("Error\nParameter must be a *.ber file\n"), -1);
	fd = open(param, O_RDONLY);
	if (!fd)
		return (-1);
	return (fd);
}

int	map_shape(t_map *map)
{
	int	i;

	i = 0;
	while (map->map[i])
	{
		if ((int)ft_strlen(map->map[i]) != map->width)
			return (ft_printf("Error\nThe map is not a rectangle\n"), -1);
		i++;
	}
	return (0);
}

t_map	*parsing(int ac, char **av)
{
	int		fd;
	t_map	*map;

	if (ac != 2 || !av)
		return (ft_printf("Error\nNo parameters\n"), NULL);
	if (check_ber(av[1]) == -1)
		return (NULL);
	fd = check_ber(av[1]);
	map = init_map(fd);
	if (!map)
	{
		free_map(map);
		return (NULL);
	}
	if (map_shape(map) == -1 || map_check(map) == -1 || valid_path(map) == -1)
	{
		free_map(map);
		return (NULL);
	}
	return (map);
}

int	main(int ac, char **av)
{
	t_map	*map;
	t_data	data;

	map = parsing(ac, av);
	if (map == NULL)
		return (-1);
	data = game_init(map);
	put_image(&data);
	mlx_hook(data.win, KeyPress, KeyPressMask, &handle_keypress, &data);
	mlx_hook(data.win, 17, 0, &on_destroy, &data);
	mlx_loop(data.mlx);
	mlx_destroy_display(data.mlx);
	free(data.mlx);
	free_map(map);
}
