/**
 * Sasha BALDASSIN
 * Rendu du travail manipulation de figures géométriques simples. 
 * Début du travail : 16/06/25
 */

 #include <SDL2/SDL.h>
 #include <SDL2/SDL_ttf.h>
 #include <stdio.h>
 #include <math.h>

//Déclaration des variables globales
SDL_Window *window_main = NULL;
SDL_Renderer * renderer = NULL; 




int main()
{

    //DECLARATION DES VARIABLES 


    SDL_bool program_on = SDL_TRUE, event_utile = SDL_FALSE;
    SDL_Event event;
    SDL_DisplayMode user;
    SDL_Color blanc = {255, 255, 255, 255};
    SDL_Rect rect1, rect2, rect3;
    SDL_Surface* surf;
    SDL_Texture* text1 = NULL;
    SDL_Texture* text2 = NULL;
    SDL_Texture* text3 = NULL;

    SDL_Rect rectangle;
    SDL_Rect rectangle2;   
    SDL_Rect point;
    SDL_Rect rect;

    TTF_Font *font;

    int taille = 10;
    float teta = 0; //Angle pour faire les mouvements de cercle
    int compteur = 0; //Ne pas incrémenter le pas de l'abcisse à chaque tour de boucle
    int pas_x_1 = 1; //pas de déplacement de l'animation pour l'abcisse 
    int pas_y_1 = 1; //pas de déplacement de l'animation pour l'ordonnée
    int pas_x_2 = -1; 
    int pas_y_2 = -1; 
    int flag_y = 0; //Gérer l'incrémentation du pas de l'ordonnée en fonction de l'intéraction utilisateur
    int largeur = 0; //Taille de la fenêtre
    int hauteur = 0;
    int iW, iH;
    int centre_g = 400;
    int centre_d = 500;
    int compteur_bleu = 0;
    
    //INITILISATION DE LA SDL

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Error : SDL initialisation - %s\n", SDL_GetError());  // l'initialisation de la SDL a échoué 
        exit(EXIT_FAILURE);
    }

    SDL_GetCurrentDisplayMode(0, &user);
    largeur = user.w;
    hauteur = user.h;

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

    
    renderer = SDL_CreateRenderer(window_main, -1, SDL_RENDERER_ACCELERATED ); 
    if (renderer == 0) {
        fprintf(stderr, "Erreur de creation d'un renderer : %s\n", SDL_GetError());
    }

    //TEXTE

    font = TTF_OpenFont("police1.ttf", 35);

    if(!font) fprintf(stderr, "Erreur d'ouverture de la police : %s\n", TTF_GetError());
    
    
    // Texte 1
    surf = TTF_RenderText_Blended(font, "Appuyez sur les fleches directionnelles pour deplacer le carre rouge et vert", blanc);
    text1 = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(text1, NULL, NULL, &iW, &iH);
    SDL_FreeSurface(surf);
    rect1.x = 10;
    rect1.y = 0;
    rect1.w = iW;
    rect1.h = iH;

    // Texte 2
    surf = TTF_RenderText_Blended(font, "Appuyez sur 'q' et 'd' pour deplacer le cercle violet", blanc);
    text2 = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(text2, NULL, NULL, &iW, &iH);
    SDL_FreeSurface(surf);
    rect2.x = 10;
    rect2.y = 40;
    rect2.w = iW;
    rect2.h = iH;

    // Texte 3
    surf = TTF_RenderText_Blended(font, "Appuyez sur le 'z' et 's' pour deplacer le cercle turquoise", blanc);
    text3 = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_QueryTexture(text3, NULL, NULL, &iW, &iH);
    SDL_FreeSurface(surf);
    rect3.x = 10;
    rect3.y = 80;
    rect3.w = iW;
    rect3.h = iH;

    //CREATION DES COMPOSANTES DE LA FENETRE            
    
    rectangle.x = 0;                                             
    rectangle.y = 0;                                                 
    rectangle.w = hauteur/8;                                 
    rectangle.h = hauteur/8;
                                         
    rectangle2.x = largeur - hauteur/8;                                             
    rectangle2.y = 0;                                                 
    rectangle2.w = hauteur/8;                                 
    rectangle2.h = hauteur/8;

    rect.x = largeur / 12;
    rect.y = hauteur / 5;
    rect.w = largeur / 1.2;
    rect.h = hauteur / 1.5;

    srand(2); //Aléatoire pour la couleur du rectangle
    //Boucle principale du programme
    while(program_on) {
        event_utile = SDL_FALSE;

        //On efface tout ce qui se trouve sur le renderer
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);   
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, text1, NULL, &rect1);
        SDL_RenderCopy(renderer, text2, NULL, &rect2);
        SDL_RenderCopy(renderer, text3, NULL, &rect3);

        
        //Incrémentation du pas pour les rectangle
        if(compteur == 3) {
            rectangle.x += pas_x_1;   
            rectangle2.x += pas_x_2;
            compteur = -1;
        }

        //Proba pour pas choquer les yeux
        if(rand() % 10 == 2) SDL_SetRenderDrawColor(renderer, 0, 0, (compteur_bleu++) % 255, 255); //Couleur du rectangle
        else SDL_SetRenderDrawColor(renderer, 0, 0, compteur_bleu % 255, 255);

        if(!flag_y) rectangle.y += pas_y_1; 
        compteur ++;                                          
        rectangle2.y += pas_y_2;  

        SDL_RenderDrawRect(renderer, &rect);

        //Carré 1
        if(rectangle.x == 0) pas_x_1 = 1; //Le rectangle est tout à gauche
        if((rectangle.x + rectangle.h) == largeur) pas_x_1 = -1; //Le rectangle est tout à droite
        if(rectangle.y <= 0) pas_y_1 = 1;//Le rectangle est tout en haut          
        if((rectangle.y + rectangle.h) >= hauteur) pas_y_1 = -1; //Le rectangle est tout en bas


        //Carré 2
        if (rectangle2.x <= 0) pas_x_2 = 1;
        if ((rectangle2.x + rectangle2.w) >= largeur) pas_x_2 = -1;        
        if (rectangle2.y <= 0) pas_y_2 = 1;
        if ((rectangle2.y + rectangle2.h) >= hauteur) pas_y_2 = -1;
    

        //Incrémentation de l'angle
        teta += 0.02;
        if(teta == 2 * M_PI) teta = 0;
        
        //Affichage des points qui tournent au centre
        SDL_SetRenderDrawColor(renderer, 200, 0, 200, 255);
        SDL_RenderDrawPoint(renderer, largeur/2 + 100 * cos(teta), hauteur/2 + 100 * sin(teta));

        //Carré qui tourne sur le côté gauche
        point.x = (int)(centre_g + 100 * cos(teta)) - taille / 2;
        point.y = (int)(hauteur / 3 + 100 * sin(teta)) - taille / 2;
        point.w = taille;
        point.h = taille;

        SDL_RenderFillRect(renderer, &point);

        SDL_SetRenderDrawColor(renderer, 0, 200, 200, 255);

        //Carré qui tourne sur le côté droit
        point.x = (int)(largeur / 1.5 + 100 * cos(teta)) - taille / 2;
        point.y = (int)(centre_d + 100 * sin(teta)) - taille / 2;

        SDL_RenderFillRect(renderer, &point);

        SDL_SetRenderDrawColor(renderer, 200, 0, 200, 255);

        //On inverse la couleur si le carré 1 touche un bord horizontal
        if(pas_y_1 == 1) SDL_SetRenderDrawColor(renderer, 150, 0, 0, 255);  
        else SDL_SetRenderDrawColor(renderer, 0, 150, 0, 255);  
        SDL_RenderFillRect(renderer, &rectangle);

        //On inverse la couleur si le carré 2 touche un bord horizontal
        if(pas_y_2 == -1) SDL_SetRenderDrawColor(renderer, 0, 0, 150, 255);  
        else SDL_SetRenderDrawColor(renderer, 150, 150, 0, 255); 
         

        flag_y = 0; //créé en raison des problèmes d'intéraction car le pas de y est incrémenté en continu

        //INTERACTION UTILISATEUR
        const Uint8* keystates = SDL_GetKeyboardState(NULL); // Récupère l'état des touches du clavier

        //Déplacement vers la gauche
        if (keystates[SDL_SCANCODE_LEFT]) {  
            if((rectangle.x - 1) >= 0) {
                rectangle.x -= 1;
            } else {
                rectangle.x = largeur - rectangle.w;
            }

        //Déplacement vers la droite
        } if (keystates[SDL_SCANCODE_RIGHT]) {
            if((rectangle.x +rectangle.w + 1) <= largeur) {
                rectangle.x += 1;
            } else {
                rectangle.x = 0;
            }

        // Déplacement centre vers le bas
        } if (keystates[SDL_SCANCODE_S]) {
            if(centre_d + 100 + point.w/2 < hauteur) centre_d++;

        // Déplacement centre vers le haut
        } if (keystates[SDL_SCANCODE_W]) {
            if(centre_d - 100 - point.w/2 > 0) centre_d--;

        //Déplacement centre vers la gauche
        } if (keystates[SDL_SCANCODE_A]) {
            if(centre_g - 100 - point.w/2 > 0) centre_g--;

        //Déplacement centre vers la droite
        } if (keystates[SDL_SCANCODE_D]) {
            if(centre_g + 100 + point.w/2 < largeur) centre_g++;

        } if (keystates[SDL_SCANCODE_UP]) {
                if ((rectangle.y - 1) >= 0) {
                    rectangle.y -= 1;
                } else {
                    rectangle.y = hauteur - rectangle.h;
                }
                flag_y = 1;


        // Déplacement vers le bas
        } if (keystates[SDL_SCANCODE_DOWN]) {
                if ((rectangle.y + rectangle.h + 1) <= hauteur) {
                    rectangle.y += 1;
                } else {
                    rectangle.y = 0;
                }
                flag_y = 1;
            }

            SDL_RenderFillRect(renderer, &rectangle2);
        
            SDL_RenderPresent(renderer);
            while(!event_utile && SDL_PollEvent(&event)) {
                switch(event.type) {
                    case SDL_QUIT : 
                        program_on = SDL_FALSE;
                        event_utile = SDL_TRUE;
                        break;
                    default :
                        break;
                }
            }
    }

    SDL_DestroyTexture(text1);
    SDL_DestroyTexture(text2);
    SDL_DestroyTexture(text3);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window_main);
    SDL_Quit();

    return 0;
}