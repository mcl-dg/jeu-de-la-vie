#ifndef ECO_HPP
#define ECO_HPP

#include<iostream>
#include<cstdlib>
#include<ctime>
#include<unistd.h>

#define M 7
#define N 7


extern int tours;


class Animal{
    protected:
        int age = 0;
        int faim = 0;
    public:
        int played = 0;
        virtual char get_name();
        virtual ~Animal();
        int get_age();
        int get_faim();
        void set_age(int x);
        void set_faim(int x);
        virtual int get_sexe();
};

class Mouton : public Animal{
    int sexe;
    public:
        static int nb;
        Mouton();
        ~Mouton();
        char get_name();
        int get_sexe();
};

class Loup : public Animal{
    int sexe;
    public:
        static int nb;
        Loup();
        ~Loup();
        char get_name();
        int get_sexe();
};


class Case{
    int contient_herbe;
    int contient_sel;
    Animal* animal;
    public:
        Case();
        int est_vide();
        void set_animal(Animal* a);
        Animal* get_animal();
        int has_sel();
        int has_herbe();
        void set_herbe(int x);
        void set_sel(int x);

};

void init(Case* plateau, int nb_moutons_init, int nb_loups_init);
void affiche(Case* plateau);
void a_simulation_step(Case* plateau);
void verif(int moutons, int loups);

#endif