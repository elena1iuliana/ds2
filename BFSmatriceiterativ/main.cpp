#include <iostream>
#include <fstream>
using namespace std;

struct NOD
{
    int info;
    NOD *next;
};
typedef NOD* COADA;

void adaugare(COADA &vf,COADA &sf,int nInfo)
{
    COADA nou;
    nou=new(nothrow)NOD;
    if(nou==nullptr)
    {
        cout<<"Alocare esuata"<<endl;
        exit(1);
    }
    nou->next=nullptr;
    if(vf==nullptr)
    {
        vf=nou;
        sf=nou;
    }
    else
    {
        sf->next=nou;
        sf=nou;
        }
}
void eliminare(COADA &vf)
{
        COADA p;
        if(vf==nullptr)
        {
            cout<<"Coada vida."<<endl;
            return;
        }
        else
        {
            p=vf;
            vf=vf->next;
            delete p;
        }
}
void CitireDate(const char numeFisier[],int **&A,int &n)
{
    ifstream fin(numeFisier);
    int i,j;
    fin>>n;
    A=new(nothrow)int*[n];
    if(A=nullptr)
    {
        cout<<"Alocare esuata"<<endl;
        exit(1);
    }
    for(i=0;i<n;i++)
    {
        A[i]=new(nothrow)int[n];
        if(A[i]==nullptr)
        {
            cout<<"Alocare esuata"<<endl;
            exit(1);
        }
        for(j=0;j<n;j++)
           A[i][j]=0;
    }
    while(fin>>i>>j)
        A[i][j]=1;
    fin.close();
}
void parcurgereBFS(int n,int start,int **A)
{
    int* vizitat=new(nothrow)int[n];
    if(vizitat==nullptr)
    {
        cout<<"Alocare esuata."<<endl;
        exit(1);
    }
    for(int i=0;i<n;i++)
        vizitat[i]=0;
    COADA vf=nullptr, sf=nullptr;
    adaugare(vf,sf,start);
    vizitat[start]=1;
    while(vf!=nullptr)
    {
        int i=vf->info;
        for(int j=0;j<n;j++)
        {
            if(A[i][j]==1 && vizitat[j]==0)
            {
                adaugare(vf,sf,j);
                vizitat[j]=1;
            }
        }
        cout<<vf->info<<" ";
        eliminare(vf);
    }
    cout<<endl;
}
int main()
{
    int n;
    int **A;
    CitireDate("ïn.txt",A,n);
    int start;
    cout<<"Nodul de start";
    cin>>start;
    parcurgereBFS(n,start,A);
    return 0;
}
