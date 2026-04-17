#include<bits/stdc++.h>
#include<math.h>
using namespace std;
int main()
{
    ios_base::sync_with_stdio(false);

    int page_size, frame_size, page_table[100], page_number, frame_number, offset, logical_address, physical_address, i = 0, j = 0;
    cout<<"Enter the page size = ";
    cin>>page_size;
    frame_size = page_size;
    cout<<"\nEnter the page table:\n\n";
    cout<<"Page number\tFrame number\n";
    for(i = 0; i < page_size; i++)
    {
        cout<<i<<"\t\t";
        cin>>page_table[i];
    }
    cout<<"\nEnter the logical address = ";
    cin>>logical_address;
    if(logical_address < pow(2,page_size))
    {
        page_number = logical_address / page_size;
        offset = logical_address % page_size;
        frame_number = page_table[page_number];
        physical_address = (frame_number * frame_size) + offset;
        cout<<"\nThe intended physical address = "<<physical_address;
    }
    else
    {
        cout<<"Logical address doesnot exist!";
    }
    return 0;

}
