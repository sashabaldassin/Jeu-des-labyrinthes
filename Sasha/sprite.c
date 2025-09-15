#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>
 #include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

#define N 10


//Déclaration des variables globales
SDL_Window *window_main = NULL;
SDL_Renderer * renderer = NULL; 
SDL_DisplayMode user;
int largeur = 0;
int hauteur = 0;
int grille[N][N];
int vie = 3;


typedef struct {
    SDL_Texture *image;
    SDL_Rect source;                    // Rectangle définissant la zone totale de la planche
    SDL_Rect window_dimensions;         // Rectangle définissant la fenêtre, on n'utilisera que largeur et hauteur
    SDL_Rect destination;               // Rectangle définissant où la zone_source doit être déposée dans le renderer
    SDL_Rect state;                     // Rectangle de la vignette en cours dans la planche 
    int offset_x;  
    int offset_y;
} reglage_image;

typedef struct position {
    int x;
    int y;
} position;


void affiche_vie()
{
    #ifndef DEBUG

    TTF_Font *font = NULL;
    SDL_Surface * surf;
    SDL_Texture * texttext;
    SDL_Rect r = {0,0,largeur/10, hauteur/10};
    SDL_Color blanc = {255, 255, 255, 0};


    int iW, iH;
    
    if (TTF_Init() != 0) fprintf(stderr, "Erreur d'initialisation TTF : %s\n", TTF_GetError());

    font = TTF_OpenFont("police1.ttf", 35);
    if(!font) fprintf(stderr, "Erreur d'ouverture de la police : %s\n", TTF_GetError());
    

    char * dest;
    sprintf(dest, "vies : %d", vie);
    surf = TTF_RenderText_Blended(font, dest, blanc);
    texttext = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(texttext, NULL, NULL, &iW, &iH);
    SDL_RenderCopy(renderer, texttext, NULL, &r);
    TTF_CloseFont(font);
    #else
    printf("Vies restantes : %d\n", vie);
    #endif
}

int collision(position a, position b) 
{
    return ((a.x == b.x) && (a.y == b.y));
}

void affiche_grille() //On imagine que (0,0) se situe en bas à gauche.
{
    int i = 0;
    int j = 0;

    for(i = N; i >=0 ; i--) {
        for(j = N; j >= 0; j--) printf("- ");
        printf("\n");
        for(j = 0; j < N; j++) {
            if(!grille[j][i]) printf("| ");
            else printf("|%d", grille[j][i]);
        }
        printf("|\n");
    }
    for(j = 0; j < N; j++) printf("- ");
    printf("\n");
}

void loadPicture(char * name, SDL_Rect * source, SDL_Texture ** img)
{
    *img = IMG_LoadTexture(renderer, name);
    if (! *img) fprintf(stderr, "Erreur du chargement de : %s\n", SDL_GetError());
    SDL_QueryTexture(*img, NULL, NULL, &source->w, &source->h);
}


void update_position_mechant(reglage_image mechant_droit, reglage_image mechant_gauche, position *mechant_position, int *pas)
{
#ifndef DEBUG
    if (((mechant_droit.destination.x / (largeur / 10)) - mechant_position->x) != 0 && *pas > 0) mechant_position->x++;

    if (((mechant_gauche.destination.x / (largeur / 10)) - mechant_position->x) != 0) mechant_position->x--;
#else
    if (mechant_position->x == 9 || mechant_position->x == 0)
        *pas = -(*pas);

    mechant_position->x += *pas;
#endif
}

void update_ancienne_pos_grille(position mechant, position perso)
{
    grille[perso.x][perso.y] = 0;
    grille[mechant.x][mechant.y] = 0;
}


void update_position_grille(position mechant, position perso)
{
    grille[perso.x][perso.y] = 1;
    grille[mechant.x][mechant.y] = 2;
}

void init_game(position mechant, position perso)
{
    #ifndef DEBUG   
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());  // l'initialisation de la SDL a échoué 
        exit(EXIT_FAILURE);
    }

    
    SDL_GetCurrentDisplayMode(0, &user);
    largeur = user.w/2;
    hauteur = user.h/2;

    window_main = SDL_CreateWindow("Main",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, largeur, hauteur, SDL_WINDOW_SHOWN |SDL_WINDOW_RESIZABLE); 

        
    if (!window_main) {
        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());                
        SDL_Quit();      
        exit(EXIT_FAILURE);
    }
    
    
    renderer = SDL_CreateRenderer(window_main, -1, SDL_RENDERER_ACCELERATED );
    if (renderer == 0) fprintf(stderr, "Erreur de creation d'un renderer : %s\n", SDL_GetError()); 

    #else
        update_position_grille(mechant, perso);
    #endif 
}


int main() 
{
    
        //DECLARATION DES VARIABLES


        SDL_bool        event_utile = SDL_FALSE;

        SDL_Event       event;

        SDL_Rect nuages[3];
        
             
        reglage_image personnage_gauche = {0};
        reglage_image personnage_droit = {0};
        reglage_image nuage = {0};
        reglage_image nuage_defil = {0};
        reglage_image montagne = {0};
        reglage_image mechant_gauche = {0};
        reglage_image mechant_droit = {0};
        reglage_image arriere_plan = {0};
        position personnage_position = {0,0};
        position mechant_position = {1, 0};        

        int program_on = 1;
        int compteur = 0;
        int is_right = 1; //De quel côté est le personnage à la fin d'un mouvement
        int compteur_m = 0;
        int compteur_o = 0;
        int scroll_x = 200; //Départ de l'image des montagnes
        int scroll_x_n = 0; //Départ de l'image des montagnes
        int scroll_speed = 9; // vitesse montagne
        int scroll_speed_n = 3; // vitesse nuage
        int pas = 15; //Pas pour le méchant
        int is_jumping_collision = 0;
        int jump_height = 80;
        int jump_speed = 12;
        int jump_origin = 0;
        int speed = 20; //Vitesse pour le personnage
        int is_jumping = 0;

        float velocite = 0;
        float gravite = 2.5;
        
        #ifdef DEBUG
        int reponse;
        pas = 1;
        #endif
        
    
        //----------------------------------Initialisation de la SDL-------------------------------------------//
    
        init_game(mechant_position, personnage_position);

        #ifndef DEBUG       
    
        if ((window_main) && (renderer)) {

            SDL_GetWindowSize(window_main, &largeur, &hauteur); 

            //CHARGEMENTDES IMAGES

            loadPicture("nuage.png", &nuage.source, &nuage.image);
            loadPicture("mechant_right.png", &mechant_droit.source, &mechant_droit.image);
            loadPicture("mechant_left.png", &mechant_gauche.source, &mechant_gauche.image);
            loadPicture("montagne.png", &montagne.source, &montagne.image);
            loadPicture("back.jpg", &arriere_plan.source, &arriere_plan.image);
            loadPicture("right.png", &personnage_droit.source, &personnage_droit.image);
            loadPicture("left.png", &personnage_gauche.source, &personnage_gauche.image);
            loadPicture("nuages_inf.png", &nuage_defil.source, &nuage_defil.image);
                   

            //Background
            arriere_plan.offset_x = arriere_plan.source.w;  
            arriere_plan.offset_y = arriere_plan.source.h;   
            
            arriere_plan.source.x = 0;
            arriere_plan.source.y = 0;
                
            arriere_plan.destination.w = largeur;             
            arriere_plan.destination.h = hauteur;       
            arriere_plan.destination.y = 0; 
            arriere_plan.destination.x = 0; 

            //Montagnes

            montagne.offset_x = montagne.source.w;   // La largeur d'une vignette de l'image, marche car la planche est bien réglée
            montagne.offset_y = montagne.source.h;           // La hauteur d'une vignette de l'image, marche car la planche est bien réglée
                
            montagne.source.x = 0;
            montagne.source.y = 0;

            montagne.state.x = montagne.offset_x;                          // La première vignette est en début de ligne
            montagne.state.y = montagne.offset_y;                            // On s'intéresse à la 4ème ligne, le bonhomme qui court
            montagne.state.w = largeur/2;                    // Largeur de la vignette
            montagne.state.h = montagne.offset_y;                    // Hauteur de la vignette
        
            //Paramètre du sprite
            montagne.destination.w = largeur;                      // Largeur du sprite à l'écran
            montagne.destination.h = 7*hauteur / 10;                  // Hauteur du sprite à l'écran
            montagne.destination.y = hauteur/ 7;     //Y  de l'endroit où se déroule le sprite            
            montagne.destination.x = 0;

            //Nuage infini

            nuage_defil.offset_x = nuage_defil.source.w;   
            nuage_defil.offset_y = nuage_defil.source.h;           
                
            nuage_defil.state.x = nuage_defil.offset_x;                          
            nuage_defil.state.y = nuage_defil.offset_y;                            
            nuage_defil.state.w = largeur/4;                
            nuage_defil.state.h = nuage_defil.offset_y;                 
                    
            nuage_defil.destination.w = largeur;                      
            nuage_defil.destination.h = hauteur / 3;                 
            nuage_defil.destination.y = hauteur / 3;                
            nuage_defil.destination.x = 0;

            //Nuage
    

            for(int i = 0; i < 3; i++) {
                nuages[i].x = i * largeur / 2; 
                nuages[i].y = hauteur / 6; 
                nuages[i].w = nuage.source.w;
                nuages[i].h = nuage.source.h;
            }
                
            nuage.offset_x = nuage.source.w;
            nuage.offset_y = nuage.source.h / 13;          
                
            nuage.destination.w = nuage.offset_x;             
            nuage.destination.h = hauteur / 5;       
            nuage.destination.y = hauteur / 4;                     


            //Personnage 
                   
            personnage_droit.offset_x = personnage_droit.source.w / 9;  
            personnage_droit.offset_y = personnage_droit.source.h;           
                      
            personnage_droit.state.x = 0 ;                          
            personnage_droit.state.y = 0;                           
            personnage_droit.state.w = personnage_droit.offset_x;                    
            personnage_droit.state.h = personnage_droit.offset_y;                   
        
            personnage_droit.destination.w = personnage_droit.offset_x;                    
            personnage_droit.destination.h = hauteur / 5;                  
            personnage_droit.destination.y = hauteur / 1.55;     
             
            
    
            //Méchant
            mechant_droit.offset_x = mechant_droit.source.w / 9;
            mechant_droit.offset_y = mechant_droit.source.h;          
                
            mechant_droit.state.x = 0 ;                          
            mechant_droit.state.y = 0;                            
            mechant_droit.state.w = mechant_droit.offset_x;                   
            mechant_droit.state.h = mechant_droit.offset_y;    
        
            mechant_droit.destination.w = mechant_droit.offset_x/2;       
            mechant_droit.destination.h = personnage_droit.destination.h / 3;   
            mechant_droit.destination.y = hauteur/1.3;
            mechant_droit.destination.x = largeur/10; //On divisier l'écran en 10 cases, il commence sur la deuxième case
        }
            #endif

        
            //---------------------------------Boucle du programme--------------------------------------------------//

                  
            while(program_on) {

                
                #ifdef DEBUG 
                affiche_grille();
                update_ancienne_pos_grille(mechant_position, personnage_position);
                personnage_position.y = 0;
                #endif
                #ifndef DEBUG
                event_utile = SDL_FALSE;
                SDL_RenderClear(renderer);
                SDL_RenderCopy(renderer, arriere_plan.image, &arriere_plan.source, &arriere_plan.destination); //Background

            

                //-----------------------------Mouvement du Méchant----------------------------------------------------//


                //Personnages

                reglage_image * personnage_actuel = is_right ? &personnage_droit : &personnage_gauche;
                mechant_gauche.destination = mechant_droit.destination;
                mechant_gauche.state = mechant_droit.state;
                personnage_gauche.destination = personnage_droit.destination;
                personnage_gauche.state = personnage_droit.state;

                //Méchant
                mechant_droit.destination.x += pas;
                if (mechant_droit.destination.x + mechant_droit.destination.w >= largeur || mechant_droit.destination.x <= 0)  pas = -pas; 
                
                mechant_droit.state.x += mechant_droit.offset_x;
                mechant_droit.state.x %= mechant_droit.source.w;
                
                

                // SCROLLING des montagnes
                SDL_Rect src1 = {scroll_x, 0, largeur, montagne.source.h}; //On déclare ici pour pouvoir initialiser toute la structure d'un coup
                SDL_Rect dst1 = {0, montagne.destination.y, largeur, montagne.destination.h};

                //SCROLLING CONTINU nuage
                SDL_Rect src3 = {scroll_x_n, 0, largeur, nuage_defil.source.h}; 
                SDL_Rect dst3 = {0, nuage_defil.destination.y, largeur, nuage_defil.destination.h};

                scroll_x_n += scroll_speed_n;
                if (scroll_x_n > nuage_defil.source.w /2) scroll_x_n = 0;


                //Renderer
                SDL_RenderCopy(renderer, nuage_defil.image, &src3, &dst3);
                SDL_RenderCopy(renderer, montagne.image, &src1, &dst1);

                //Nuage
                for(int i = 0; i < 3; i++) {
                    if(nuages[i].x < -nuages[i].w) nuages[i].x = largeur;     
                    nuages[i].x -= 10; 
                    // affichage
                    SDL_RenderCopy(renderer, nuage.image, NULL, &nuages[i]);
                }
                

                if(pas > 0) SDL_RenderCopy(renderer, mechant_droit.image, &mechant_droit.state, &mechant_droit.destination); //On se sert du pas pour savoir de quel côté est le personnage
                else SDL_RenderCopy(renderer, mechant_gauche.image, &mechant_gauche.state, &mechant_gauche.destination);

                SDL_RenderCopy(renderer, personnage_actuel->image, &personnage_actuel->state, &personnage_actuel->destination);
                #endif

                affiche_vie();


                if(!vie) program_on = 0; //Si on a plus de vie, on a perdu

                #ifndef DEBUG
                if (!is_jumping_collision && collision(personnage_position, mechant_position)) {
                    is_jumping_collision = 1;
                    vie--;
                    #ifndef DEBUG
                    if(!is_jumping) jump_origin = personnage_droit.destination.y; //Si on est en train de sauter, cela fausse tout
                    #endif
                }
                #endif

                update_position_mechant(mechant_droit, mechant_gauche, &mechant_position, &pas);
               #ifdef DEBUG
                //Gestion de la position du méchant dans la grille
                
                printf("Voulez-vous sauter ?\n\t 1 : non\n\t 2 : oui\n\t 0 : quitter\nchoix : ");
                scanf("%d", &reponse);
                if(reponse == 2) personnage_position.y = 1;
                if(!reponse) program_on = 0;
                update_position_grille(mechant_position, personnage_position);
                if(collision(personnage_position, mechant_position)) {
                    vie--;
                }
                #endif

                 //--------------Fin boucle mode texte-------------------//



                #ifndef DEBUG
                //Montée du saut quand on est touché
                if (is_jumping_collision == 1) {
                    personnage_droit.destination.y -= jump_speed;
                    if (personnage_droit.destination.y <= jump_origin - jump_height) { //On s'arrête quand on arrive à la hauteur d'un saut
                        is_jumping_collision = -1;
                    }

                    //Redescente du saut
                } else if (is_jumping_collision == -1) {
                    personnage_droit.destination.y += jump_speed;
                    if (personnage_droit.destination.y >= jump_origin) {
                        personnage_droit.destination.y = jump_origin;
                        is_jumping_collision = 0;
                    }
                } 

                //saut
                if (is_jumping ==  1 && !is_jumping_collision) {
                    personnage_droit.destination.y -= jump_speed;
                    if (personnage_droit.destination.y <= jump_origin - jump_height/2) { //On s'arrête quand on arrive à la hauteur d'un saut
                        is_jumping = -1;
                    }
                } else if (is_jumping == -1 && !is_jumping_collision) {
                    velocite += gravite;  // accélère vers le bas
                    personnage_droit.destination.y += velocite;
                    if (personnage_droit.destination.y >= jump_origin) {
                        personnage_droit.destination.y = jump_origin;
                        is_jumping = 0;
                        personnage_position.y = 0;
                        velocite = 0;
                    }                    
                }
                
                
                const Uint8* keystates = SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier

                //On appuie sur la touche échape pour quitter
                if (keystates[SDL_SCANCODE_ESCAPE]) program_on = 0;

                // Déplacement vers la droite
                if (keystates[SDL_SCANCODE_RIGHT] && !is_jumping_collision) { //On ne peut pas se déplacer si on a été touché
                    if(personnage_droit.destination.x + speed +  personnage_droit.offset_x < largeur) {
                       // destination.x += speed;
                       personnage_droit.state.x += personnage_droit.offset_x;
                       personnage_droit.state.x %= personnage_droit.source.w;

                        // Scroll des montagnes
                        scroll_x += scroll_speed;
                        if (scroll_x >= montagne.source.w / 2) scroll_x = 0;

                        scroll_x_n += scroll_speed_n;
                        if (scroll_x_n > nuage_defil.source.w /2) scroll_x_n = 0;


                        for(int i = 0; i < 3; i++) {
                            if(nuages[i].x < -nuages[i].w) nuages[i].x = largeur;     
                            nuages[i].x -= 5; 
                            // affichage
                            SDL_RenderCopy(renderer, nuage.image, NULL, &nuages[i]);
                        }

                        //Impression de réalisme : on se rapproche du personnage donc cela va plus vite que si il allait simplement vers nous
                        if(pas < 0) {
                            mechant_droit.destination.x += (pas/2);
                        }
                    }

                    is_right = 1;
                }

                // Déplacement vers la gauche
                if (keystates[SDL_SCANCODE_LEFT] && !is_jumping_collision) {
                    if(personnage_droit.destination.x - speed > 0) {
                        personnage_droit.destination.x -= speed;
                        personnage_droit.state.x += personnage_droit.offset_x;
                        personnage_droit.state.x %= personnage_droit.source.w;

                        // Scroll des montagnes
                        scroll_x -= scroll_speed;
                        if (scroll_x < 0) scroll_x = montagne.source.w / 2 - scroll_speed;
                    }

                    is_right = 0;
                }

                //Saut
                if (keystates[SDL_SCANCODE_SPACE] && !is_jumping_collision && !is_jumping) {
                    is_jumping = 1;
                    jump_origin = personnage_droit.destination.y;
                    personnage_position.y = 1;
                    velocite = -jump_speed;
                }

                
                while(!event_utile && SDL_PollEvent(&event)) {
    
    
                    switch(event.type) {
                        case SDL_MOUSEBUTTONDOWN:
                        default :
                            break;
                        
                            
                        case SDL_QUIT : 
                            program_on = 0;
                            event_utile = SDL_TRUE;
                            break;

                    }
                }
                    SDL_RenderPresent(renderer);         // Affichage
                    SDL_Delay(40);                       // Pause en ms
                #endif
            }


        
    
    
        
    //Libération des composantes SDL
        
    #ifndef DEBUG
    SDL_DestroyTexture(personnage_gauche.image);
    SDL_DestroyTexture(personnage_droit.image);
    SDL_DestroyTexture(nuage.image);
    SDL_DestroyTexture(nuage_defil.image);
    SDL_DestroyTexture(montagne.image);
    SDL_DestroyTexture(mechant_gauche.image);
    SDL_DestroyTexture(mechant_droit.image);
    SDL_DestroyTexture(arriere_plan.image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_main);
    IMG_Quit();
    SDL_Quit();
    #endif

    return 0;
}