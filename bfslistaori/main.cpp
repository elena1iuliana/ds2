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
 if(vf == nullptr ) // coada este vida
 {
  vf = nou ;
  sf = nou ;
 }
  else
 {
   sf -> next = nou ;
   sf = nou ;
 }

void eliminare(COADA &vf)
{
   COADA p;
   if(vf == nullptr )
  {
    cout <<" COADA ESTE VIDA !" <<endl ;
    return ;
  }
   p = vf;
   vf = vf -> next ;
   delete p;
}

typedef NOD * LISTA ;
void CitireListeAdiacenta ( const char numeFisier [], LISTA * &l, int &n)
 {
ifstream fin (numeFisier) ;
LISTA p;
int i, j:
fin >> n;
l = new (nothrow) LISTA [n];
if(l == nullptr)

cout << "Alocare esuata. " << endl;
exit (1) ;

for (i = 0; i < n; i++)
l[i] = nullptr; //initial listele de adiacenta sunt vide
while (fin >> i >> j)

p = new (nothrow) NOD;
if (p == nullptr)

cout << "Alocare esuata. " << endl;
exit (1) ;

p->info = j:
p->next = l[i]; //adaugare la inceput
l[i] = p;
fin. close () ;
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
