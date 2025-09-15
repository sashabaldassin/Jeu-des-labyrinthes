
#include<stdio.h>
#include<stdlib.h>
#include <math.h>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>


//definitions de la taille et position de la fenetre
int width  = 870;       int height = 480;  
int position_x = 0 ;
int position_y = 0 ;

int main()
{

    SDL_bool program_on = SDL_TRUE; 
    SDL_Event event;
    SDL_Window * window   = NULL; // fenetre utilisee par le programme
    SDL_Renderer * renderer = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) == -1)  /* SDL_INIT_EVERYTHING */ 
    {
        fprintf(stderr, "Erreur d'initialisation de la SDL : %s\n", SDL_GetError());
        return EXIT_FAILURE;   
    } 
    window = SDL_CreateWindow(
       "magnifique Fenêtre :)",               // codage en utf8, donc accents possibles
       0, 0,                                  // coin haut gauche en haut gauche de l'écran
       400, 300,                              // largeur = 400, hauteur = 300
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
    

    //Variable qui défini si le fenetre doit grandir ou non.
    int switch_size=0;


    

    while(program_on){
        
        //Permet de faire grossir et rétrécir la taille de la fenetre en oscillant 
        if (width>1000) switch_size=0;
        else{
            if (width<400) switch_size=1;
        }
        //permet de faire grandir ou rétrécir la fenetre en fonction de  switch_size
        if (switch_size==1)
        {
            SDL_SetRenderDrawColor(renderer, 10, 10, 0, 0);
            width=width+2;
            height=height+1;
        }
        else{
            SDL_SetRenderDrawColor(renderer, 255, 255,255, 0);
            width=width-2;
            height=height-1;
        }
        
        //permet de faire bouger la fenetre avec les flèches directionnelle
        SDL_SetWindowSize(window , width, height);

        const Uint8* keystates = SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier
        if (keystates[SDL_SCANCODE_UP]) 
        {                    // Lorsque la touche flèche haut est enfoncée...         
            position_y=position_y-10;
            SDL_SetWindowPosition(window , position_x, position_y);
        }
        if (keystates[SDL_SCANCODE_DOWN]) 
        {
            position_y=position_y+10;
            SDL_SetWindowPosition(window , position_x, position_y);       
        }
        if (keystates[SDL_SCANCODE_LEFT]) 
        {
            position_x=position_x-10;
            SDL_SetWindowPosition(window , position_x, position_y);
        }
        if (keystates[SDL_SCANCODE_RIGHT]) 
        {
            position_x=position_x+10;
            SDL_SetWindowPosition(window , position_x, position_y);              
        }


        /*lance la bouche d'evenement et gère tout les evenement a traiter*/
    
        if (SDL_PollEvent(&event)) 
        {   
            switch(event.type) 
            {
                case SDL_WINDOWEVENT:
                    printf("window event\n");
                    switch (event.window.event)  
                    {
                        case SDL_WINDOWEVENT_CLOSE:  
                            printf("appui sur la croix\n");
                            break;
                        case SDL_WINDOWEVENT_SIZE_CHANGED:
                           printf("Nouvelle taille : %d %d\n", width, height);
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
        //SDL_Delay(1);
        }
    
    
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window)   SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
