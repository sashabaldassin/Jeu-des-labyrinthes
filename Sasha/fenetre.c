/**
 * Sasha BALDASSIN
 * Rendu du travail Manipulation de fenêtres graphiques. 
 * Début du travail : 16/06/25
 */


 #include <SDL2/SDL.h>
 #include <SDL2/SDL_ttf.h>
 #include <stdio.h>

//Déclaration des variables globales
SDL_Window *window_main = NULL;
SDL_Renderer * renderer = NULL; 


 void dessinerFenetre(int width, int height, SDL_Rect r_aug, SDL_Rect r_dim, SDL_Rect r_new, SDL_Rect r_dep)
 {

    TTF_Font *font = NULL;
    SDL_Surface * surf;
    SDL_Texture * texttext;
    SDL_Color blanc = {255, 255, 255, 0};

    int iW, iH;


    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_RenderFillRect(renderer, &r_aug);
    SDL_RenderFillRect(renderer, &r_dim);
    SDL_RenderFillRect(renderer, &r_new);
    SDL_RenderFillRect(renderer, &r_dep);

    
    if (TTF_Init() != 0) fprintf(stderr, "Erreur d'initialisation TTF : %s\n", TTF_GetError());

    font = TTF_OpenFont("police1.ttf", 35);
    if(!font) fprintf(stderr, "Erreur d'ouverture de la police : %s\n", TTF_GetError());
    


    surf = TTF_RenderText_Blended(font, "Augmenter ou 'p'", blanc);
    texttext = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(texttext, NULL, NULL, &iW, &iH);
    SDL_RenderCopy(renderer, texttext, NULL, &r_aug);

    surf = TTF_RenderText_Blended(font, "Diminuer ou 'l'", blanc);
    texttext = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(texttext, NULL, NULL, &iW, &iH);
    SDL_RenderCopy(renderer, texttext, NULL, &r_dim);

    surf = TTF_RenderText_Blended(font, "Nouvelle fenetre ou 'n' ", blanc);
    texttext = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(texttext, NULL, NULL, &iW, &iH);
    SDL_RenderCopy(renderer, texttext, NULL, &r_new);

    surf = TTF_RenderText_Blended(font, "Appuyez sur les fleches directionnelles pour deplacer la fenetre", blanc);
    texttext = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(texttext, NULL, NULL, &iW, &iH);
    SDL_RenderCopy(renderer, texttext, NULL, &r_dep);

    SDL_RenderPresent(renderer);
    TTF_CloseFont(font);
}

void update_pos(int largeur, int hauteur, SDL_Rect *r_aug, SDL_Rect *r_dim, SDL_Rect *r_new, SDL_Rect *r_dep)
{
    r_aug->x = 1;
    r_aug->y = hauteur/3;
    r_aug->w = largeur/4;
    r_aug->h = hauteur/8;

    r_dim->x = largeur/2.7;
    r_dim->y = hauteur/3;
    r_dim->w = largeur/4;
    r_dim->h = hauteur/8;
 
    r_new->x = largeur/1.4;
    r_new->y = hauteur/3;
    r_new->w = largeur/4;
    r_new->h = hauteur/8;

    r_dep->x = 0;
    r_dep->y = hauteur/1.5;
    r_dep->w = largeur;
    r_dep->h = hauteur/10;
}

int main()
{

    //DECLARATION DES VARIABLES

    SDL_bool program_on = SDL_TRUE;
    SDL_bool event_utile = SDL_FALSE;
    SDL_Event event;
    SDL_DisplayMode user;
    SDL_Window * fenetres_secondaires[10];

    SDL_Rect r_aug; //Position du texte pour augmenter la taille de la fenêtre
    SDL_Rect r_dim; //Position pour diminuer la taille de la fenêtre
    SDL_Rect r_new; //Position pour créer une nouvelle fenêtre
    SDL_Rect r_dep; //Position pour l'indication pour déplacer la fenêtre

    int compteur = 0;
    int largeur = 0; //Pour la fenêtre principale
    int hauteur = 0;
    int width = 0; //Pour les fenêtres secondaires
    int height = 0;
    

    //INITIALISATION SDL


    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());  // l'initialisation de la SDL a échoué 
        exit(EXIT_FAILURE);
    }

    SDL_GetCurrentDisplayMode(0, &user);
    largeur = user.w/4;
    hauteur = user.h/4;

    window_main = SDL_CreateWindow("Main",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, largeur, hauteur, SDL_WINDOW_SHOWN |SDL_WINDOW_RESIZABLE); 

        
    if (!window_main) {
        SDL_Log("Error : SDL window 1 creation - %s\n", SDL_GetError());                
        SDL_Quit();      
        exit(EXIT_FAILURE);
    }

    if (TTF_Init() != 0)
    {
        fprintf(stderr, "Erreur d'initialisation de SDL_ttf : %s\n", TTF_GetError());
        return;
    };

    
    renderer = SDL_CreateRenderer(window_main, -1, SDL_RENDERER_ACCELERATED ); /* | SDL_RENDERER_PRESENTVSYNC */
    if (renderer == 0) fprintf(stderr, "Erreur de creation d'un renderer : %s\n", SDL_GetError());
    
    //REMPLISSAGE DE LA FENETRE

    if ((window_main) && (renderer)) {

        update_pos(largeur, hauteur, &r_aug, &r_dim, &r_new, &r_dep);
        dessinerFenetre(largeur, hauteur, r_aug, r_dim, r_new, r_dep);
        

        //BOUCLE PRINCIPALE
        
        while(program_on) {
            event_utile = SDL_FALSE;
            int x,y,w,h;
            SDL_GetWindowPosition(window_main, &x, &y);
            SDL_GetWindowSize(window_main, &w, &h);

            const Uint8* keystates = SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier

            //Déplacement vers la gauche
            if (keystates[SDL_SCANCODE_LEFT]) {  
                if((x - user.w/32) >= 0) {
                    SDL_SetWindowPosition(window_main, x - user.w/32, y);
                } else {
                    SDL_SetWindowPosition(window_main, 0, y);
                }

            //Déplacement vers la droite
            } else if (keystates[SDL_SCANCODE_RIGHT]) {
                if((x + user.w/32) <= user.w) {
                    SDL_SetWindowPosition(window_main, x + user.w/32, y);
                } else {
                    SDL_SetWindowPosition(window_main, user.w - w, y);
                }

            //Déplacement vers le haut
            } else if (keystates[SDL_SCANCODE_UP]) {
                if((y + user.h/32) <= user.h) {
                    SDL_SetWindowPosition(window_main, x, y - user.h/32);
                } else {
                    SDL_SetWindowPosition(window_main, x, 0);
                }

            //Déplacement vers le bas
            } else if (keystates[SDL_SCANCODE_DOWN]) {
                if((x + user.w/32) <= user.w) {
                    SDL_SetWindowPosition(window_main, x, y + user.h/32);
                } else {
                    SDL_SetWindowPosition(window_main, x, user.h - h);
                }

            //On appuie sur la touche échape pour quitter
            } else if (keystates[SDL_SCANCODE_ESCAPE]) {
                program_on = SDL_FALSE;

            //On appuie sur la touche p pour augmenter la taille de la fenêtre
            } else if (keystates[SDL_SCANCODE_P]) {
                if(user.w > (w + largeur/10) && user.h > (h + hauteur/10)) {
                    largeur = w + largeur/10;
                    hauteur = h + hauteur/10;
                }
                SDL_SetWindowSize(window_main, largeur, hauteur);
                update_pos(largeur, hauteur, &r_aug, &r_dim, &r_new, &r_dep);
                dessinerFenetre(largeur, hauteur, r_aug, r_dim, r_new, r_dep);

            //On appuie sur la touche l pour diminuer la taille de la fenêtre
            } else if (keystates[SDL_SCANCODE_L]) {
                if((w - largeur/10) > 0 && (h - hauteur/10) > 0) {
                    largeur = w - largeur/10;
                    hauteur = h - hauteur/10;
                }
                SDL_SetWindowSize(window_main, largeur, hauteur);
                update_pos(largeur, hauteur, &r_aug, &r_dim, &r_new, &r_dep);
                dessinerFenetre(largeur, hauteur, r_aug, r_dim, r_new, r_dep);

            //On appuie sur la touche n pour créer une nouvelle fenêtre
            } else if (keystates[SDL_SCANCODE_N]) {
                if(compteur < 10) {
                    width = user.w/4;
                    height = user.h/4;
                    fenetres_secondaires[compteur] = SDL_CreateWindow("Not main", 0, 0, width, height, SDL_WINDOW_RESIZABLE);
                    compteur++;
                }
            }
            

            while(!event_utile && SDL_PollEvent(&event)) {


                switch(event.type) {
                    case SDL_MOUSEBUTTONDOWN:
                    //Agrandir la fenêtre
                    if(event.button.x >= r_aug.x && event.button.x < (r_aug.x + r_aug.w) && event.button.y > r_aug.y && event.button.y < (r_aug.y + r_aug.h)) {
                        if(user.w > (w + largeur/10) && user.h > (h + hauteur/10)) {
                            largeur = w + largeur/10;
                            hauteur = h + hauteur/10;
                        }
                        SDL_SetWindowSize(window_main, largeur, hauteur);
                        update_pos(largeur, hauteur, &r_aug, &r_dim, &r_new, &r_dep);
                        dessinerFenetre(largeur, hauteur, r_aug, r_dim, r_new, r_dep);
                        event_utile = SDL_TRUE;
                        break;

                    //Rétrécir la fenêtre
                    } else if (event.button.x >= r_dim.x && event.button.x < (r_dim.x + r_dim.w) && event.button.y > r_dim.y && event.button.y < (r_dim.y + r_dim.h)) {
                        if((w - largeur/10) > 0 && (h - hauteur/10) > 0) {
                            largeur = w - largeur/10;
                            hauteur = h - hauteur/10;
                        }
                        SDL_SetWindowSize(window_main, largeur, hauteur);
                        dessinerFenetre(largeur, hauteur, r_aug, r_dim, r_new, r_dep);
                        update_pos(largeur, hauteur, &r_aug, &r_dim, &r_new, &r_dep);
                        event_utile = SDL_TRUE;
                        break;

                    //Créer une nouvelle fenêtre
                    } else if (event.button.x >= r_new.x && event.button.x < (r_new.x + r_new.w) && event.button.y > r_new.y && event.button.y < (r_new.y + r_new.h) && compteur < 10) {
                        int width = user.w/4;
                        int height = user.h/4;
                        fenetres_secondaires[compteur] = SDL_CreateWindow("Not main", 0, 0, width, height, SDL_WINDOW_RESIZABLE);
                        compteur++;
                        event_utile = SDL_TRUE;
                        break;
                    }
                    else {
                        break;
                    }
                        
                    case SDL_QUIT : 
                        program_on = SDL_FALSE;
                        event_utile = SDL_TRUE;
                        break;
                    default :
                        break;
                }
            }
            SDL_Delay(20);
        }

    }
    
    //Libération des composantes SDL
    
    for(int i = 0; i < 10; i++) SDL_DestroyWindow(fenetres_secondaires[i]);
    SDL_DestroyWindow(window_main);
    TTF_Quit();   
    SDL_Quit();

    return 0;
}