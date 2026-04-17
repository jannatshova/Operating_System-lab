#include<bits/stdc++.h>
using namespace std;

struct mainmemory
{
    int baseaddr;
    int segmentno;
    int segmentsize;
};

int main()
{
    int sno, n, phy_add, offset;
    cout<<"Enter how many segments : ";
    cin>>n;
    struct mainmemory m[n];
    cout<<endl<<"Enter Segment Table : "<<endl<<endl;
    cout<<"Segment Number\tBase Address\tSize\n";
    for(int i=0; i < n; i++)
    {
        cin>>m[i].segmentno>>m[i].baseaddr>>m[i].segmentsize;
    }

    int t;
    cout<<"Enter how many test cases:";
    cin>>t;
    while(t--)
    {
        cout<<"\n\nLogical Address\nEnter segment number : ";
        cin>>sno;
        cout<<"Offset :";
        cin>>offset;
        if(offset>m[sno].segmentsize)
        {
            cout<<"Invalid"<<endl;
            continue;
        }
        phy_add = m[sno].baseaddr + offset;
        cout<<"Physical Address : "<<phy_add<<endl;
    }
    return 0;

}
