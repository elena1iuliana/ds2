#include <iostream>
#include <fstream>
using namespace std;
struct NOD
{
    int cheie;
    int fe;
    NOD *s,*d;
};
typedef NOD* ABC;

int maxim(int a,int b)
{
    return a>b?a:b;
}
int inaltime(ABC p)
{
    if(p==nullptr)
        return -1;
    int hs=inaltime(p->s);
    int hd=inaltime(p->d);
    return maxim(hs,hd)+1;
}
void calcul_fe(ABC p)
{
    int hs,hd;
    hs=inaltime(p->s);
    hd=inaltime(p->d);
    p->fe=hd-hs;
}
void sort_st(ABC& p)
{
    ABC q=p->d;
    p->d=q->s;
    q->s=p;
    calcul_fe(p);
    calcul_fe(q);
    p=q;
}
void sort_dr(ABC& p)
{
    ABC q=p->s;
    p->s=q->d;
    q->d=p;
    calcul_fe(p);
    calcul_fe(q);
    p=q;
}
void drot_st(ABC& p)
{
    sort_dr(p->d);
    sort_st(p);
}
void drot_dr(ABC& p)
{
    sort_dr(p->s);
    sort_st(p);
}
void echilibrare(ABC& p)
{
    ABC q;
    calcul_fe(p);
    if(p->fe==-2)
    {
        q=p->s;
        if(q->fe==1)
            drot_dr(p);
        else
           sort_dr(p);
    }
    else
    {
        if(p->fe==2)
            q=p->d;
            if(q->fe==-1)
                drot_st(p);
            else
                sort_st(p);
    }

}
void inserare(ABC& p,int c)
{
    if(p!=nullptr)
        if(p->cheie==c)
          cout<<"Cheia E";
        else
            if(c<p->cheie)
              inserare(p->s,c);
            else
                inserare(p->d,c);
    else
    {
        p=new(nothrow)NOD;
        if(p==nullptr)
        {
            cout<<"Alocare esuata";
            exit(1);
        }
        p->cheie=c;
        p->fe=0;
        p->s=nullptr;
        p->d=nullptr;
    }
    echilibrare(p);
}
ABC creare()
{
    ABC rad =nullptr;
    int c;
    cout<<"Cheie noua:";
    cin>>c;
    while(c!=-1)
    {
        inserare(rad,c);
        cout<<"cheie noua:";
        cin>>c;
    }
    return rad;
}
void afisare(ABC p,int n)
{
    if(p!=nullptr)
    {
        afisare(p->d,n+1);
        for(int j=0;j<n;j++)
            cout<<"       ";
        cout<<p->cheie<<"(fe="<<p->fe<<")"<<endl;
        afisare(p->s,n+1);
    }
}
void inordine(ABC p)
{
    if(p!=nullptr)
    {
        inordine(p->s);
        cout<<p->cheie<<"";
        inordine(p->d);
    }
}
void fe(ABC p)
{
    if(p!=nullptr)
    {
        fe(p->s);
        cout<<p->fe<<"";
        fe(p->d);
    }
}
ABC maxim_c(ABC p)
{
    while (p->d != nullptr)
        p=p->d;
    return p;
}
void stergere(ABC &p,int c)
{
    ABC q;
    if(p!=nullptr)
        if(p->cheie==c)
         if(p->s==nullptr && p->d==nullptr)
    {
        delete p;
        p=nullptr;
    }
    else
        if(p->s==nullptr)
    {
        q=p->d;
        delete p;
        p=q;
    }
    else
        if(p->d==nullptr)
    {
        q=p->s;
        delete p;
        p=q;
    }
    else
    {
        ABC temp=maxim_c(p->s);
        p->cheie=temp->cheie;
        stergere(p->s,temp->cheie);
    }
    else
        if (c < p -> cheie )
          stergere (p ->s , c) ;
       else stergere (p ->d , c);
   else
     cout << " Cheie inexistenta " << endl ;
   if (p != nullptr ) echilibrare (p);
}

ABC cautare(ABC p,int c)
{
    if(p!=nullptr)
        if(c<p->cheie)
           return cautare(p->s,c);
        else
           if(c>p->cheie)
             return cautare(p->d,c);
           else
            return p;
    else
        return nullptr;
}
int main()
{
    ABC rad=nullptr;
    int optiune,c;
    do
    {
        cout<<endl;
        cout << " Arbore AVL ." << endl ;
        cout << "1. Creare AVL prin inserari repetate ." << endl ;
        cout << "2. Inserarea unui nod nou ." << endl ;
        cout << "4. Cautarea unei chei in arbore ." << endl ;
        cout << "5. Afisare ( inordine ) arbore ." << endl ;
        cout << "6. Afisare arbore pe niveluri identate ." << endl ;
        cout << "7. Afisare factori de echilibru ." << endl ;
        cout << "8. Terminare ." << endl << endl ;
        cout << " Optiunea conform numarului de ordine : ";
        cin >> optiune ;
        switch(optiune)
        {
        case 1:
            rad=nullptr;
            rad=creare();
            break;
        case 2:
            cout<<"Cheie noua:";
            cin>>c;
            if(c!=-1)
                inserare(rad,c);
            break;
        case 3:
            cout<<"cheie de sters:";
            cin>>c;
            stergere(rad,c);
            break;
        case 4:
            cout<<"Cheia de cautare in arbore:";
            cin>>c;
            if(cautare(rad,c)!=nullptr)
                cout<<c<<"este in arbore"<<endl;
            else
                cout<<c<<"nu este"<<endl;
            break;
        case 5:
            inordine(rad);
            break;
        case 6:
            afisare(rad,0);
            break;
        case 7:
          fe(rad);
          break;
        case 8:
            break;
        default:
            cout<<"Introduceti un nr valid de optiuni(1->8)"<<endl;


        }
    }while(optiune!=8);
    return 0;
}
