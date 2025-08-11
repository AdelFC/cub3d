/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: afodil-c <afodil-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 23:46:47 by afodil-c          #+#    #+#             */
/*   Updated: 2025/08/10 15:30:04 by afodil-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/*===== LIBS =====*/

# include "../lib/ft_printf_error/ft_printf_error.h"
# include "../lib/ftprintf/ft_printf.h"
# include "../lib/get_next_line/get_next_line.h"
# include "../lib/libft/libft.h"
# include "../lib/mlx_lib/mlx.h"
# include <fcntl.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

/*===== CONST =====*/

/* ===== KEYS ===== */
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_ESC 65307

/* ===== WINDOW SETTINGS ===== */
# define WINDOW_WIDTH 1920
# define WINDOW_HEIGHT 1080

/* ===== MINIMAP SETTINGS ===== */
# define MINIMAP_SIZE 200
# define MINIMAP_MARGIN 20
# define MINIMAP_TILE_SIZE 10
# define MINIMAP_VIEW_RANGE 10
# define MAP_CENTER_X 120
# define MAP_CENTER_Y 120
# define MINIMAP_FOV_LENGTH 30
# define MAP_P_DIR_LEN 20
# define MINIMAP_PLAYER_SIZE 8

/* ===== MINIMAP COLORS ===== */
# define COLOR_MINIMAP_BG 0x1A1A1A
# define COLOR_MINIMAP_BORDER 0x606060
# define COLOR_MINIMAP_WALL 0x505050
# define COLOR_MINIMAP_FLOOR 0x2A2A2A
# define COLOR_MINIMAP_FOV 0x404040
# define COLOR_PLAYER 0xFFFFFF
# define COLOR_PLAYER_DIR 0xFF0000

/* ===== SETTINGS ===== */
# define PLAYER_SPEED 0.1
# define ROTATION_SPEED 0.05
# define COLLISION_MARGIN 0.2
# define FOV_ANGLE 1.04719755
# define RAYCAST_STEP 0.005
# define MAX_RAYCAST_STEPS 5000

/* ===== MATHS ===== */
# define PI 3.14159265

/* ===== WALLS ===== */
# define WALL_NORTH 0
# define WALL_SOUTH 1
# define WALL_WEST 2
# define WALL_EAST 3

/* ===== EXCODES ===== */
# define SUCCESS 0
# define ERROR -1

/*===== ERRORS =====*/

# define ERR_ARG_COUNT "Error: params: Wrong number of argument\nERR_ARG_USAGE"
# define ERR_ARG_USAGE "Usage: ./cub3d <mapfile.cub>\n"
# define ERR_EXTENSION "Error: params: File must have .cub extension\n"
# define ERR_OPEN_FILE "Error: params: Cannot open file\n"
# define ERR_EMPTY_FILE "Error: params: File is empty\n"
# define ERR_OPEN_FILE_2ND "Error: params: Cannot open file (2nd pass)\n"
# define ERR_ALLOC "Error: params: Memory allocation\n"
# define ERR_EMPTY_LINE_MAP "Error: maps: Empty line in map\n"
# define ERR_DUPLICATE_TEXTURE "Error: Duplicate texture definition"
# define ERR_DUPLICATE_COLOR "Error: Duplicate color definition"
# define ERR_INVALID_COLOR_FORMAT "Error: Invalid color format"
# define ERR_COLOR_OUT_OF_RANGE "Error: Color value out of range (0-255)"
# define ERR_INVALID_PARAM_LINE "Error: params: Invalid parameter line: %s\n"
# define ERR_MISSING_PARAMS "Error: params: Missing parameters\n"
# define ERR_MAP_NOT_CLOSED "Error: maps: Map is not closed\n"
# define ERR_NO_SPAWN "Error: maps: No spawn point found\n"
# define ERR_PLAYER_AT_BORDER "Error: maps: Player cannot be at map border\n"
# define ERR_ALLOC_MAP "Error: maps: Memory allocation\n"
# define ERR_INVALID_PLAYER_COUNT "Error: maps: Invalid number of players\n"
# define ERR_INVALID_MAP_CHAR "Error: maps: Invalid character in map\n"
# define ERR_MLX_INIT "Error: mlx: Failed to init MLX\n"
# define ERR_MLX_WINDOW "Error: mlx: Failed to create window\n"
# define ERR_MLX_IMAGE "Error: mlx: Failed to create image\n"
# define ERR_TEXTURE_NO "Error: mlx: Failed to load NO texture\n"
# define ERR_TEXTURE_SO "Error: mlx: Failed to load SO texture\n"
# define ERR_TEXTURE_WE "Error: mlx: Failed to load WE texture\n"
# define ERR_TEXTURE_EA "Error: mlx: Failed to load EA texture\n"

/*===== STRUC =====*/

typedef struct s_player
{
	double		x;
	double		y;

	double		angle;

	bool		key_up;
	bool		key_down;
	bool		key_left;
	bool		key_right;
	bool		left_rotate;
	bool		right_rotate;
}				t_player;

typedef struct s_img
{
	void		*img;
	int			width;
	int			height;
	char		*addr;
	int			bpp;
	int			line_len;
	int			endian;
}				t_img;

typedef struct s_data
{
	void		*mlx;
	void		*win;
	t_img		*img;
	char		**map;
	t_player	player;

	char		*texture_no;
	char		*texture_so;
	char		*texture_we;
	char		*texture_ea;
	int			color_floor;
	int			color_ceiling;
	t_img		texture_north;
	t_img		texture_south;
	t_img		texture_west;
	t_img		texture_east;
}				t_data;

/*===== SRC =====*/

/*cub3d.c*/

/*===== PARSING =====*/

typedef struct s_map_check
{
	char		**dup;
	int			h;
	int			w;
	int			y;
	int			x;
}				t_map_check;

/*parsing.c*/
int				ft_parse(int argc, char **argv, t_data *data);

/*parse_maps.c*/
int				ft_parse_map(t_data *data);

/*parse_params.c*/
int				ft_parse_params(t_data *data);
int				ft_prefix(char *line, char *prefix);
int				ft_parse_texture_line(char *line, char **dest);
int				ft_parse_color_line(char *line, int *dest);
int				ft_process_param_line(char **lines, int i, t_data *data);

/*parse_init_player.c*/
void			ft_init_player_position(t_data *data, char **lines, int start);

/*parsing_utils.c*/
int				ft_is_line_empty(char *line);
void			ft_free_tab(char **tab);
void			ft_free_rect_map(char **map, int height);

/*parse_closed_maps.c*/
char			**ft_dup_map_rect(char **map, int *height, int *width);
int				ft_flood_fill(char **map, t_map_check *check);

/*parse_closed_maps2.c*/
int				ft_check_map_closed(char **map, int start);

/*parse_check_maps.c*/
int				ft_check_map_chars(char **map, int start);

/*===== GAME =====*/

/*===== GAME/INIT =====*/

/*init_mlx.c*/
int				ft_init_mlx(t_data *data);

/*init_game.c*/
int				ft_init_game(t_data *data);

/*===== GAME/RENDER =====*/

typedef struct s_map_info
{
	int			start;
	int			width;
	int			height;
	int			tile_size;
	int			offset_x;
	int			offset_y;
}				t_map_info;

typedef struct s_draw_pos
{
	int			x;
	int			y;
	int			size;
	int			color;
}				t_draw_pos;

typedef struct s_line
{
	int			dx;
	int			dy;
	int			sx;
	int			sy;
	int			err;
}				t_line;

typedef struct s_wall_info
{
	int			height;
	int			draw_start;
	int			draw_end;
	int			tex_x;
	double		tex_pos;
	double		step;
	t_img		*texture;
}				t_wall_info;

typedef struct s_ray
{
	double		x;
	double		y;
	double		cos_angle;
	double		sin_angle;
	double		step;
}				t_ray;

typedef struct s_ray_calc
{
	double		x;
	double		y;
	double		prev_x;
	double		prev_y;
	double		dx;
	double		dy;
}				t_ray_calc;

typedef struct s_cast_info
{
	double		fov;
	double		angle;
	int			i;
}				t_cast_info;

typedef struct s_ray_hit
{
	double		distance;
	int			hit_side;
	double		wall_x;
	double		ray_dir_x;
	double		ray_dir_y;
	double		perp_dist;
	double		px;
	double		py;
}				t_ray_hit;

typedef struct s_minimap_tile
{
	int			x;
	int			y;
	int			color;
}				t_minimap_tile;

typedef struct s_minimap_info
{
	int			start;
	int			view_range;
	int			x;
	int			y;
	int			grid_x;
	int			grid_y;
	t_map_info	info;
}				t_minimap_info;

/*render.c*/
int				ft_render_frame(t_data *data);

/*draw_map.c*/
int				ft_get_map_start(char **map);
void			ft_get_map_dimensions(char **map, int start, t_map_info *info);
void			ft_calculate_tile_size(t_map_info *info);
int				ft_get_tile_color(char tile);
void			ft_draw_map_tile(t_data *data, t_map_info *info, int i, int j);

/* draw_minimap.c */
void			ft_draw_minimap_background(t_data *data, int size, int margin);
void			ft_draw_minimap_border(t_data *data, int size, int margin);
void			ft_draw_minimap_tile(t_data *data, t_minimap_tile tile);
int				ft_get_minimap_tile_color(char tile);

/* draw_minimap2.c */
void			ft_draw_minimap(t_data *data);
void			ft_draw_player(t_data *data);

/*draw_3d.c*/
void			ft_render_3d_view(t_data *data);

/*draw_3d_utils.c*/
void			ft_init_wall_info(t_wall_info *wall);
void			ft_calculate_wall_dimensions(t_wall_info *wall, double dist);
void			ft_draw_textured_line(t_data *data, int x, t_wall_info *wall);

/*raycasting.c*/
void			ft_cast_rays_2d(t_data *data);
t_ray_hit		*ft_cast_all_rays(t_data *data);

/*raycasting_3d_utils.c*/
void			init_ray_calc(t_ray_calc *ray, t_data *data, double angle);

/*draw_utils.c*/
void			ft_put_pixel(t_data *data, int x, int y, int color);
void			ft_draw_square(t_data *data, t_draw_pos pos);
void			ft_draw_line(t_data *data, t_draw_pos start, t_draw_pos end);

/*draw_utils2.c*/
void			ft_draw_vertical_line(t_data *data, t_draw_pos pos);

/*movement.c*/
void			move_player(t_player *player, t_data *data);

/* movement2.c */
void			rotate_player(t_player *player);

/*===== GAME/HOOKS =====*/

/*hooks.c*/
int				ft_handle_keypress(int keycode, t_data *data);
int				ft_handle_keyrelease(int keycode, t_data *data);
int				ft_close_game(t_data *data);
void			ft_setup_hooks(t_data *data);

/*===== GAME/UTILS =====*/

/*exit.c*/
void			ft_clean_exit(t_data *data);

/* render_helpers.c */
double			ft_normalize_angle(double angle);
int				ft_clamp_int(int value, int min, int max);
double			ft_dist_btw_points(double x1, double y1, double x2, double y2);

#endif
