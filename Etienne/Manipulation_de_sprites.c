
#include<stdio.h>
#include<stdlib.h>
#include <math.h>
#include <string.h>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>


#define AFFICHAGE_SDL 1
#define NOMBRE_DE_TILE_PAR_LONGUEUR 10
#define NOMBRE_DE_TILE_PAR_HAUTEUR 10
#if FORMAT_AFFICHAGE == 1 
    #include<SDL2/SDL.h>
    #include<SDL2/SDL_image.h>

#endif 

int ** creation_de_map()
{
    int** map = malloc(20 * sizeof(int*));
    for (int i = 0; i < 20; i++) {
        map[i] = malloc(20 * sizeof(int));
        for (int j = 0; j < 20; j++) {
            map[i][j] = 0;
        }
    }
    return map;
}

void ajouter_element_map(int **map,int element, int position_x, int position_y)
{
    map[position_y][position_x]= element;
}

int ** map_perso(int** map) 
{
    ajouter_element_map(map,1,1,1);
    ajouter_element_map(map,1,1,2);
    ajouter_element_map(map,1,2,1);
    ajouter_element_map(map,1,2,2);
    ajouter_element_map(map,1,2,3);
    ajouter_element_map(map,1,3,3);
    ajouter_element_map(map,1,4,3);
    ajouter_element_map(map,1,3,4);
    ajouter_element_map(map,1,3,4);
    ajouter_element_map(map,1,3,4);
    ajouter_element_map(map,1,5,5);
    ajouter_element_map(map,1,6,5);
    ajouter_element_map(map,1,7,5);
    ajouter_element_map(map,1,7,4);
    ajouter_element_map(map,1,6,4);
    ajouter_element_map(map,1,5,7);
    ajouter_element_map(map,1,4,6);
    ajouter_element_map(map,1,4,7);
    ajouter_element_map(map,1,4,5);
    ajouter_element_map(map,1,4,4);

    return map;
}

void afficher_map(int ** map, int position_x, int position_y)
{
    
    for (int i =0; i<20;i++)
    {
        for (int j=0; j<20;j++)
        {
            if ((position_x==j)&&(position_y==i))
            {
                printf("|\033[1;31m%d\033[0m", map[i][j]);
            }
            else
            {
                printf("|%d",map[i][j]);
            }
        }
        printf("|\n");
    }
    printf("\n");
}

int* position_tableau_vers_SDL(int x,int y, int zoom)
{
    int* position = malloc(2 * sizeof(int));
    position[0] = x * 16 * zoom;
    position[1] = y * 16 * zoom;
    return position;
}
int* position_SDL_vers_tableau(int x,int y, int zoom)
{
    int* position = malloc(2 * sizeof(int));
    position[0] = x / (16 * zoom);
    position[1] = y / (16 * zoom);
    return position;
}

int deplacement_possible_tableau(int ** map, int x, int y, int direction)
{   //déplacement vaux 1 pour en haut et tourne dans le sens trigo en augmentant
    switch(direction)
    {
    case 1: // haut
        if (y > 0 && (map[y-1][x])) return 1;
        break;
    case 2: // gauche
        if (x > 0 && (map[y][x-1])) return 1;
        break;
    case 3: // bas
        if (y < 20 && map[y+1][x]) return 1;
        break;
    case 4: // droite
        if (x < 20 && map[y][x+1]) return 1;
        break;
    }
    printf("erreur");
    return 0;
}

void deplacement(int **map,int *x, int *y, int direction)
{
    if (deplacement_possible_tableau(map,*x,*y,direction))
    {
    switch(direction)
    {
    case 1: // haut
        *x = *x;
        *y = *y-1;
        break;
    case 2: // gauche
        *x = *x-1;
        *y = *y;
        break;
    case 3: // bas
        *x = *x;
        *y = *y+1;
        break;
    case 4: // droite
        *x = *x+1;
        *y = *y;

        break;
    }
    }
} 


void liberer_map(int** map) {
    for (int i = 0; i < 20; i++) {
        free(map[i]);
    }
    free(map);
}



void animation_personnage(SDL_Texture* my_texture,
               SDL_Window* window,
               SDL_Renderer* renderer, 
               int ligne
            ,int time) {
     SDL_Rect 
           source = {0},                    // Rectangle définissant la zone totale de la planche
           window_dimensions = {0},         // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
           destination = {0},               // Rectangle définissant où la zone_source doit être déposée dans le renderer
           state = {0};                     // Rectangle de la vignette en cours dans la planche 

    SDL_GetWindowSize(window,              // Récupération des dimensions de la fenêtre
               &window_dimensions.w,
               &window_dimensions.h);
    SDL_QueryTexture(my_texture,           // Récupération des dimensions de l'image
              NULL, NULL,
              &source.w, &source.h);

     /* Mais pourquoi prendre la totalité de l'image, on peut n'en afficher qu'un morceau, et changer de morceau :-) */

     int nb_images = 4;                     // Il y a 8 vignette dans la ligne de l'image qui nous intéresse
     float zoom = 5;                        // zoom, car ces images sont un peu petites
     int offset_x = source.w / nb_images,   // La largeur d'une vignette de l'image, marche car la planche est bien réglée
         offset_y = source.h / 9;           // La hauteur d'une vignette de l'image, marche car la planche est bien réglée
       

     state.x = offset_x*(int)(time) ;                          // La première vignette est en début de ligne
     state.y = offset_y*ligne;                // On s'intéresse à la 4ème ligne, le bonhomme qui court
     state.w = offset_x;                    // Largeur de la vignette
     state.h = offset_y;                    // Hauteur de la vignette

     destination.w = offset_x * zoom;       // Largeur du sprite à l'écran
     destination.h = offset_y * zoom;       // Hauteur du sprite à l'écran

     destination.y =                        // La course se fait en milieu d'écran (en vertical)
       (window_dimensions.h - destination.h) /2;

    destination.x = (window_dimensions.w - destination.w) /2;;                   // Position en x pour l'affichage du sprite
    state.x += offset_x;                 // On passe à la vignette suivante dans l'image
    state.x %= source.w; 
        
    SDL_RenderCopy(renderer, my_texture, // Préparation de l'affichage
          &state,
          &destination);  
       
            
}


void play_with_texture_3(SDL_Texture* my_texture,
               SDL_Window* window,
               SDL_Renderer* renderer) 
{
    SDL_Rect 
      source = {0},                             // Rectangle définissant la zone de la texture à récupérer
      window_dimensions = {0},                  // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
      destination = {0};                        // Rectangle définissant où la zone_source doit être déposée dans le renderer
                                
    SDL_GetWindowSize(                      
    window, &window_dimensions.w,               
    &window_dimensions.h);                      // Récupération des dimensions de la fenêtre
    SDL_QueryTexture(my_texture, NULL, NULL,         
                     &source.w,                 
             &source.h);                    // Récupération des dimensions de l'image
                                
    /* On décide de déplacer dans la fenêtre         cette image */
    float zoom = 0.5;                              // Facteur de zoom entre l'image source et l'image affichée
                                
    int nb_it = 200;                                // Nombre d'images de l'animation
    destination.w = source.w * zoom;                // On applique le zoom sur la largeur
    destination.h = source.h * zoom;                // On applique le zoom sur la hauteur
    destination.x =                     
    (window_dimensions.w - destination.w) / 2;  // On centre en largeur
    float h = window_dimensions.h - destination.h;  // hauteur du déplacement à effectuer

    for (int i = 0; i < nb_it; ++i) {
      destination.y =
      h * (1 - exp(-5.0 * i / nb_it) / 2 *
               (1 + cos(10.0 * i / nb_it * 2 *
                M_PI)));              // hauteur en fonction du numéro d'image


      SDL_SetTextureAlphaMod(my_texture,(1.0-1.0*i/nb_it)*255);      // L'opacité va passer de 255 à 0 au fil de l'animation
      SDL_RenderCopy(renderer, my_texture, &source, &destination);   // Préparation de l'affichage
      SDL_RenderPresent(renderer);                  // Affichage de la nouvelle image
    } 
}


  void personnage_au_repos(SDL_Texture * personnage, SDL_Window* window, SDL_Renderer* renderer)
{
    SDL_Rect 
           source = {0},                    // Rectangle définissant la zone totale de la planche
           window_dimensions = {0},         // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
           destination = {0},               // Rectangle définissant où la zone_source doit être déposée dans le renderer
           state = {0};                     // Rectangle de la vignette en cours dans la planche 

    SDL_GetWindowSize(window,              // Récupération des dimensions de la fenêtre
               &window_dimensions.w,
               &window_dimensions.h);
    SDL_QueryTexture(personnage,           // Récupération des dimensions de l'image
              NULL, NULL,
              &source.w, &source.h);

     /* Mais pourquoi prendre la totalité de l'image, on peut n'en afficher qu'un morceau, et changer de morceau :-) */

     int nb_images = 4;                     // Il y a 8 vignette dans la ligne de l'image qui nous intéresse
     float zoom = 5;                        // zoom, car ces images sont un peu petites
     int offset_x = source.w / nb_images,   // La largeur d'une vignette de l'image, marche car la planche est bien réglée
         offset_y = source.h / 9;           // La hauteur d'une vignette de l'image, marche car la planche est bien réglée
       

     state.x = offset_x ;                          // La première vignette est en début de ligne
     state.y = offset_y*0;                // On s'intéresse à la 4ème ligne, le bonhomme qui court
     state.w = offset_x;                    // Largeur de la vignette
     state.h = offset_y;                    // Hauteur de la vignette

     destination.w = offset_x * zoom;       // Largeur du sprite à l'écran
     destination.h = offset_y * zoom;       // Hauteur du sprite à l'écran

     destination.y =                        // La course se fait en milieu d'écran (en vertical)
       (window_dimensions.h - destination.h) /2;

    destination.x = (window_dimensions.w - destination.w) /2;;                   // Position en x pour l'affichage du sprite
    state.x += offset_x;                 // On passe à la vignette suivante dans l'image
    state.x %= source.w; 
        
    SDL_RenderCopy(renderer, personnage, // Préparation de l'affichage
          &state,
          &destination);
}

void background(SDL_Texture* my_texture, SDL_Window* window, SDL_Renderer* renderer, int x, int y,int zoom)
{
    SDL_Rect 
        source = {0},                             // Rectangle définissant la zone de la texture à récupérer
        window_dimensions = {0},                  // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
        destination = {0};  
    SDL_GetWindowSize(                      
    window, &window_dimensions.w,               
    &window_dimensions.h);                              
    SDL_QueryTexture(my_texture, NULL, NULL,
             &source.w, &source.h);
    
    destination.w = source.w * zoom;         // La destination est un zoom de la source
    destination.h = (source.h-50) * zoom;      // Facteur de zoom à appliquer    
    destination.y = y;
    destination.x = x; 
    
    SDL_RenderCopy(renderer, my_texture,     // Préparation de l'affichage  
              &source,
              &destination);
  
    
    
     
}

void manipulation_d_image(SDL_Texture* my_texture,  SDL_Renderer* renderer)
{
    SDL_Rect 
        source = {0},                             // Rectangle définissant la zone de la texture à récupérer
        window_dimensions = {0},                  // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
        destination = {0};                        // Rectangle définissant où la zone_source doit être déposée dans le renderer
                                
    
    SDL_QueryTexture(my_texture, NULL, NULL,
             &source.w, &source.h); 

    float zoom = 1;                        // Facteur de zoom à appliquer    
       destination.w = source.w * zoom;         // La destination est un zoom de la source
       destination.h = source.h * zoom;         // La destination est un zoom de la source
       destination.x =
     (window_dimensions.w - destination.w) /2;     // La destination est au milieu de la largeur de la fenêtre
       destination.y =
       (window_dimensions.h - destination.h) / 2;  // La destination est au milieu de la hauteur de la fenêtre

    SDL_RenderCopy(renderer, my_texture,     // Préparation de l'affichage  
              &source,
              &destination);                      // Création de l'élément à afficher

}


 int main()
{
    if (AFFICHAGE_SDL)
    {
        
    SDL_bool program_on = SDL_TRUE; 
    SDL_Event event;
    SDL_Window * window   = NULL; // fenetre utilisee par le programme
    SDL_Renderer * renderer = NULL;
    

    SDL_Texture* image1; 
    SDL_Texture* decore1; 
    SDL_Texture* personnage; 
    SDL_Texture* nuage;

    if (SDL_Init(SDL_INIT_VIDEO) == -1)  /* SDL_INIT_EVERYTHING */ 
    {
        fprintf(stderr, "Erreur d'initialisation de la SDL : %s\n", SDL_GetError());
        return EXIT_FAILURE;   
    } 
    
    window = SDL_CreateWindow(
       "magnifique Fenêtre :)",                    // codage en utf8, donc accents possibles
       0, 0,                                  // coin haut gauche en haut gauche de l'écran
       1000, 600,                              // largeur = 400, hauteur = 300
       SDL_WINDOW_RESIZABLE); 
    
    if (window == NULL) //si la fenetre a pu se créer
    {
        fprintf(stderr, "Erreur a la creation de la fenetre : %s\n", SDL_GetError()); 
    } else 
    {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED ); // | SDL_RENDERER_PRESENTVSYNC 
        if (renderer == 0) {
            fprintf(stderr, "Erreur de creation d'un renderer : %s\n", SDL_GetError());
        }
    }
    image1 = IMG_LoadTexture(renderer,"./image/map.png");
    if (image1 == NULL) fprintf(stderr, "Erreur a la creation de la fenetre : %s\n", SDL_GetError());
    personnage = IMG_LoadTexture(renderer,"./image/dwarf.png");
    if (personnage == NULL) fprintf(stderr, "Erreur a la creation de la fenetre : %s\n", SDL_GetError());
    nuage = IMG_LoadTexture(renderer,"./image/nuage.png");
    if (nuage == NULL) fprintf(stderr, "Erreur a la creation de la fenetre : %s\n", SDL_GetError());
    decore1 = IMG_LoadTexture(renderer,"./image/autre_iles.png");
    if (decore1 == NULL) fprintf(stderr, "Erreur a la creation de la fenetre : %s\n", SDL_GetError());
    

    
    //gestion de la fenetre
    
    int position_du_decore_y = 300;
    int position_du_decore_x = 400;
    int position_nuage_y = 0;
    int position_nuage_x = 0;

    int time =0 ;
    int animation_time=0;
    



    while(program_on){

        position_nuage_x =position_nuage_x-3;
        if (position_nuage_x<-2697)
            position_nuage_x=0;
        background( nuage,  window, renderer, position_nuage_x, position_nuage_y,1);

        //mouvement
        
        const Uint8* keystates = SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier
    
        if (keystates[SDL_SCANCODE_UP]) 
    {      // Lorsque la touche flèche haut est enfoncée.d'eplace le décore vers le bas et anime le personnage vers le haut
        position_du_decore_y= position_du_decore_y + 2;
        
        background( image1,  window, renderer, position_du_decore_x, position_du_decore_y,4);
        animation_personnage(personnage,
               window,
                renderer, 2,animation_time);
        background( decore1,  window, renderer, position_du_decore_x*1.5, position_du_decore_y*1.6,5);

    }
    else{if (keystates[SDL_SCANCODE_DOWN]) 
    {       // Lorsque la touche flèche bas est enfoncée deplace le décore vers le haut et anime le personnage pour aller en bas
        position_du_decore_y= position_du_decore_y - 2;  
    
        background( image1,  window, renderer, position_du_decore_x, position_du_decore_y,4);
        animation_personnage(personnage,
               window,
                renderer, 3,animation_time);  
        background( decore1,  window, renderer, position_du_decore_x*1.5, position_du_decore_y*1.6,5);    
    }
    else{if (keystates[SDL_SCANCODE_LEFT]) 
    {       // Lorsque la touche flèche gauche est enfoncée deplace le décore vers la droite et anime le personnage pour aller a gauche
        position_du_decore_x =position_du_decore_x+2;
        background( image1,  window, renderer, position_du_decore_x, position_du_decore_y,4);
        animation_personnage(personnage,
               window,
                renderer, 4,animation_time);
        background( decore1,  window, renderer, position_du_decore_x*1.5, position_du_decore_y*1.6,5);
    }
    else{if (keystates[SDL_SCANCODE_RIGHT]) 
    {       // Lorsque la touche flèche droite est enfoncée deplace le décore vers la gauche et anime le personnage pour aller a droite

        position_du_decore_x =position_du_decore_x-2;
        background( image1,  window, renderer, position_du_decore_x, position_du_decore_y,4);
        animation_personnage(personnage,
               window,
                renderer, 1,animation_time);
        background( decore1,  window, renderer, position_du_decore_x*1.5, position_du_decore_y*1.6,5);
    }
    else{   //animation par défaut du décore et du personnage
        background( image1,  window, renderer, position_du_decore_x, position_du_decore_y,4);
        personnage_au_repos(personnage,  window,  renderer);
        background( decore1,  window, renderer, position_du_decore_x*1.5, position_du_decore_y*1.6,5);
        
    }}}}
    

        //affichage du rendu:
        //manipulation_d_image( image1, window, renderer);

        /*lance la bouche d'evenement et gère tout les evenement a traiter*/
        


        if (SDL_PollEvent(&event)) 
        {   
            switch(event.type) 
            {
                case SDL_WINDOWEVENT:
                    switch (event.window.event)  
                    {
                        case SDL_WINDOWEVENT_CLOSE:  
                            printf("appui sur la croix\n");
                            break;
                        default:
                           
                    }   
                    break;
            
                case SDL_MOUSEBUTTONDOWN:
                    printf("Clic :%d %d\n", event.button.x, event.button.y);
                    
                    break;
                case SDL_QUIT : 
                    printf("On quitte\n");    
                    program_on = SDL_FALSE;
            
                }
          
        }
        time++;
        if (time%20==0)
            animation_time ++;
        SDL_RenderPresent(renderer);
        SDL_Delay(10);   
        SDL_SetRenderDrawColor(renderer,0,200,255,100);
        SDL_RenderClear(renderer);   
    }
    
    
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window)   SDL_DestroyWindow(window);
    if (image1) SDL_DestroyTexture(image1);

    IMG_Quit();
    SDL_Quit();

    return EXIT_SUCCESS;
    }
    
    int x_perso=300;
    int y_perso=400;
    
    int * position = position_SDL_vers_tableau(x_perso,y_perso,4);
    int x_tableau = position[0];
    int y_tableau = position[1];
    int ** map = creation_de_map();
    int program_on = 1;
    map_perso(map);
    while (program_on)
    {
        
    }
    afficher_map(map,x_tableau,y_tableau);
    
    deplacement(map,&x_tableau,&y_tableau,1);
    afficher_map(map,x_tableau,y_tableau);
    deplacement(map,&x_tableau,&y_tableau,1);
    afficher_map(map,x_tableau,y_tableau);
    liberer_map(map);
    return 0;
    
}

