#include "eco.hpp"


int main(){
    srand(time(nullptr));

    system("clear");

    int init_moutons;
    int init_loups;
    int param_valide = 0;

    while (param_valide == 0){
        try{
            std::cout << "\x1b[36;1mNombre de moutons initial : \x1b[0m";
            std::cin >> init_moutons;
            std::cout << "\x1b[36;1mNombre de loups initial : \x1b[0m";
            std::cin >> init_loups;

            verif(init_moutons,init_loups);
            param_valide = 1;
        }
        catch (int e){
            if (e == 1){
                std::cout << "\x1b[31;1mLe nombre d'animaux doit être inférieur aux nombre de cases total du plateau. Réeesayez.\x1b[0m" << std::endl << std::endl;
            }
        }

    }

    Case* p = new Case[N*M];
    init(p, init_moutons, init_loups);

    //system("clear");
    affiche(p);
    sleep(2);

    while ((Loup::nb != 0 || Mouton::nb != 0)){
        a_simulation_step(p);
        tours++;
        system("clear");
        affiche(p);
        sleep(2);
    }


    for (int i=0; i<N*M; i++){
        if (p[i].est_vide() == 0){
            delete p[i].get_animal();
        }
    }
    delete[] p;
    return 0;
}