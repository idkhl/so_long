/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: idakhlao <idakhlao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/18 06:59:32 by idakhlao          #+#    #+#             */
/*   Updated: 2024/04/09 18:43:06 by idakhlao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../includes/libft.h"
# include "../includes/ft_printf.h"
# include "../includes/mlx.h"
# include "../includes/mlx_int.h"
# include <stdlib.h>
# include <errno.h>
# include <string.h>
# include <fcntl.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include <X11/Xlib.h>

typedef struct s_map
{
	char	**map;
	int		height;
	int		width;
	int		pos_i;
	int		pos_j;
	int		c_count;
}	t_map;

typedef struct s_data
{
	void	*mlx;
	void	*win;
	int		img_width;
	int		img_height;
	void	*wall;
	void	*floor;
	void	*door;
	void	*player;
	void	*coll;
	int		collect;
	int		move_count;
	t_map	*map;
}	t_data;

int		check_ber(char *param);
char	**get_map(int fd);
int		map_shape(t_map *map);
t_map	*init_map(int fd);
t_map	*parsing(int ac, char **av);

int		map_check(t_map *map);
int		is_walled(t_map *map);

int		flood_fill(t_map *map, int i, int j);
int		valid_path(t_map *map);
int		count_collectibles(char **map);

t_data	game_init(t_map *map);
void	put_image(t_data *game);

int		handle_keypress(int keysym, t_data *data);

int		on_destroy(t_data *data);
void	free_map(t_map *map);

int		main(int ac, char **av);

#endif