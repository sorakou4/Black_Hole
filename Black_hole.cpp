// g++ Screen-view.cpp -lSDL3 -mwindows -o "Black Hole"

#include <SDL3/SDL.h>
#include <iostream>
#include <vector>
#include <cmath>

// Dessine un cercle plein à la position (cx, cy) avec le rayon r
void Circle(SDL_Renderer* renderer, int cx, int cy, int r) {
    
    // On parcourt une grille carrée de r*2 x r*2
    for (int w = 0; w < r * 2; w++) {
        for (int h = 0; h < r * 2; h++) {

            int dx = r - w; // distance horizontale par rapport au centre
            int dy = r - h; // distance verticale par rapport au centre
            
            // Pythagore : si le point est dans le cercle, on le dessine
            if ((dx*dx + dy*dy) <= (r * r)) {
                SDL_RenderPoint(renderer, cx + dx, cy + dy);
            }
        }
    }
}

// Représentation d'un trou noir
struct TrouNoir {
    float cx, cy; // position du centre
    float schwarzschild; // rayon visuel
    float rayonGravite; // rayon de non retour
    float gravite; // force gravitationnelle
};

// Représentation d'un rayon de lumière
struct Rayonl {
    float x, y; // position actuelle
    float vx, vy; // vitesse (direction)
    bool vivant; // false = avalé par le trou noir
    bool traineeActive;
    bool enOrbite; // true = en orbite devient jaune
    std::vector<SDL_FPoint> historique; // stocke les anciennes positions
};

// argc = nombre d'arguments, argv = leurs valeurs
int main(int argc, char* argv[]) {

    // Démarrage SDL en mode vidéo
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Erreur : " << SDL_GetError() << std::endl;
        return 1;
    }

    // Création de la fenêtre et du "pinceau" (ce qui permet de dessiner dedans)
    SDL_Window* window = SDL_CreateWindow("Black Hole", 800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Création des trous noirs
    std::vector<TrouNoir> trousNoirs = {
    //  {cx , cy ,rayon_visu, rayon_nonRetour, gravité}
        {400, 300, 40.0f, 20.0f, 20.0f * 20.0f * 2.0f}
    };

    // Création des rayons de lumière depuis la gauche
    int nbRayons = 100;
    float hauteurFenetre = 600.0f;
    float espacement = hauteurFenetre / nbRayons;

    // Rayon de lumière
    std::vector<Rayonl> rayons;
    for (int i = 0; i < nbRayons; i++) {
        Rayonl r;
        r.x = 0;
        r.y = espacement * i + espacement / 2;
        r.vx = 1.5f;
        r.vy = 0.0f;
        r.vivant = true;
        r.traineeActive = true;
        r.enOrbite = false;
        rayons.push_back(r);
    }

    // Rayon en orbite dès le départ
    TrouNoir& tn = trousNoirs[0];
    float distOrbite = 80.0f;
    float vOrbit = std::sqrt(tn.gravite / distOrbite); // vitesse orbitale exacte

    Rayonl orbiteur1;
    orbiteur1.x = tn.cx; 
    orbiteur1.y = tn.cy - distOrbite; // directement au-dessus du trou noir
    orbiteur1.vx = vOrbit; // vitesse perpendiculaire = orbite stable
    orbiteur1.vy = 0.0f;
    orbiteur1.vivant = true;
    orbiteur1.traineeActive = true;
    orbiteur1.enOrbite = true;
    rayons.push_back(orbiteur1);

    /*
    Rayonl orbiteur2;
    orbiteur2.x = tn.cx; 
    orbiteur2.y = tn.cy + distOrbite; // directement en dessous du trou noir
    orbiteur2.vx = - vOrbit; // vitesse négative perpendiculaire = orbite stable
    orbiteur2.vy = 0.0f;
    orbiteur2.vivant = true;
    orbiteur2.traineeActive = true;
    orbiteur2.enOrbite = true;
    rayons.push_back(orbiteur2);
    */

    /*
    Boucle principale : tourne tant que la fenêtre est ouverte
    on vérifie les événements (clavier, souris, fermeture...) et
    si l'utilisateur clique sur la croix ou appuie sur Échap, on arrête
    */
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN)
                if (event.key.key == SDLK_ESCAPE) running = false;
        }

        // Choix de la couleur et de l'affichage du fond
        SDL_SetRenderDrawColor(renderer, 0, 0, 30, 255);
        SDL_RenderClear(renderer); // efface l'écran avec la couleur définie par SDL_SetRenderDrawColor

        // Mise à jour et dessin des rayons
        for (auto& r : rayons) {

            // Si la traînée est vide et le rayon est mort, on réinitialise
            if (!r.traineeActive && r.historique.empty()) {
                int i = &r - &rayons[0];
                r.x = 0;
                r.y = espacement * i + espacement / 2;
                r.vx = 1.5f;
                r.vy = 0.0f;
                r.vivant = true;
                r.traineeActive = true;
                r.enOrbite = false;
                continue;
            }

            // Mouvement uniquement si le rayon est vivant
            if (r.vivant) {

                // Si le rayon sort de l'écran, il meurt
                if (r.x > 800 || r.y < 0 || r.y > 600) {
                    r.vivant = false;
                    r.traineeActive = false;
                } else {

                    // On applique la gravité de chaque trou noir
                    bool avale = false;
                    for (auto& tn : trousNoirs) {
                        float dx = tn.cx - r.x;
                        float dy = tn.cy - r.y;
                        float dist = std::sqrt(dx*dx + dy*dy);

                        // Point de non retour = le rayon est avalé
                        if (dist < tn.rayonGravite) {
                            r.vivant = false;
                            r.traineeActive = false;
                            avale = true;
                            break;
                        }

                        // Détection d'orbite
                        float distOrbite = 80.0f;
                        float toleranceOrbite = 5.0f;
                        if (dist > distOrbite - toleranceOrbite && dist < distOrbite + toleranceOrbite) {
                            r.enOrbite = true;
                        }

                        // Force gravitationnelle = plus on est proche plus c'est fort
                        float force = tn.gravite / (dist * dist);
                        r.vx += force * (dx / dist);
                        r.vy += force * (dy / dist);
                    }

                    if (!avale) {
                        // On déplace le rayon après avoir appliqué toutes les forces
                        r.x += r.vx;
                        r.y += r.vy;
                        r.historique.push_back({r.x, r.y});

                        if (r.historique.size() > 100)
                            r.historique.erase(r.historique.begin());
                    }
                }
            } else {
                // Rayon mort = on efface la traînée progressivement
                if (!r.historique.empty())
                    r.historique.erase(r.historique.begin()); // supprime le plus vieux point
            }

            // Dessin de la traînée
            for (int i = 1; i < (int)r.historique.size(); i++) {
                int alpha = (i * 255) / r.historique.size();
                Uint8 bleu = r.enOrbite ? 0 : 255; // jaune si en orbite, blanc sinon
                SDL_SetRenderDrawColor(renderer, 255, 255, bleu, alpha);
                SDL_RenderLine(renderer,
                    r.historique[i-1].x, r.historique[i-1].y,
                    r.historique[i].x, r.historique[i].y
                );
            }
        }

        // Dessin de tous les trous noirs
        for (auto& tn : trousNoirs) {
            SDL_SetRenderDrawColor(renderer, 121, 28, 248, 255);
            Circle(renderer, tn.cx, tn.cy, tn.schwarzschild);
        }

        SDL_RenderPresent(renderer); // affiche le résultat à l'écran
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}