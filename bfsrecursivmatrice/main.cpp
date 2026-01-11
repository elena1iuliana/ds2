#include <iostream>
#include <fstream>
using namespace std;

 struct NOD
{
 int info ;
 NOD * next ;
};
typedef NOD* COADA;

void adaugare( COADA &vf , COADA &sf , int nInfo )
{
 COADA nou ;
 nou = new ( nothrow ) NOD ;
 if( nou == nullptr )
  cout<<" Spatiu insuficient !";
 nou -> info = nInfo ;
 nou -> next = nullptr ;
 if(vf == nullptr )
 {
  vf = nou ;
  sf = nou ;
 }
  else
 {
   sf -> next = nou ;
   sf = nou ;
 }

}
void eliminare(COADA &vf)
{
    COADA p;
    if(vf==nullptr)
    {
        cout<<"Coada este vida"<<endl;
        return;
    }
    p=vf;
    vf=vf->next;
    delete p;
}

typedef NOD * LISTA ;
void CitireListeAdiacenta ( const char numeFisier [], LISTA * &l, int &n)
{
   ifstream fin ( numeFisier );
   LISTA p;
   int i, j;
   fin >> n;
   l = new ( nothrow ) LISTA [n];
   if(l == nullptr )
   {
     cout <<" Alocare esuata ." <<endl ;
      exit (1) ;
   }
   for (i = 0; i < n; i++)
   l[i] = nullptr ;
   while ( fin >> i >> j)
   {
      p = new ( nothrow ) NOD ;
      if(p == nullptr )
      {
         cout <<" Alocare esuata ." <<endl ;
         exit (1) ;
      }
      p-> info = j;
      p-> next = l[i];
      l[i] = p;
      p = new ( nothrow ) NOD ;
      if(p == nullptr )
      {
        cout <<" Alocare esuata ." <<endl ;
         exit (1) ;
      }
      p-> info = i;
      p-> next = l[j];
      l[j] = p;
   }
   fin . close ();
}
void parcurgereBFS ( int n, int start , LISTA * l)
{
 int * vizitat = new ( nothrow ) int [n];
 if( vizitat == nullptr )
 {
 cout <<" Alocare esuata ." <<endl ;
 exit (1) ;
 }
 for (int i = 0; i < n; i ++)
 vizitat [i] = 0;
 COADA vf = nullptr , sf = nullptr ;
 adaugare (vf , sf , start );
 vizitat [ start ] = 1;
 while (vf != nullptr )
 {
 int i = vf -> info ;
 LISTA p = l[i];
 while (p != nullptr )
 {
  int j = p-> info ;
  if ( vizitat [j] == 0)
 {
  adaugare (vf , sf , j);
  vizitat [j] = 1;
 }
  p = p-> next ;
  }
  cout << vf -> info << " ";
  eliminare(vf);
  }
  cout << endl ;
 }
int main()
{
 int n;
 LISTA * l;
 CitireListeAdiacenta ("in. txt ", l, n);
 int start ;
 cout <<" Nodul de start : ";
 cin >> start ;
 parcurgereBFS (n, start , l);
 return 0;
}
