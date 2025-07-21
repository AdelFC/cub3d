/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 23:46:47 by afodil-c          #+#    #+#             */
/*   Updated: 2025/07/21 01:57:02 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/*===== LIBS =====*/

# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <math.h>
# include <stdbool.h>
# include "../lib/ftprintf/ft_printf.h"
# include "../lib/ft_printf_error/ft_printf_error.h"
# include "../lib/get_next_line/get_next_line.h"
# include "../lib/libft/libft.h"
# include "../lib/mlx_lib/mlx.h"

/*===== CONST =====*/

# define W 119
# define A 97
# define S 115
# define D 100

# define LEFT 65361
# define RIGHT 65363

# define SUCCESS 0
# define ERROR -1

/*===== ERRORS =====*/

#define ERR_ARG_COUNT "Error: params: Invalid number of arguments\nUsage: ./cub3d <mapfile.cub>\n"
#define ERR_EXTENSION "Error: params: File must have .cub extension\n"
#define ERR_OPEN_FILE "Error: params: Cannot open file\n"
#define ERR_EMPTY_FILE "Error: params: File is empty\n"
#define ERR_OPEN_FILE_2ND "Error: params: Cannot open file (2nd pass)\n"
#define ERR_ALLOC "Error: params: Memory allocation failed\n"
#define ERR_EMPTY_LINE_MAP "Error: maps: Empty line in map\n"
#define ERR_DUPLICATE_TEXTURE "Error: params: Duplicate texture\n"
#define ERR_INVALID_COLOR_FORMAT "Error: params: Invalid color format\n"
#define ERR_COLOR_OUT_OF_RANGE "Error: params: Color out of range\n"
#define ERR_INVALID_PARAM_LINE "Error: params: Invalid parameter line: %s\n"
#define ERR_MISSING_PARAMS "Error: params: Missing parameters\n"
#define ERR_MAP_NOT_CLOSED "Error: maps: Map is not closed\n"
#define ERR_NO_SPAWN "Error: maps: No spawn point found\n"
#define ERR_ALLOC_MAP "Error: maps: Memory allocation failed for map\n"
#define ERR_INVALID_PLAYER_COUNT "Error: maps: Invalid number of players\n"
#define ERR_INVALID_MAP_CHAR "Error: maps: Invalid character in map\n"

/*===== STRUC =====*/

typedef struct s_player
{
    // add variables de x y et angles pour raycasting
    bool key_up;
    bool key_down;
    bool key_left;
    bool key_right;

    bool left_rotate;
    bool right_rotate;
}   t_player;

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}			t_img;

typedef struct s_data
{
	void	*mlx;
	void	*win;
	char	**map;

    char	*texture_no;
	char	*texture_so;
	char	*texture_we;
	char	*texture_ea;
	int		color_floor;
	int		color_ceiling;
}			t_data;


/*===== SRC =====*/

/*cub3d.c*/

/*===== PARSING =====*/

/*parsing.c*/
int			ft_parse(int argc, char **argv, t_data *data);

/*parse_maps.c*/
int			ft_parse_map(t_data *data);

/*parse_params.c*/
int			ft_parse_params(t_data *data);

/*parsing_utils.c*/
int			ft_is_line_empty(char *line);
void		ft_free_tab(char **tab);
void		ft_free_rect_map(char **map, int height);

/*parse_closed_maps.c*/
int			ft_check_map_closed(char **map, int start);

/*parse_check_maps.c*/
int			ft_check_map_chars(char **map, int start);

/*===== UTILS =====*/

#endif
