#include<stdio.h>
#include<stdlib.h>
#include <math.h>
#include <string.h>

#define AFFICHAGE_SDL 0
#if FORMAT_AFFICHAGE == 1 
    #include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>
#endif 


#include "algo_sprite.h"

typedef struct tilemap ;
typedef struct listsprite;

tilemap * init_tilemap(nom_fichier)
{
    tilemap * tilemap = (tilemap*)malloc()
}


