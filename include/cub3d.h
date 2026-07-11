/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brendos- <brendos-@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 05:13:49 by bchagas-          #+#    #+#             */
/*   Updated: 2026/07/11 14:19:15 by brendos-         ###   ########.fr       */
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
# include "../lib/libft/libft.h"
# include "../lib/mlx/mlx.h"


# define W_WIDTH 1200
# define W_HEIGHT 800

# define MINI_TILE_SIZE 12
# define MINI_RAD 5
# define PLAYER_SIZE 12


typedef struct s_vec_d {
    double  x;
    double  y;
} t_vec_d;

typedef struct s_vec_i {
    int     x;
    int     y;
} t_vec_i;

# include "text_parse.h"

typedef struct s_minimap {
    t_vec_i player; /* Posição do jogador no minimapa */
    t_vec_i start;  /* Coordenadas de início de desenho do minimapa */
    t_vec_i center; /* Centro do minimapa */
    int     map_on; /* Flag para ligar/desligar o minimapa na tela */
} t_minimap;

typedef struct s_img {
    void    *img_ptr;     /* Ponteiro da imagem gerado pela minilibX */
    char    *addr;        /* Endereço de memória dos pixels da imagem */
    int     bpp;          /* Bits Per Pixel */
    int     line_len;     /* Comprimento da linha de pixels */
    int     endian;       /* Ordem dos bytes */
    t_vec_i size;         /* size.x (largura) e size.y (altura) */
} t_img;


typedef struct s_player {
    t_vec_d pos;         /* Posição exata do jogador no mapa (x, y) */
    t_vec_d dir;         /* Vetor de direção da câmera (x, y) */
    t_vec_d plane;       /* Plano da câmera para o FOV (x, y) */
    char    orientation; /* Orientação inicial lida do mapa (N, S, E, W) */
    double  mov_speed;   /* Velocidade de caminhada do jogador */
    double  rot_speed;   /* Velocidade de giro da câmera */
} t_player;

typedef struct s_ray {
    double  camera_x;       /* Coordenada da câmera no eixo X (-1 a 1) */
    t_vec_d dir;            /* Direção exata do raio (x, y) */
    t_vec_d side_dist;      /* Distância acumulada até a próxima linha de grade */
    t_vec_d delta_dist;     /* Comprimento do raio entre as linhas da grade */
    t_vec_i map;            /* Bloco do mapa em que o raio está (x, y) */
    t_vec_i step;           /* Direção do salto no DDA, 1 ou -1 (x, y) */
    int     side;           /* Atingiu face Norte/Sul (0) ou Leste/Oeste (1)? */
    double  perp_wall_dist; /* Distância corrigida (evita efeito fisheye) */
    double  wall_x;         /* Ponto exato onde o raio atingiu a parede */
    int     line_height;    /* Altura da linha na tela */
    int     draw_start;     /* Início do desenho no eixo Y da tela */
    int     draw_end;       /* Fim do desenho no eixo Y da tela */
    int     offset_y;       /* Deslocamento Y para precisão na textura */
} t_ray;

typedef struct s_cub {
    void        *mlx_ptr;
    void        *win_ptr;
    t_map       map;
    t_player    player;
    t_ray       ray;
    t_img       buffer;
    t_img       tex[4];
    int         mouse_enable; /* Flag para controlar se a rotação por mouse está ativa */
    t_minimap   mini;         /* Estrutura do sistema de minimapa */
} t_cub;


void	init_mlx(t_cub *cub);
void	render_background(t_cub *cub);
void	setup_events(t_cub *cub);
void	init_mock_data(t_cub *cub); // feita para testar sem o parse depois apagar.

#endif