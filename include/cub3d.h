/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 05:13:49 by bchagas-          #+#    ##             */
/*   Updated: 2026/08/09 18:00:00 by brendos-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <stdio.h>
# include <fcntl.h>
# include <math.h>
# include <sys/time.h>
# include "../lib/libft/libft.h"
# include "../lib/mlx/mlx.h"

# define W_WIDTH 1200
# define W_HEIGHT 800

/*
** MOVE_SPEED is in map cells per second and ROT_SPEED in radians per
** second. They are scaled by the real duration of each frame, so the
** camera behaves the same whether the machine runs at 25 or at 120
** frames per second.
** MAX_DELTA caps that duration, so a frame delayed by dragging the
** window cannot teleport the player across a wall.
** COLL_MARGIN is the player "radius" used by collision detection.
** MIN_DIST prevents a division by zero when scaling the wall height.
** MOUSE_SENS turns one pixel of horizontal mouse movement into
** radians: lower it for a slower camera, raise it for a faster one.
** At 0.0012 a full 1200 pixel sweep turns roughly 82 degrees.
** MOUSE_MAX_STEP caps how many pixels a single event may be worth, so
** one sudden flick cannot spin the camera around.
** MOUSE_EDGE is the distance to a border that triggers a recentre.
*/
# define MOVE_SPEED 3.0
# define ROT_SPEED 2.2
# define MAX_DELTA 0.1
# define COLL_MARGIN 0.18
# define MIN_DIST 0.0001
# define MOUSE_SENS 0.0012
# define MOUSE_MAX_STEP 60
# define MOUSE_EDGE 100

/*
** X11 key codes.
*/
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_E 101
# define KEY_M 109
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_UP 65362
# define KEY_DOWN 65364

/*
** X11 events and their matching masks.
*/
# define EV_KEYPRESS 2
# define EV_KEYRELEASE 3
# define EV_MOUSEMOVE 6
# define EV_EXPOSE 12
# define EV_DESTROY 17
# define M_KEYPRESS 1L
# define M_KEYRELEASE 2L
# define M_MOUSEMOVE 64L
# define M_EXPOSE 32768L
# define M_DESTROY 131072L

/*
** Minimap (bonus part). MINI_RAD is the radius, in map cells, of the
** window drawn around the player.
*/
# define MINI_TILE 12
# define MINI_RAD 5
# define MINI_MARGIN 16
# define MINI_DOT 2
# define C_MINI_WALL 0x7A8899
# define C_MINI_FLOOR 0x1B2130
# define C_MINI_VOID 0x0A0C10
# define C_MINI_DOOR 0xB56520
# define C_MINI_PLAYER 0xF2C14E

/*
** Map cells. DOOR_SHUT and DOOR_OPEN only ever appear in the bonus
** build: the mandatory parser rejects them as invalid characters.
*/
# define CELL_FLOOR '0'
# define CELL_WALL '1'
# define DOOR_SHUT 'D'
# define DOOR_OPEN 'O'
# define DOOR_TEX_PATH "./textures/door.xpm"

typedef struct s_vec_d
{
	double	x;
	double	y;
}	t_vec_d;

typedef struct s_vec_i
{
	int	x;
	int	y;
}	t_vec_i;

/*
** Scene data read from the .cub file. grid is always a perfect
** rectangle of size.y rows by size.x columns: parse_map pads the short
** rows with spaces, so the rest of the program can index it safely.
*/
typedef struct s_map
{
	char	**grid;
	t_vec_i	size;
	int		floor_color;
	int		ceil_color;
	char	*no_path;
	char	*so_path;
	char	*we_path;
	char	*ea_path;
}	t_map;

/*
** Element identifiers of the .cub file, used to detect duplicates and
** missing entries while parsing.
*/
enum e_element_id
{
	EL_NO,
	EL_SO,
	EL_WE,
	EL_EA,
	EL_F,
	EL_C,
	EL_COUNT
};

/*
** Indexes into cub->tex[]. The first four match EL_NO..EL_EA on
** purpose, so an element id can be used directly as a texture slot.
** TEX_DOOR is only loaded by the bonus build.
*/
enum e_texture_id
{
	TEX_NO,
	TEX_SO,
	TEX_WE,
	TEX_EA,
	TEX_DOOR,
	TEX_COUNT
};

/*
** size holds the real width and height of the image. It is what keeps
** get_tex_color from reading past the buffer when a texture is not
** 64x64.
*/
typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	t_vec_i	size;
}	t_img;

/*
** Key state: switched on by KeyPress and off by KeyRelease. The actual
** movement is applied once per frame, in update_player.
*/
typedef struct s_keys
{
	int	forward;
	int	back;
	int	left;
	int	right;
	int	turn_left;
	int	turn_right;
}	t_keys;

typedef struct s_player
{
	t_vec_d	pos;
	t_vec_d	dir;
	t_vec_d	plane;
	char	orientation;
	double	move_speed;
	double	rot_speed;
}	t_player;

/*
** hit_cell stores the character the ray stopped on. Keeping it here
** avoids indexing the grid again after the DDA, which would read out
** of bounds when the ray left the map.
*/
typedef struct s_ray
{
	double	camera_x;
	t_vec_d	dir;
	t_vec_d	side_dist;
	t_vec_d	delta_dist;
	t_vec_i	map;
	t_vec_i	step;
	int		hit;
	char	hit_cell;
	int		side;
	double	perp_wall_dist;
	double	wall_x;
	int		line_height;
	int		draw_start;
	int		draw_end;
	int		tex_idx;
	int		tex_x;
	double	step_tex;
	double	tex_pos;
}	t_ray;

/*
** tmp_lines and tmp_split hold the parser's temporary allocations.
** They live in the struct so that exit_error can release them from any
** point of the parsing, without leaking on the error path.
*/
typedef struct s_cub
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_map		map;
	t_player	player;
	t_ray		ray;
	t_img		buffer;
	t_img		tex[TEX_COUNT];
	t_keys		keys;
	int			minimap_on;
	int			mouse_x;
	long		last_time;
	char		**tmp_lines;
	char		**tmp_split;
}	t_cub;

/*
** init.c
*/
void	init_mlx(t_cub *cub);
void	init_window(t_cub *cub);
void	init_buffer(t_cub *cub);

/*
** events.c
*/
void	setup_events(t_cub *cub);
int		key_press(int key, t_cub *cub);
int		key_release(int key, t_cub *cub);
int		on_expose(t_cub *cub);
int		game_loop(t_cub *cub);

/*
** render.c
*/
void	my_mlx_pixel_put(t_img *img, int x, int y, int color);
void	render_frame(t_cub *cub);
void	update_delta_time(t_cub *cub);

/*
** raycast/raycast.c
*/
void	raycast_engine(t_cub *cub);
void	init_ray_math(t_cub *cub, int x);
void	draw_column(t_cub *cub, int x);

/*
** raycast/wall.c
*/
int		get_wall_texture_index(t_cub *cub);
void	setup_texture_math(t_cub *cub);
void	draw_ceiling(t_cub *cub, int x);
void	draw_floor(t_cub *cub, int x);
void	draw_wall(t_cub *cub, int x);

/*
** raycast/dda.c
*/
void	calc_step_side_dist(t_cub *cub);
void	perform_dda(t_cub *cub);
int		ray_out_of_map(t_cub *cub);
void	calc_wall_height(t_cub *cub);

/*
** player/movement.c and player/rotation.c
*/
void	update_player(t_cub *cub);
void	move_player(t_cub *cub, int dir);
void	strafe_player(t_cub *cub, int dir);
void	rotate_camera(t_cub *cub, double angle);
int		is_walkable(t_cub *cub, double x, double y);
int		can_move(t_cub *cub, double x, double y);

/*
** textures.c
*/
void	load_textures(t_cub *cub);
void	load_one_texture(t_cub *cub, int id, char *path);
int		get_tex_color(t_img *tex, int x, int y);

/*
** parse/
*/
void	parse_scene(t_cub *cub, char *file);
int		parse_elements(t_cub *cub, char **lines);
void	parse_color(t_cub *cub, char *str, int *dst);
void	parse_map(t_cub *cub, char **lines, int from);
void	validate_map(t_cub *cub);
void	init_player(t_cub *cub);
void	free_str_array(char **arr);
int		is_blank_line(char *s);
int		is_map_line(char *s);
void	strip_eol(char *s);
int		is_readable_file(char *file);

/*
** clean.c
*/
void	free_map_grid(t_cub *cub);
void	destroy_textures(t_cub *cub);
void	free_all(t_cub *cub);
int		close_game(t_cub *cub);
void	exit_error(t_cub *cub, char *msg, char *detail);

/*
** Bonus hooks. no_bonus.c holds do-nothing versions used by "make",
** and src/bonus/ holds the real ones used by "make bonus".
*/
char	*map_charset(void);
void	draw_minimap(t_cub *cub);
void	setup_mouse(t_cub *cub);
void	load_door_texture(t_cub *cub);
void	toggle_door(t_cub *cub);

#endif
