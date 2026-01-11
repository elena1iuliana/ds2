#include <iostream>
#include <fstream>

using namespace std ;

struct NODL{
    int info;
    NODL *next;
};

NODL *vf, *sf;
int n, *stang, *drept;

char lit[12] = "ABCDEFGHIJK";

void CitireDate(const char numeFisier[]){
    int i;
    ifstream fin(numeFisier);
    fin >> n;
    stang = new (nothrow) int[n];
    if(stang == nullptr){
        cout << "Eroare la alocare.\n";
        exit(1);
    }
    drept = new (nothrow) int[n];
    if(drept == nullptr){
        cout << "Eroare la alocare.\n";
        exit(1);
    }
    for(i=0; i<n; i++)
        fin >> stang[i];
    for(i=0; i<n; i++)
        fin >> drept[i];
    fin.close() ;
}

void adaugare(int info){
    NODL *nou ;
    nou = new (nothrow) NODL ;
    if (nou == nullptr){
        cout << "Eroare la alocare.\n";
        exit(1);
    }
    nou -> info = info;
    nou -> next = nullptr;
    if (vf == nullptr){
        vf = nou;
        sf = nou;
    }
    else{
        sf -> next = nou;
        sf = nou;
    }
}

int stergere()
{
    int info;
    NODL *l;
    if (vf == nullptr)
        return -1;
    l = vf ;
    vf = vf -> next ;
    if(vf == nullptr)
        sf = nullptr ;
    info = l -> info ;
    delete l;
    return info ;
}

void parcurgereBFS(int i)
{
    int info ;
    vf = nullptr;
    sf = nullptr;
    adaugare(i);
    do{
        info = stergere();
        if(info != -1){
            cout << lit[info] << " ";
            if(stang[info] != -1)
                adaugare(stang[info]);
            if(drept[info] != -1)
                adaugare(drept[info]);
        }
    }while(vf);
}

void inordine (int i)
{
    if (i != -1){
        inordine (stang[i]);
        cout << lit[i] << " ";
        inordine (drept[i]);
    }
}

void preordine (int i){
    if (i != -1){
        cout << lit[i] << " ";
        preordine(stang[i]);
        preordine(drept[i]);
    }
}

void postordine (int i)
{
    if (i != -1){
        postordine (stang[i]);
        postordine (drept[i]);
        cout << lit[i] << " ";
    }
}

void afisare(int i , int n)
{
    if (i != -1){
        afisare(drept[i], n+1);
        for(int j=0; j<n; j++)
            cout << " ";
        cout << lit[i] << endl;
        afisare(stang[i], n+1);
    }
}

int main()
{
    CitireDate("in.txt");
    int R = 0; // radacina
    cout << "Parcurgerea arborelui binar in inordine: ";
    inordine(R);
    cout << "\nParcurgerea arborelui binar in preordine: ";
    preordine(R);
    cout << "\nParcurgerea arborelui binar in postordine: ";
    postordine(R);
    cout << "\nParcurgerea arborelui binar in latime: ";
    parcurgereBFS(R);
    cout << "\nAfisarea pe niveluri identate: \n";
    afisare(R , 0);
    return 0;
}
