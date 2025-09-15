
#include<stdio.h>
#include<stdlib.h>
#include <math.h>
#include <string.h>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

//défini l'etat initial de la fenetre
int width  = 870; 
int height = 480;  
int position_x = 0 ;
int position_y = 0 ;
int time = 0;


 void draw(SDL_Renderer* renderer) {
    /*fonction qui affiche dans la fenetre une ligne, un rectangle vide et un rectangle plein */
    SDL_Rect rectangle;  

    rectangle.x = 0;                              
    rectangle.y = 0;                                                  
    rectangle.w = 400;                                                
    rectangle.h = 400;

    SDL_SetRenderDrawColor(renderer, 250, 250, 250, 255);   
    SDL_RenderDrawRect(renderer,&rectangle) ; 

    rectangle.x = 0;                              
    rectangle.y = 0;                                                  
    rectangle.w = 400;                                                
    rectangle.h = 200;
    SDL_SetRenderDrawColor(renderer, 0, 250, 250, 255);   
    SDL_RenderFillRect(renderer,&rectangle);

    SDL_SetRenderDrawColor(renderer, 250, 250, 250, 255);   
    SDL_RenderDrawLine(renderer,0,0,400,400);
 }

void animation(SDL_Renderer* renderer,int time,int x,int y,int width,int height)
{       /*genere une animation d'un rectangle qui change de couleur avec le temps*/
    int red=0;
    int green=0;
    int blue =0;
    red=(red+time)%255;
    blue=(blue-time)%255;
    green=(green+time)%255;
    SDL_Rect rectangle;  

    rectangle.x = (x+time)%width;                              
    rectangle.y = (y+time)%height ;                                                  
    rectangle.w = (400+time)%(width/2);                                                
    rectangle.h = (400+time)%(height/2);
    SDL_SetRenderDrawColor(renderer, red, green, blue, 255);   
    SDL_RenderDrawRect(renderer,&rectangle) ; 
    
}

void animation_windows(SDL_Renderer* renderer,int *x,int *y,int width,int height,int *depassement_x, int *depassement_y,int* red, int* blue, int* green)
{   /*fonction qui genere n rectangle qui avance en ligne droite
    change de trajectoire pour ne pas sortir de la fenetre
    change de couleur par changement de trajectoire*/
    SDL_Rect rectangle; 
    

    if (*x<=0) {
        *depassement_x=0; 
        *red= rand()%255;
        *blue=  rand()%255;
        *green=  rand()%255;
    }
    if (*x>=(width-100)) 
    {
        *depassement_x=1;
        *red= rand()%255;
        *blue=  rand()%255;
        *green=  rand()%255;
    }
    if (*y<=0) {
        *depassement_y=0;
        *red= rand()%255;
        *blue=  rand()%255;
        *green=  rand()%255;
    };
    if (*y>=(height-60)) {
        *depassement_y=1;
        *red= rand()%255;
        *blue=  rand()%255;
        *green=  rand()%255;
    }

    if (*depassement_x)
        *x=*x-1;
    else 
        *x=*x+1;
    if (*depassement_y)
        *y=(*y)-1;
    else 
        (*y)=*y+1;

    rectangle.x = *x;                              
    rectangle.y = *y;                                                  
    rectangle.w = 100;                                                
    rectangle.h = 60;
    SDL_SetRenderDrawColor(renderer, *red, *green, *blue, 255);   
    SDL_RenderFillRect(renderer,&rectangle);
}

void curseur_carre(SDL_Renderer* renderer,int x,int y)
{       /*affiche un carre vert qui suit le curseur*/
    SDL_Rect rectangle; 
    rectangle.x = x-25;                              
    rectangle.y = y-25;                                                  
    rectangle.w = 50;                                                
    rectangle.h = 50;
    SDL_SetRenderDrawColor(renderer, 128, 255, 0, 255);   
    SDL_RenderFillRect(renderer,&rectangle);
}


int main()
{

    /*initialisation des variable d'affichage*/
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

    //initialisation des positions des carres et couleur
    int depassement_x=0;
    int depassement_y=0;
    int x=0;
    int y=0;
    int red= rand()%255;
    int blue=  rand()%255;
    int green=  rand()%255;
    //affichage de la fenetre
    Sint32 mousex=0;
    Sint32 mousey=0;
    int w;
    int h;
    while(program_on){

        //clear le rendu
        SDL_SetRenderDrawColor(renderer,0,0,0,0);
        SDL_RenderClear(renderer);


        //affichage du rendu:

        SDL_GetWindowSize(window, &w, &h);
        
        //animation( renderer, time,60,5,w,h);
        //animation( renderer, time,200,80,w,h);
        //draw(renderer);
        animation_windows(renderer,px,py,w, h, &depassement_x, &depassement_y,&red,&blue,&green);

   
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
                case SDL_MOUSEMOTION:
                    mousex=event.motion.x;
                    mousey=event.motion.y;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    printf("Clic :%d %d\n", event.button.x, event.button.y);
                    
                    break;
                case SDL_QUIT : 
                    printf("On quitte\n");    
                    program_on = SDL_FALSE;
            
                }
            
        }
        curseur_carre(renderer, mousex, mousey);
        SDL_RenderPresent(renderer);    
        SDL_Delay(1);
        time++;
        }
    
    
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window)   SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
