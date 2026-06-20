#include "eco.hpp"

int tours = 0;
int Mouton::nb = 0;
int Loup::nb = 0;


//classe animal

char Animal::get_name(){
    return ' ';
}

Animal::~Animal(){}

int Animal::get_age(){
    return age;
}

int Animal::get_faim(){
    return faim;
}

void Animal::set_age(int x){
    age = x;
}

void Animal::set_faim(int x){
    faim = x;
}

int Animal::get_sexe(){
    return -1;
}


//classe mouton

Mouton::Mouton(){
    sexe = rand() % 2;
    nb++;
}

Mouton::~Mouton(){
    nb--;
}

char Mouton::get_name(){
    return 'M';
}

int Mouton::get_sexe(){
    return sexe;
}


//classe loup

Loup::Loup(){
    sexe = rand() % 2;
    nb++;
}

Loup::~Loup(){
    nb--;
    std::cout << "un loup vient de mourrir" << std::endl;
}

char Loup::get_name(){
    return 'L';
}

int Loup::get_sexe(){
    return sexe;
}


//classe case

Case::Case() : contient_herbe{1}, contient_sel{0}, animal{nullptr}{}

int Case::est_vide(){
    return (animal == nullptr);
}

void Case::set_animal(Animal* a){
    animal = a;
}

Animal* Case::get_animal(){
    return animal;
}

int Case::has_sel(){
    return contient_sel;
}

int Case::has_herbe(){
    return contient_herbe;
}

void Case::set_herbe(int x){
    this->contient_herbe = x;
}

void Case::set_sel(int x){
    this->contient_sel = x;
}


//fonctions

void init(Case* plateau, int nb_moutons_init, int nb_loups_init){
    int nb_moutons = 0;
    int nb_loups = 0;
    while (nb_moutons < nb_moutons_init){
        int i = rand() % (N*M);
        if (plateau[i].est_vide()){
            plateau[i].set_animal(new Mouton());
            plateau[i].set_herbe(0);
            nb_moutons++;
        }
    }
    while (nb_loups < nb_loups_init){
        int i = rand() % (N*M);
        if (plateau[i].est_vide()){
            plateau[i].set_animal(new Loup());
            plateau[i].set_herbe(0);
            nb_loups++;
        }
    }
}


//documentation sur les couleurs : https://c-programs.quora.com/How-to-print-a-colored-output-in-C

void affiche(Case* plateau){
    std::cout << std::endl << "\x1b[44;1mTour : " << tours << "\x1b[0m  ";
    std::cout << "\x1b[31;1mLoups : " << Loup::nb << "\x1b[0m  ";
    std::cout << "\x1b[37;1mMoutons : " << Mouton::nb << "\x1b[0m" << std::endl;

    std::string separateur = "+";
    for (int i=0; i<M; i++){
        separateur += "---+";
    }
    std::cout << "\x1b[34;1m" << separateur << "\x1b[0m" << std::endl;

    for (int i=0; i<N*M; i++){
        if (i%M == 0){
            std::cout << "\x1b[34;1m" << "| " << "\x1b[0m";
        }
        Animal* a = plateau[i].get_animal();
        if (a != nullptr){
            if (a->get_name() == 'L'){
                std::cout << "\x1b[31;1mL\x1b[34;1m | \x1b[0m";
            }
            else{
                std::cout << "\x1b[37;1mM\x1b[34;1m | \x1b[0m";
            }
        }
        else{
            if (plateau[i].has_herbe()){
                std::cout << "\x1b[32mH\x1b[34;1m | \x1b[0m";
            }
            else if (plateau[i].has_sel()){
                std::cout << "\x1b[33mS\x1b[34;1m | \x1b[0m";
            }
            else{
                std::cout << "\x1b[34;1m  | \x1b[0m";
            }
        }
        if ((i+1)%M == 0){
            std::cout << "\n" << "\x1b[34;1m" << separateur << "\x1b[0m" << std::endl;
        }
    }
    std::cout << std::endl;
}

void a_simulation_step(Case* plateau){
    int voisins[][2] = {
        {0,0},
        {0,1},
        {0,-1},
        {1,0},
        {1,1},
        {1,-1},
        {-1,0},
        {-1,1},
        {-1,-1}
    };
    //initialise chaque animal played = false
    for (int i=0; i<N*M; i++){
        Animal* a = plateau[i].get_animal();
        if (a != nullptr){
            a->played = false;
        }
    }

    //parcourt chaque case
    for (int i=0; i<N*M; i++){
        Animal* a = plateau[i].get_animal();
        
        /*si animal*/
        if (a != nullptr){
            //coord (x;y)
            int x = i%M;
            int y = i/M;

            if (a->played == 0){
                a->set_age(a->get_age() + 1);
                a->set_faim(a->get_faim() + 1);
            }
            //comportement loup
            if (a->get_name() == 'L' && a->played == 0){
                //mort de vielliesse ou de faim
                if (a->get_age() == 60 || a->get_faim() == 30){
                    delete a;
                    plateau[i].set_animal(nullptr);
                    plateau[i].set_sel(1);
                    continue;
                }
                for (int j=0; j<9; j++){
                    int nx = x + voisins[j][0];
                    int ny = y + voisins[j][1];
                    if (nx >= 0 && nx < M && ny >= 0 && ny < N){
                        Animal* voisin = plateau[ny * M + nx].get_animal();
                        //reproduction entre loups
                        if (voisin != nullptr && voisin->get_name() == 'L'){
                            if (a->get_sexe() != voisin->get_sexe()){
                                for (int k=0; k<9; k++){
                                    int bx = x + voisins[k][0];
                                    int by = y + voisins[k][1];
                                    if (bx >= 0 && bx <M && by >= 0 && by < N){
                                        if (plateau[by * M + bx].est_vide()){
                                            Animal* bebe = new Loup();
                                            bebe->played = 1;
                                            plateau[by * M + bx].set_animal(bebe);
                                            a->played = 1;
                                            break;
                                        }
                                    }
                                }
                                if (a->played == 1) break;
                            }
                        }
                        //si le voisin est un mouton, manger
                        if (voisin != nullptr && voisin->get_name() == 'M'){
                            a->set_faim(0);
                            delete voisin;
                            plateau[ny * M + nx].set_animal(a);
                            plateau[i].set_animal(nullptr);
                            a->played = 1;
                            break;
                        }
                    }
                }
            }
            //comportement mouton
            else if (a->get_name() == 'M' && a->played == 0){
                //mort de vielliesse ou de faim
                if (a->get_age() == 60 || a->get_faim() == 5){
                    delete a;
                    plateau[i].set_animal(nullptr);
                    plateau[i].set_sel(1);
                    continue;
                }

                for (int j=0; j<9; j++){
                    int nx = x + voisins[j][0];
                    int ny = y + voisins[j][1];
                    if (nx >= 0 && nx < M && ny >= 0 && ny < N){
                        //reproduction 2 moutons
                        Animal* voisin = plateau[ny * M + nx].get_animal();
                        if (voisin != nullptr && voisin->get_name() == 'M'){
                            if (a->get_sexe() != voisin->get_sexe()){
                                for (int k=0; k<9; k++){
                                    int bx = x + voisins[k][0];
                                    int by = y + voisins[k][1];
                                    if (bx >= 0 && bx <M && by >= 0 && by < N){
                                        if (plateau[by * M + bx].est_vide()){
                                            Animal* bebe = new Mouton();
                                            bebe->played = 1;
                                            plateau[by * M + bx].set_animal(bebe);
                                            a->played = 1;
                                            break;
                                        }
                                    }
                                }
                                if (a->played == 1) break;
                            }
                        }
                        //mange herbe
                        else if (plateau[ny * M + nx].has_herbe() && plateau[ny * M + nx].est_vide()){
                            a->set_faim(0);
                            plateau[ny * M + nx].set_herbe(0);
                            plateau[ny * M + nx].set_animal(a);
                            plateau[i].set_animal(nullptr);
                            a->played = 1;
                            break;
                        }
                    }
                }
            }

            //deplacement random
            if (a->played == 0){
                int r = rand() % 9;
                int nx = x + voisins[r][0];
                int ny = y + voisins[r][1];
                if (nx >= 0 && nx < M && ny >= 0 && ny < N){
                    if (plateau[ny * M + nx].est_vide()){
                        plateau[ny * M + nx].set_animal(a);
                        plateau[i].set_animal(nullptr);
                    }
                }
                a->played = 1;
            }
        }

        else{
            if (plateau[i].has_sel()){
                //sel -> herbe
                plateau[i].set_sel(0);
                plateau[i].set_herbe(1);
            }
        }
    }
}

void verif(int moutons, int loups){
    if (moutons + loups > N*M){
        throw 1;
    }
}